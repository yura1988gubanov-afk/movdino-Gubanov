// Часть 6: Рекурсивное выполнение EXEC, загрузка LOAD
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
typedef struct { 
    char obj; 
    char color; 
} Cell;  // Клетка
Cell field[MAX][MAX];  // Поле
int width = 0, height = 0, dino_x = -1, dino_y = -1;  // Параметры

// Границы
void wrap_pos(int *x, int *y) { 
    if(*x < 0) *x = width - 1; 
    if(*x >= width) *x = 0; 
    if(*y < 0) *y = height - 1; 
    if(*y >= height) *y = 0; 
}

// Вывод
void print_field() { 
    for(int y = 0; y < height; y++) { 
        for(int x = 0; x < width; x++) {
            if(x == dino_x && y == dino_y) 
                putchar(DINO);
            else if(field[y][x].obj) 
                putchar(field[y][x].obj);
            else if(field[y][x].color) 
                putchar(field[y][x].color);
            else 
                putchar(EMPTY);
        } 
        putchar('\n'); 
    } 
    putchar('\n'); 
}

// Сохранение поля
void save_field(const char *name) {
    FILE *f = fopen(name, "w"); 
    if(!f) { 
        printf("Не могу открыть %s для записи\n", name); 
        return; 
    }
    for(int y = 0; y < height; y++) { 
        for(int x = 0; x < width; x++) {
            if(x == dino_x && y == dino_y) 
                fputc(DINO, f);
            else if(field[y][x].obj) 
                fputc(field[y][x].obj, f);
            else if(field[y][x].color) 
                fputc(field[y][x].color, f);
            else 
                fputc(EMPTY, f);
        } 
        fputc('\n', f); 
    } 
    fclose(f);
}

// Загрузка поля
void load_field(const char *name) {
    FILE *f = fopen(name, "r"); 
    if(!f) { 
        printf("LOAD: не могу открыть %s\n", name); 
        return; 
    }
    char line[512];
    int y = 0; 
    int w = -1;
    for(int i = 0; i < MAX; i++) 
        for(int j = 0; j < MAX; j++) { 
            field[i][j].obj = 0; 
            field[i][j].color = 0; 
        }
    dino_x = dino_y = -1;
    while(fgets(line, sizeof(line), f) && y < MAX) {                                              
        size_t L = strlen(line); 
        while(L > 0 && (line[L-1] == '\n' || line[L-1] == '\r')) 
            line[--L] = 0;
        if(w == -1) w = (int)L;
        for(int x = 0; x < L && x < MAX; x++) {
            char c = line[x];
            if(c == DINO) { 
                dino_x = x; 
                dino_y = y; 
            }
            else if(c == HOLE || c == MOUND || c == TREE || c == ROCK) 
                field[y][x].obj = c;
            else if(c >= 'a' && c <= 'z') 
                field[y][x].color = c;
        }
        y++;
    }
    height = y; 
    width = w > 0 ? w : 0;
    fclose(f);
}

// Создание поля
void make_field(int w, int h) { 
    width = w; 
    height = h; 
    for(int y = 0; y < height; y++) 
        for(int x = 0; x < width; x++) { 
            field[y][x].obj = 0; 
            field[y][x].color = 0; 
        } 
}

// Перемещение
void move_dino(const char *dir) {
    int nx = dino_x, ny = dino_y;
    if(strcmp(dir, "UP") == 0) ny--;
    else if(strcmp(dir, "DOWN") == 0) ny++;
    else if(strcmp(dir, "LEFT") == 0) nx--;
    else if(strcmp(dir, "RIGHT") == 0) nx++;
    else { 
        printf("MOVE: неизвестное направление %s\n", dir); 
        return; 
    }
    wrap_pos(&nx, &ny);
    char o = field[ny][nx].obj;
    if(o == HOLE) { 
        printf("Ошибка: попытка наступить на яму\n"); 
        exit(1); 
    }
    if(o == MOUND || o == TREE || o == ROCK) { 
        printf("Предупреждение: препятствие, MOVE игнорируется\n"); 
        return; 
    }
    dino_x = nx; 
    dino_y = ny;
}

// Выращивание дерева
void grow_tree(const char *dir) {
    int tx = dino_x, ty = dino_y;
    if(strcmp(dir, "UP") == 0) ty--;
    else if(strcmp(dir, "DOWN") == 0) ty++;
    else if(strcmp(dir, "LEFT") == 0) tx--;
    else if(strcmp(dir, "RIGHT") == 0) tx++;
    wrap_pos(&tx, &ty);
    if(field[ty][tx].obj == 0) 
        field[ty][tx].obj = TREE;
    else 
        printf("GROW: клетка не пуста\n");
}

// Сруб дерева
void cut_tree(const char *dir) {
    int tx = dino_x, ty = dino_y;
    if(strcmp(dir, "UP") == 0) ty--;
    else if(strcmp(dir, "DOWN") == 0) ty++;
    else if(strcmp(dir, "LEFT") == 0) tx--;
    else if(strcmp(dir, "RIGHT") == 0) tx++;
    wrap_pos(&tx, &ty);
    if(field[ty][tx].obj == TREE) 
        field[ty][tx].obj = 0;
    else 
        printf("CUT: дерево не обнаружено\n");
}

// Создание камня
void make_rock(const char *dir) {
    int tx = dino_x, ty = dino_y;
    if(strcmp(dir, "UP") == 0) ty--;
    else if(strcmp(dir, "DOWN") == 0) ty++;
    else if(strcmp(dir, "LEFT") == 0) tx--;
    else if(strcmp(dir, "RIGHT") == 0) tx++;
    wrap_pos(&tx, &ty);
    if(field[ty][tx].obj == 0) 
        field[ty][tx].obj = ROCK;
    else 
        printf("MAKE: клетка не пуста\n");
}

// Толкание камня
void push_rock(const char *dir) {
    int tx = dino_x, ty = dino_y;
    if(strcmp(dir, "UP") == 0) ty--;
    else if(strcmp(dir, "DOWN") == 0) ty++;
    else if(strcmp(dir, "LEFT") == 0) tx--;
    else if(strcmp(dir, "RIGHT") == 0) tx++;
    wrap_pos(&tx, &ty);
    if(field[ty][tx].obj == ROCK) {
        int px = tx, py = ty;
        if(strcmp(dir, "UP") == 0) py--;
        else if(strcmp(dir, "DOWN") == 0) py++;
        else if(strcmp(dir, "LEFT") == 0) px--;
        else if(strcmp(dir, "RIGHT") == 0) px++;
        wrap_pos(&px, &py);
        if(field[py][px].obj == 0) {
            field[py][px].obj = ROCK;
            field[ty][tx].obj = 0;
            move_dino(dir);
        } else {
            printf("PUSH: цель занята\n");
        }
    } else {
        printf("PUSH: камня нет\n");
    }
}

// Обработка потока команд
void process_stream(FILE *in, int depth) {
    char cmd[32];
    while(fscanf(in, "%31s", cmd) == 1) {
        if(strcmp(cmd, "SIZE") == 0) {
            int w, h;
            if(fscanf(in, "%d %d", &w, &h) != 2) {
                printf("SIZE: неверный формат\n");
                exit(1);
            }
            make_field(w, h);
            print_field();
        } else if(strcmp(cmd, "START") == 0) {
            int x, y;
            if (fscanf(in, "%d %d", &x, &y) != 2) { 
                printf("START: неверный формат\n"); 
                exit(1); 
            }
            dino_x = x; 
            dino_y = y; 
            print_field();
        } 
        else if (strcmp(cmd, "MOVE") == 0) { 
            char dir[16]; 
            fscanf(in, "%15s", dir); 
            move_dino(dir); 
            print_field(); 
        }
        else if (strcmp(cmd, "PAINT") == 0) { 
            char c; 
            fscanf(in, " %c", &c); 
            field[dino_y][dino_x].color = c; 
            print_field(); 
        }
        else if (strcmp(cmd, "DIG") == 0) { 
            char dir[16]; 
            fscanf(in, "%15s", dir); 
            int tx = dino_x, ty = dino_y; 
            if(strcmp(dir, "UP") == 0) ty--; 
            else if(strcmp(dir, "DOWN") == 0) ty++; 
            else if(strcmp(dir, "LEFT") == 0) tx--; 
            else if(strcmp(dir, "RIGHT") == 0) tx++; 
            wrap_pos(&tx, &ty); 
            field[ty][tx].obj = HOLE; 
            print_field(); 
        }
        else if (strcmp(cmd, "MOUND") == 0) { 
            char dir[16]; 
            fscanf(in, "%15s", dir); 
            int tx = dino_x, ty = dino_y; 
            if(strcmp(dir, "UP") == 0) ty--; 
            else if(strcmp(dir, "DOWN") == 0) ty++; 
            else if(strcmp(dir, "LEFT") == 0) tx--; 
            else if(strcmp(dir, "RIGHT") == 0) tx++; 
            wrap_pos(&tx, &ty); 
            if(field[ty][tx].obj == HOLE) 
                field[ty][tx].obj = 0; 
            else 
                field[ty][tx].obj = MOUND; 
            print_field(); 
        }
        else if (strcmp(cmd, "GROW") == 0) { 
            char dir[16]; 
            fscanf(in, "%15s", dir); 
            grow_tree(dir); 
            print_field(); 
        }
        else if (strcmp(cmd, "CUT") == 0) { 
            char dir[16]; 
            fscanf(in, "%15s", dir); 
            cut_tree(dir); 
            print_field(); 
        }
        else if (strcmp(cmd, "MAKE") == 0) { 
            char dir[16]; 
            fscanf(in, "%15s", dir); 
            make_rock(dir); 
            print_field(); 
        }
        else if (strcmp(cmd, "PUSH") == 0) { 
            char dir[16]; 
            fscanf(in, "%15s", dir); 
            push_rock(dir); 
            print_field(); 
        }
        else if (strcmp(cmd, "EXEC") == 0) { 
            char fname[256]; 
            fscanf(in, "%255s", fname); 
            execute_file(fname, depth + 1); 
        }
        else if (strcmp(cmd, "LOAD") == 0) { 
            char fname[256]; 
            fscanf(in, "%255s", fname); 
            load_field(fname); 
            print_field(); 
        }
        else if (strcmp(cmd, "JUMP") == 0) { 
            char dir[16]; 
            int n; 
            fscanf(in, "%15s %d", dir, &n);
            int dx = 0, dy = 0; 
            if(strcmp(dir, "UP") == 0) dy = -1; 
            else if(strcmp(dir, "DOWN") == 0) dy = 1; 
            else if(strcmp(dir, "LEFT") == 0) dx = -1; 
            else if(strcmp(dir, "RIGHT") == 0) dx = 1;
            int cx = dino_x, cy = dino_y;
            for(int step = 1; step <= n; step++) { 
                int nx = cx + dx, ny = cy + dy; 
                wrap_pos(&nx, &ny); 
                if(field[ny][nx].obj == MOUND) { 
                    printf("Предупр.: гора на пути, остановка\n"); 
                    break; 
                } 
                cx = nx; 
                cy = ny; 
            }
            if(field[cy][cx].obj == HOLE) { 
                printf("Ошибка: приземление на яму\n"); 
                exit(1); 
            } 
            dino_x = cx; 
            dino_y = cy; 
            print_field();
        } 
        else {
            printf("Неизвестная команда в процессе: %s\n", cmd); 
            exit(1);
        }
        usleep(150000);
    }
}

// Выполнение файла рекурсивно
void execute_file(const char *name, int depth) {
    if(depth > 8) { 
        printf("EXEC: превышена глубина EXEC (%s)\n", name); 
        return; 
    }
    FILE *f = fopen(name, "r"); 
    if(!f) { 
        printf("EXEC: не могу открыть %s\n", name); 
        return; 
    }
    process_stream(f, depth);
    fclose(f);
}

int main(int argc, char *argv[]) {
    if(argc < 3) { 
        printf("Использование: %s input.txt output.txt\n", argv[0]); 
        return 1; 
    }
    for(int y = 0; y < MAX; y++) 
        for(int x = 0; x < MAX; x++) { 
            field[y][x].obj = 0; 
            field[y][x].color = 0; 
        }
    FILE *in = fopen(argv[1], "r"); 
    if(!in) { 
        printf("Не могу открыть %s\n", argv[1]); 
        return 1; 
    }
    process_stream(in, 0);
    fclose(in);
    save_field(argv[2]);
    printf("Сохранено в %s\n", argv[2]);
    return 0;
}
