// Часть 1: Создание поля и базовое перемещение динозавра
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100  // Максимальный размер поля
#define EMPTY '_'  // Символ пустой клетки
#define DINO '#'  // Символ динозавра
char field[MAX][MAX];  // Массив для хранения поля
int width = 0, height = 0;  // Размеры поля
int dino_x = -1, dino_y = -1;  // Координаты динозавра

// Инициализация поля пустыми клетками
void init_field(int w, int h) {
    width = w; height = h;
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            field[y][x] = EMPTY;
}

// Вывод поля на экран
void print_field() {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) putchar(field[y][x]);
        putchar('\n');
    }
    putchar('\n');
}

// Обработка выхода за границы (топология тора)
void wrap_pos(int *x, int *y) {
    if (*x < 0) *x = width - 1;
    if (*x >= width) *x = 0;
    if (*y < 0) *y = height - 1;
    if (*y >= height) *y = 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Использование: %s input.txt output.txt\n", argv[0]);
        return 1;
    }
    FILE *in = fopen(argv[1], "r");
    if (!in) { printf("Не могу открыть %s\n", argv[1]); return 1; }
    char line[256];
    int lineno = 0;
    int size_set = 0, start_set = 0;
    while (fgets(line, sizeof(line), in)) {
        lineno++;
        char *p = line;
        while (*p && *p != '\n' && *p != '\r') p++;
        *p = 0;
        if (line[0] == 0) continue;
        if (line[0] == '/' && line[1] == '/') continue;
        char cmd[32];
        if (sscanf(line, "%31s", cmd) != 1) continue;
        if (strcmp(cmd, "SIZE") == 0) {
            int w, h;
            if (sscanf(line + 4, "%d %d", &w, &h) != 2) {
                printf("Ошибка SIZE в строке %d\n", lineno); fclose(in); return 1;
            }
            if (w < 1 || h < 1 || w > MAX || h > MAX) {
                printf("Ошибка: неверный размер поля в строке %d\n", lineno); fclose(in); return 1;
            }
            init_field(w, h);
            size_set = 1;
            print_field();
        } else if (strcmp(cmd, "START") == 0) {
            int x, y;
            if (!size_set) { printf("Ошибка (стр %d): START до SIZE\n", lineno); fclose(in); return 1; }
            if (sscanf(line + 5, "%d %d", &x, &y) != 2) { printf("Ошибка START в строке %d\n", lineno); fclose(in); return 1; }
            if (x < 0 || x >= width || y < 0 || y >= height) { printf("Ошибка: START вне поля (стр %d)\n", lineno); fclose(in); return 1; }
            dino_x = x; dino_y = y;
            start_set = 1;
            field[dino_y][dino_x] = DINO;
            print_field();
        } else if (strcmp(cmd, "MOVE") == 0) {
            char dir[16];
            if (!start_set) { printf("Ошибка (стр %d): команда до START\n", lineno); fclose(in); return 1; }
            if (sscanf(line + 4, "%15s", dir) != 1) { printf("Ошибка MOVE в строке %d\n", lineno); fclose(in); return 1; }
            field[dino_y][dino_x] = EMPTY;
            int nx = dino_x, ny = dino_y;
            if (strcmp(dir, "UP") == 0) ny--;
            else if (strcmp(dir, "DOWN") == 0) ny++;
            else if (strcmp(dir, "LEFT") == 0) nx--;
            else if (strcmp(dir, "RIGHT") == 0) nx++;
            else { printf("Неизвестное направление (стр %d)\n", lineno); fclose(in); return 1; }
            wrap_pos(&nx, &ny);
            dino_x = nx; dino_y = ny;
            field[dino_y][dino_x] = DINO;
            print_field();
        } else {
            printf("Неизвестная команда '%s' (стр %d)\n", cmd, lineno);
            fclose(in); return 1;
        }
    }
    fclose(in);
    FILE *out = fopen(argv[2], "w");
    if (!out) { printf("Не могу открыть %s для записи\n", argv[2]); return 1; }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) fputc(field[y][x], out);
        fputc('\n', out);
    }
    fclose(out);
    printf("Сохранено в %s\n", argv[2]);
    return 0;
}
