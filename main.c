#include <stdio.h>

#include "bmp.h"
#include "fill.h"
#include "grid.h"
#include "input.h"
#include "line.h"

#define LEAK_VERTEX_1_X 4
#define LEAK_VERTEX_1_Y 3
#define LEAK_VERTEX_2_X 35
#define LEAK_VERTEX_2_Y 3
#define LEAK_VERTEX_3_X 20
#define LEAK_VERTEX_3_Y 18
#define LEAK_SEED_X 20
#define LEAK_SEED_Y 7

#define MAX_VERTICES 8

static int savedVertices[MAX_VERTICES][2];
static int savedCount = 0;

static void printMenu(void)
{
    printf("\n1. Отрезок (Брезенхэм)\n");
    printf("2. Отрезок (DDA)\n");
    printf("3. Сравнить Брезенхэм и DDA\n");
    printf("4. Треугольник\n");
    printf("5. Многоугольник (3-8 вершин)\n");
    printf("6. Заливка внутри контура\n");
    printf("7. Демонстрация протечки 8-связной заливки\n");
    printf("8. Заливка многоугольника (scan-line)\n");
    printf("9. Сохранить картинку в файл BMP\n");
    printf("0. Выход\n");
}

static void readSegment(int *x0, int *y0, int *x1, int *y1)
{
    printf("Начало:\n");
    readPoint(x0, y0);
    printf("Конец:\n");
    readPoint(x1, y1);
}

static void drawSegment(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int x0;
    int y0;
    int x1;
    int y1;

    clearGrid(grid);
    readSegment(&x0, &y0, &x1, &y1);
    drawLine(grid, x0, y0, x1, y1);
}

static void drawSegmentDDA(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int x0;
    int y0;
    int x1;
    int y1;

    clearGrid(grid);
    readSegment(&x0, &y0, &x1, &y1);
    drawLineDDA(grid, x0, y0, x1, y1);
}

static void compareSegments(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    char bresenhamGrid[GRID_HEIGHT][GRID_WIDTH];
    char ddaGrid[GRID_HEIGHT][GRID_WIDTH];
    int x0;
    int y0;
    int x1;
    int y1;
    int x;
    int y;
    int differences;

    clearGrid(grid);
    readSegment(&x0, &y0, &x1, &y1);

    clearGrid(bresenhamGrid);
    clearGrid(ddaGrid);

    drawLine(bresenhamGrid, x0, y0, x1, y1);
    drawLineDDA(ddaGrid, x0, y0, x1, y1);

    differences = 0;
    printf("\nРасхождения по пикселям:\n");
    for (y = 0; y < GRID_HEIGHT; y++) {
        for (x = 0; x < GRID_WIDTH; x++) {
            if (bresenhamGrid[y][x] != ddaGrid[y][x]) {
                differences++;
                printf("  (%d, %d): Брезенхэм '%c', DDA '%c'\n",
                       x, y, bresenhamGrid[y][x], ddaGrid[y][x]);
            }
        }
    }
    if (differences == 0) {
        printf("  нет\n");
    }

    printf("\nВсего различий: %d\n", differences);
    printf("\nБрезенхэм:\n");
    printGrid(bresenhamGrid);
    printf("\nDDA:\n");
    printGrid(ddaGrid);
}

static void drawTriangleFromInput(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int x0;
    int y0;
    int x1;
    int y1;
    int x2;
    int y2;

    clearGrid(grid);
    printf("Вершина 1:\n");
    readPoint(&x0, &y0);
    printf("Вершина 2:\n");
    readPoint(&x1, &y1);
    printf("Вершина 3:\n");
    readPoint(&x2, &y2);
    drawTriangle(grid, x0, y0, x1, y1, x2, y2);

    savedVertices[0][0] = x0;
    savedVertices[0][1] = y0;
    savedVertices[1][0] = x1;
    savedVertices[1][1] = y1;
    savedVertices[2][0] = x2;
    savedVertices[2][1] = y2;
    savedCount = 3;

    printf("Фигура запомнена: треугольник, 3 вершины\n");
}

static void drawPolygonFromInput(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int vertices[8][2];
    int count;
    int i;

    clearGrid(grid);
    count = readCoordinate("Количество вершин (3-8)", 8);
    if (count < 3 || count > 8) {
        printf("Ошибка: введите число от 3 до 8\n");
        return;
    }
    for (i = 0; i < count; i++) {
        printf("Вершина %d:\n", i + 1);
        readPoint(&vertices[i][0], &vertices[i][1]);
    }
    drawPolygon(grid, vertices, count);

    for (i = 0; i < count; i++) {
        savedVertices[i][0] = vertices[i][0];
        savedVertices[i][1] = vertices[i][1];
    }
    savedCount = count;

    printf("Фигура запомнена: многоугольник, %d вершин\n", savedCount);
}

static void fillPolygonFromInput(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int x;
    int y;
    int contourCells;

    if (savedCount < 3) {
        printf("Сначала нарисуйте фигуру: пункт 4 (треугольник) или 5 (многоугольник)\n");
        return;
    }

    contourCells = 0;
    for (y = 0; y < GRID_HEIGHT; y++) {
        for (x = 0; x < GRID_WIDTH; x++) {
            if (grid[y][x] == PIXEL_CHAR) {
                contourCells++;
            }
        }
    }

    printf("\nЗаливается последняя фигура, вершин: %d\n", savedCount);
    for (x = 0; x < savedCount; x++) {
        printf("  (%d, %d)", savedVertices[x][0], savedVertices[x][1]);
        if (x + 1 < savedCount) {
            printf(", ");
        }
    }
    printf("\n");

    fillPolygonScanline(grid, savedVertices, savedCount);

    printf("Клеток в контуре: %d\n", contourCells);
    printf("Клеток закрашено: %d\n", fillCount(grid));
    printf("Всего занято клеток: %d\n", contourCells + fillCount(grid));
}

static void saveToFile(const char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int scale;

    scale = readCoordinate("Масштаб (пикселей на клетку)", 20);
    if (scale < 1) {
        printf("Ошибка: масштаб должен быть от 1 до 20\n");
        return;
    }

    if (saveGridBmp(grid, "output.bmp", scale)) {
        printf("Сохранено в output.bmp (%d x %d пикселей)\n",
               GRID_WIDTH * scale, GRID_HEIGHT * scale);
    } else {
        printf("Не удалось записать файл output.bmp\n");
    }
}

static void fillFromInput(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int seedX;
    int seedY;
    int connectivity;

    connectivity = readCoordinate("Связность (1 - 4-связная, 2 - 8-связная)", 2);
    printf("Затравка внутри контура:\n");
    readPoint(&seedX, &seedY);

    if (connectivity == 2) {
        printf("Используется 8-связная заливка\n");
        fillArea8(grid, seedX, seedY);
    } else {
        printf("Используется 4-связная заливка\n");
        fillArea4(grid, seedX, seedY);
    }

    printf("Закрашено клеток: %d\n", fillCount(grid));
}

static void demonstrateLeak(void)
{
    char fourConnected[GRID_HEIGHT][GRID_WIDTH];
    char eightConnected[GRID_HEIGHT][GRID_WIDTH];

    clearGrid(fourConnected);
    drawTriangle(fourConnected,
                 LEAK_VERTEX_1_X, LEAK_VERTEX_1_Y,
                 LEAK_VERTEX_2_X, LEAK_VERTEX_2_Y,
                 LEAK_VERTEX_3_X, LEAK_VERTEX_3_Y);
    fillArea4(fourConnected, LEAK_SEED_X, LEAK_SEED_Y);

    clearGrid(eightConnected);
    drawTriangle(eightConnected,
                 LEAK_VERTEX_1_X, LEAK_VERTEX_1_Y,
                 LEAK_VERTEX_2_X, LEAK_VERTEX_2_Y,
                 LEAK_VERTEX_3_X, LEAK_VERTEX_3_Y);
    fillArea8(eightConnected, LEAK_SEED_X, LEAK_SEED_Y);

    printf("\n4-связная заливка: контур держит, закрашено %d клеток\n",
           fillCount(fourConnected));
    printGrid(fourConnected);

    printf("\n8-связная заливка: протечка через диагональ, закрашено %d клеток\n",
           fillCount(eightConnected));
    printGrid(eightConnected);
}

int main(void)
{
    char grid[GRID_HEIGHT][GRID_WIDTH];
    int choice;
    int showGrid;

    clearGrid(grid);
    do {
        printMenu();
        choice = readCoordinate("Выбор", 9);
        showGrid = 1;
        if (choice == 1) {
            drawSegment(grid);
        } else if (choice == 2) {
            drawSegmentDDA(grid);
        } else if (choice == 3) {
            compareSegments(grid);
            showGrid = 0;
        } else if (choice == 4) {
            drawTriangleFromInput(grid);
        } else if (choice == 5) {
            drawPolygonFromInput(grid);
        } else if (choice == 6) {
            fillFromInput(grid);
        } else if (choice == 7) {
            demonstrateLeak();
            showGrid = 0;
        } else if (choice == 8) {
            fillPolygonFromInput(grid);
        } else if (choice == 9) {
            saveToFile(grid);
        }
        if (choice != 0 && showGrid) {
            printGrid(grid);
        }
    } while (choice != 0);

    return 0;
}
