// Часть 2: Управление препятствиями и покраска клеток
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 100  // Максимальный размер поля
#define EMPTY '_'  // Символ пустой клетки
#define DINO '#'  // Символ динозавра
#define HOLE '%'  // Символ ямы
#define MOUND '^'  // Символ горы
typedef struct { char obj; char color; } Cell;  // Структура клетки: объект и цвет
Cell field[MAX][MAX];  // Массив для хранения поля
int width=0,height=0;  // Размеры поля
int dino_x=-1,dino_y=-1;  // Координаты динозавра

// Инициализация поля
void init_field(int w,int h){
    width=w; height=h;
    for(int y=0;y<height;y++) for(int x=0;x<width;x++){ field[y][x].obj=0; field[y][x].color=0; }
}

// Вывод поля
void print_field(){
    for(int y=0;y<height;y++){
        for(int x=0;x<width;x++){
            if (x==dino_x && y==dino_y) putchar(DINO);
            else if (field[y][x].obj) putchar(field[y][x].obj);
            else if (field[y][x].color) putchar(field[y][x].color);
            else putchar(EMPTY);
        }
        putchar('\n');
    }
    putchar('\n');
}

// Обработка границ (тор)
void wrap_pos(int *x,int *y){ if(*x<0)*x=width-1; if(*x>=width)*x=0; if(*y<0)*y=height-1; if(*y>=height)*y=0; }

int main(int argc,char *argv[]){
    if(argc<3){ printf("Использование: %s input.txt output.txt\n", argv[0]); return 1; }
    FILE *in = fopen(argv[1],"r"); if(!in){ printf("Не могу открыть %s\n", argv[1]); return 1; }
    char line[256];
    int lineno=0;
    int size_set=0, start_set=0;
    while(fgets(line,sizeof(line),in)){
        lineno++;
        char *p=line; while(*p && *p!='\n' && *p!='\r') p++; *p=0;
        if(line[0]==0) continue;
        if(line[0]=='/' && line[1]=='/') continue;
        char cmd[32];
        if(sscanf(line,"%31s",cmd)!=1) continue;
        if(strcmp(cmd,"SIZE")==0){
            int w,h; if(sscanf(line+4,"%d %d",&w,&h)!=2){ printf("Ошибка SIZE (стр %d)\n",lineno); fclose(in); return 1; }
            if(w<10||h<10||w>100||h>100){ printf("Ошибка: размер поля 10..100 (стр %d)\n",lineno); fclose(in); return 1; }
            init_field(w,h); size_set=1; print_field();
        } else if(strcmp(cmd,"START")==0){
            int x,y; if(!size_set){ printf("Ошибка: START до SIZE (стр %d)\n",lineno); fclose(in); return 1; }
            if(sscanf(line+5,"%d %d",&x,&y)!=2){ printf("Ошибка START (стр %d)\n",lineno); fclose(in); return 1; }
            if(x<0||x>=width||y<0||y>=height){ printf("Ошибка: START вне поля (стр %d)\n",lineno); fclose(in); return 1; }
            dino_x=x; dino_y=y; start_set=1; print_field();
        } else if(strcmp(cmd,"MOVE")==0){
            char dir[16]; if(!start_set){ printf("Ошибка: команда до START (стр %d)\n",lineno); fclose(in); return 1; }
            if(sscanf(line+4,"%15s",dir)!=1){ printf("Ошибка MOVE (стр %d)\n",lineno); fclose(in); return 1; }
            int nx=dino_x, ny=dino_y;
            if(strcmp(dir,"UP")==0) ny--;
            else if(strcmp(dir,"DOWN")==0) ny++;
            else if(strcmp(dir,"LEFT")==0) nx--;
            else if(strcmp(dir,"RIGHT")==0) nx++;
            else { printf("Неизвестное направление (стр %d)\n",lineno); fclose(in); return 1; }
            wrap_pos(&nx,&ny);
            if(field[ny][nx].obj==HOLE){ printf("Ошибка: попытка наступить на яму (стр %d)\n",lineno); fclose(in); return 1; }
            if(field[ny][nx].obj==MOUND){ printf("Предупреждение: гора, MOVE игнорируется (стр %d)\n",lineno); }
            else { dino_x=nx; dino_y=ny; }
            print_field();
        } else if(strcmp(cmd,"PAINT")==0){
            char c; if(!start_set){ printf("Ошибка: команда до START (стр %d)\n",lineno); fclose(in); return 1; }
            if(sscanf(line+5," %c",&c)!=1){ printf("Ошибка PAINT (стр %d)\n",lineno); fclose(in); return 1; }
            if(c<'a'||c>'z'){ printf("Ошибка PAINT: буква a..z (стр %d)\n",lineno); fclose(in); return 1; }
            field[dino_y][dino_x].color = c;
            print_field();
        } else if(strcmp(cmd,"DIG")==0){
            char dir[16]; if(!start_set){ printf("Ошибка: команда до START (стр %d)\n",lineno); fclose(in); return 1; }
            if(sscanf(line+3,"%15s",dir)!=1){ printf("Ошибка DIG (стр %d)\n",lineno); fclose(in); return 1; }
            int tx=dino_x, ty=dino_y;
            if(strcmp(dir,"UP")==0) ty--;
            else if(strcmp(dir,"DOWN")==0) ty++;
            else if(strcmp(dir,"LEFT")==0) tx--;
            else if(strcmp(dir,"RIGHT")==0) tx++;
            else { printf("Неизвестное направление DIG (стр %d)\n",lineno); fclose(in); return 1; }
            wrap_pos(&tx,&ty);
            field[ty][tx].obj = HOLE;
            print_field();
        } else if(strcmp(cmd,"MOUND")==0){
            char dir[16]; if(!start_set){ printf("Ошибка: команда до START (стр %d)\n",lineno); fclose(in); return 1; }
            if(sscanf(line+5,"%15s",dir)!=1){ printf("Ошибка MOUND (стр %d)\n",lineno); fclose(in); return 1; }
            int tx=dino_x, ty=dino_y;
            if(strcmp(dir,"UP")==0) ty--;
            else if(strcmp(dir,"DOWN")==0) ty++;
            else if(strcmp(dir,"LEFT")==0) tx--;
            else if(strcmp(dir,"RIGHT")==0) tx++;
            else { printf("Неизвестное направление MOUND (стр %d)\n",lineno); fclose(in); return 1; }
            wrap_pos(&tx,&ty);
            if(field[ty][tx].obj == HOLE) field[ty][tx].obj = 0;
            else field[ty][tx].obj = MOUND;
            print_field();
        } else {
            printf("Неизвестная команда '%s' (стр %d)\n", cmd, lineno); fclose(in); return 1;
        }
    }
    fclose(in);
    FILE *out = fopen(argv[2],"w");
    if(!out){ printf("Не могу открыть %s\n", argv[2]); return 1; }
    for(int y=0;y<height;y++){
        for(int x=0;x<width;x++){
            if(x==dino_x && y==dino_y) fputc(DINO,out);
            else if(field[y][x].obj) fputc(field[y][x].obj,out);
            else if(field[y][x].color) fputc(field[y][x].color,out);
            else fputc(EMPTY,out);
        }
        fputc('\n',out);
    }
    fclose(out);
    printf("Сохранено в %s\n", argv[2]);
    return 0;
}
