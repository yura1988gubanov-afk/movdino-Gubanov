// Часть 7: История действий UNDO, условные операторы IF
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define MAX 100  // Максимальный размер
#define EMPTY '_'  // Пустая
#define DINO '#'  // Динозавр
#define HOLE '%'  // Яма
#define MOUND '^'  // Гора
#define TREE '&'  // Дерево
#define ROCK '@'  // Камень
#define MAX_UNDO 200  // Максимум откатов
typedef struct { char obj; char color; } Cell;  // Клетка
typedef struct {
    Cell field[MAX][MAX];
    int width, height;
    int dino_x, dino_y;
} State;  // Состояние для undo
Cell field[MAX][MAX];  // Поле
int width=0,height=0,dino_x=-1,dino_y=-1;  // Параметры
State history[MAX_UNDO];  // История
int hist_len = 0;  // Длина истории

// Сохранение состояния
void save_state(){
    if(hist_len >= MAX_UNDO){
        for(int i=1;i<hist_len;i++) history[i-1] = history[i];
        hist_len--;
    }
    State s;
    s.width = width; s.height = height; s.dino_x = dino_x; s.dino_y = dino_y;
    for(int y=0;y<MAX;y++) for(int x=0;x<MAX;x++) s.field[y][x] = field[y][x];
    history[hist_len++] = s;
}

// Откат
void undo(){
    if(hist_len == 0){ printf("UNDO: нет состояния для отката\n"); return; }
    State s = history[--hist_len];
    width = s.width; height = s.height; dino_x = s.dino_x; dino_y = s.dino_y;
    for(int y=0;y<MAX;y++) for(int x=0;x<MAX;x++) field[y][x] = s.field[y][x];
}

// Границы
void wrap_pos(int *x,int *y){ if(*x<0)*x=width-1; if(*x>=width)*x=0; if(*y<0)*y=height-1; if(*y>=height)*y=0; }

// Вывод
void print_field(){
    for(int y=0;y<height;y++){
        for(int x=0;x<width;x++){
            if(x==dino_x && y==dino_y) putchar(DINO);
            else if(field[y][x].obj) putchar(field[y][x].obj);
            else if(field[y][x].color) putchar(field[y][x].color);
            else putchar(EMPTY);
        }
        putchar('\n');
    }
    putchar('\n');
}

// Выполнение команды из строки
int exec_command_line(const char *line);

// Выполнение одной команды
int run_single_command(const char *cmdline){
    while(*cmdline && (*cmdline==' ' || *cmdline=='\t')) cmdline++;
    return exec_command_line(cmdline);
}

// Создание поля
void make_field(int w,int h){
    width=w; height=h;
    for(int y=0;y<height;y++) for(int x=0;x<width;x++){ field[y][x].obj=0; field[y][x].color=0; }
}

// MOVE
int do_move(const char *dir){
    int nx=dino_x, ny=dino_y;
    if(strcmp(dir,"UP")==0) ny--;
    else if(strcmp(dir,"DOWN")==0) ny++;
    else if(strcmp(dir,"LEFT")==0) nx--;
    else if(strcmp(dir,"RIGHT")==0) nx++;
    else return 0;
    wrap_pos(&nx,&ny);
    char o = field[ny][nx].obj;
    if(o==HOLE){ printf("Ошибка: наступление на яму\n"); exit(1); }
    if(o==MOUND || o==TREE || o==ROCK){ printf("Предупреждение: препятствие, MOVE игнорируется\n"); return 1; }
    dino_x = nx; dino_y = ny;
    return 1;
}

// PAINT
int do_paint(char c){ if(!(c>='a'&&c<='z')) return 0; field[dino_y][dino_x].color = c; return 1; }

// DIG
int do_dig(const char *dir){
    int tx=dino_x, ty=dino_y;
    if(strcmp(dir,"UP")==0) ty--; else if(strcmp(dir,"DOWN")==0) ty++; else if(strcmp(dir,"LEFT")==0) tx--; else if(strcmp(dir,"RIGHT")==0) tx++; else return 0;
    wrap_pos(&tx,&ty);
    field[ty][tx].obj = HOLE;
    return 1;
}

// MOUND
int do_mound(const char *dir){
    int tx=dino_x, ty=dino_y;
    if(strcmp(dir,"UP")==0) ty--; else if(strcmp(dir,"DOWN")==0) ty++; else if(strcmp(dir,"LEFT")==0) tx--; else if(strcmp(dir,"RIGHT")==0) tx++; else return 0;
    wrap_pos(&tx,&ty);
    if(field[ty][tx].obj == HOLE) field[ty][tx].obj = 0; else field[ty][tx].obj = MOUND;
    return 1;
}

// JUMP
int do_jump(const char *dir, int n){
    if(n <= 0) return 0;
    int dx=0, dy=0;
    if(strcmp(dir,"UP")==0) dy=-1; else if(strcmp(dir,"DOWN")==0) dy=1; else if(strcmp(dir,"LEFT")==0) dx=-1; else if(strcmp(dir,"RIGHT")==0) dx=1; else return 0;
    int cx=dino_x, cy=dino_y;
    for(int step=1; step<=n; step++){
        int nx=cx+dx, ny=cy+dy; wrap_pos(&nx,&ny);
        if(field[ny][nx].obj==MOUND){ printf("Предупреждение: гора встретилась на шаге %d, остановка\n", step); break; }
        cx = nx; cy = ny;
    }
    if(field[cy][cx].obj==HOLE){ printf("Ошибка: приземление на яму\n"); exit(1); }
    dino_x = cx; dino_y = cy;
    return 1;
}

// GROW
int do_grow(const char *dir){
    int tx=dino_x, ty=dino_y;
    if(strcmp(dir,"UP")==0) ty--; else if(strcmp(dir,"DOWN")==0) ty++; else if(strcmp(dir,"LEFT")==0) tx--; else if(strcmp(dir,"RIGHT")==0) tx++; else return 0;
    wrap_pos(&tx,&ty);
    if(field[ty][tx].obj==0) field[ty][tx].obj = TREE;
    else printf("GROW: целевая клетка не пуста\n");
    return 1;
}

// CUT
int do_cut(const char *dir){
    int tx=dino_x, ty=dino_y;
    if(strcmp(dir,"UP")==0) ty--; else if(strcmp(dir,"DOWN")==0) ty++; else if(strcmp(dir,"LEFT")==0) tx--; else if(strcmp(dir,"RIGHT")==0) tx++; else return 0;
    wrap_pos(&tx,&ty);
    if(field[ty][tx].obj == TREE) field[ty][tx].obj = 0;
    else printf("CUT: дерева нет\n");
    return 1;
}

// MAKE
int do_make(const char *dir){
    int tx=dino_x, ty=dino_y;
    if(strcmp(dir,"UP")==0) ty--; else if(strcmp(dir,"DOWN")==0) ty++; else if(strcmp(dir,"LEFT")==0) tx--; else if(strcmp(dir,"RIGHT")==0) tx++; else return 0;
    wrap_pos(&tx,&ty);
    if(field[ty][tx].obj == 0) field[ty][tx].obj = ROCK;
    else printf("MAKE: клетка не пуста\n");
    return 1;
}

// PUSH
int do_push(const char *dir){
    int tx=dino_x, ty=dino_y;
    if(strcmp(dir,"UP")==0) ty--; else if(strcmp(dir,"DOWN")==0) ty++; else if(strcmp(dir,"LEFT")==0) tx--; else if(strcmp(dir,"RIGHT")==0) tx++; else return 0;
    wrap_pos(&tx,&ty);
    if(field[ty][tx].obj == ROCK){
        int px=tx, py=ty;
        if(strcmp(dir,"UP")==0) py--; else if(strcmp(dir,"DOWN")==0) py++; else if(strcmp(dir,"LEFT")==0) px--; else if(strcmp(dir,"RIGHT")==0) px++;
        wrap_pos(&px,&py);
        if(field[py][px].obj == 0){
            field[py][px].obj = ROCK;
            field[ty][tx].obj = 0;
            do_move(dir);
        } else printf("PUSH: цель занята\n");
    } else printf("PUSH: камня нет\n");
    return 1;
}

// Выполнение строки команды
int exec_command_line(const char *line){
    char cmd[32]; if(sscanf(line,"%31s",cmd)!=1) return 0;
    if(strcmp(cmd,"SIZE")==0){
        int w,h; if(sscanf(line+4,"%d %d",&w,&h)!=2){ printf("SIZE: неверный формат\n"); return 0; }
        save_state();
        make_field(w,h);
        return 1;
    } else if(strcmp(cmd,"START")==0){
        int x,y; if(sscanf(line+5,"%d %d",&x,&y)!=2){ printf("START: неверный формат\n"); return 0; }
        if(x<0||x>=width||y<0||y>=height){ printf("START: вне поля\n"); return 0; }
        save_state();
        dino_x=x; dino_y=y;
        return 1;
    } else if(strcmp(cmd,"MOVE")==0){
        char dir[16]; if(sscanf(line+4,"%15s",dir)!=1){ printf("MOVE: неверный формат\n"); return 0; }
        save_state();
        return do_move(dir);
    } else if(strcmp(cmd,"PAINT")==0){
        char c; if(sscanf(line+5," %c",&c)!=1){ printf("PAINT: неверный формат\n"); return 0; }
        save_state();
        return do_paint(c);
    } else if(strcmp(cmd,"DIG")==0){
        char dir[16]; if(sscanf(line+3,"%15s",dir)!=1){ printf("DIG: неверный формат\n"); return 0; }
        save_state();
        return do_dig(dir);
    } else if(strcmp(cmd,"MOUND")==0){
        char dir[16]; if(sscanf(line+5,"%15s",dir)!=1){ printf("MOUND: неверный формат\n"); return 0; }
        save_state();
        return do_mound(dir);
    } else if(strcmp(cmd,"JUMP")==0){
        char dir[16]; int n; if(sscanf(line+5,"%15s %d",dir,&n)!=2){ printf("JUMP: неверный формат\n"); return 0; }
        save_state();
        return do_jump(dir,n);
    } else if(strcmp(cmd,"GROW")==0){char dir[16]; if(sscanf(line+4,"%15s",dir)!=1){ printf("GROW: неверный формат\n"); return 0; }
        save_state();
        return do_grow(dir);
    } else if(strcmp(cmd,"CUT")==0){
        char dir[16]; if(sscanf(line+3,"%15s",dir)!=1){ printf("CUT: неверный формат\n"); return 0; }
        save_state();
        return do_cut(dir);
    } else if(strcmp(cmd,"MAKE")==0){
        char dir[16]; if(sscanf(line+4,"%15s",dir)!=1){ printf("MAKE: неверный формат\n"); return 0; }
        save_state();
        return do_make(dir);
    } else if(strcmp(cmd,"PUSH")==0){
        char dir[16]; if(sscanf(line+4,"%15s",dir)!=1){ printf("PUSH: неверный формат\n"); return 0; }
        save_state();
        return do_push(dir);
    } else if(strcmp(cmd,"UNDO")==0){
        undo(); return 1;
    } else if(strcmp(cmd,"IF")==0){
        char token[32];
        if(sscanf(line, "IF %31s", token) != 1) { printf("IF: неверный формат\n"); return 0; }
        if(strcmp(token,"CELL")!=0){ printf("IF: ожидается CELL\n"); return 0; }
        int x,y; char sym[2];
        const char *then_ptr = strstr(line, "THEN");
        if(!then_ptr){ printf("IF: отсутствует THEN\n"); return 0; }
        if(sscanf(line, "IF CELL %d %d IS %1s", &x, &y, sym) != 3){ printf("IF: неверный формат условия\n"); return 0; }
        char wanted = sym[0];
        char actual = EMPTY;
        if(x>=0 && x<width && y>=0 && y<height){
            if(dino_x==x && dino_y==y) actual = DINO;
            else if(field[y][x].obj) actual = field[y][x].obj;
            else if(field[y][x].color) actual = field[y][x].color;
        }
        if(actual == wanted){
            const char *cmd_after = then_ptr + 4; 
            while(*cmd_after && (*cmd_after==' '||*cmd_after=='\t')) cmd_after++;
            return run_single_command(cmd_after);
        } else {
            return 1;
        }
    } else {
        printf("Неизвестная команда: %s\n", cmd);
        return 0;
    }
}

int main(int argc,char *argv[]){
    if(argc<3){ printf("Использование: %s input.txt output.txt\n", argv[0]); return 1; }
    for(int y=0;y<MAX;y++) for(int x=0;x<MAX;x++){ field[y][x].obj=0; field[y][x].color=0; }
    width = height = 0; dino_x = dino_y = -1;
    FILE *in = fopen(argv[1],"r"); if(!in){ printf("Не могу открыть %s\n", argv[1]); return 1; }
    char raw[512];
    int lineno=0;
    while(fgets(raw,sizeof(raw),in)){
        lineno++;
        size_t L=strlen(raw); while(L>0 && (raw[L-1]=='\n' || raw[L-1]=='\r')) raw[--L]=0;
        if(L==0) continue;
        if(L>=2 && raw[0]=='/' && raw[1]=='/') continue;
        if(!exec_command_line(raw)){ printf("Ошибка обработки строки %d: \"%s\"\n", lineno, raw); fclose(in); return 1; }
        print_field();
        usleep(150000);
    }
    fclose(in);
    FILE *out = fopen(argv[2],"w"); if(!out){ printf("Не могу открыть %s\n", argv[2]); return 1; }
    for(int y=0;y<height;y++){ for(int x=0;x<width;x++){
        if(x==dino_x && y==dino_y) fputc(DINO,out);
        else if(field[y][x].obj) fputc(field[y][x].obj,out);
        else if(field[y][x].color) fputc(field[y][x].color,out);
        else fputc(EMPTY,out);
    } fputc('\n', out); }
    fclose(out);
    printf("Сохранено в %s\n", argv[2]);
    return 0;
}
