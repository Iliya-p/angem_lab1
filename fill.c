#include "fill.h"

#include "stack.h"

#define FILL_CHAR '*'

static void fillIfEmpty(char grid[GRID_HEIGHT][GRID_WIDTH], Stack *pending, int x, int y)
{
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
        return;
    }
    if (grid[y][x] == EMPTY_CHAR) {
        grid[y][x] = FILL_CHAR;
        stack_push(pending, y * GRID_WIDTH + x);
    }
}

void fillArea4(char grid[GRID_HEIGHT][GRID_WIDTH], int startX, int startY)
{
    Stack pending;
    int index;
    int x;
    int y;

    stack_init(&pending);
    fillIfEmpty(grid, &pending, startX, startY);

    while (!stack_is_empty(&pending)) {
        stack_pop(&pending, &index);
        x = index % GRID_WIDTH;
        y = index / GRID_WIDTH;
        fillIfEmpty(grid, &pending, x + 1, y);
        fillIfEmpty(grid, &pending, x - 1, y);
        fillIfEmpty(grid, &pending, x, y + 1);
        fillIfEmpty(grid, &pending, x, y - 1);
    }

    stack_free(&pending);
}

void fillArea8(char grid[GRID_HEIGHT][GRID_WIDTH], int startX, int startY)
{
    Stack pending;
    int index;
    int x;
    int y;

    stack_init(&pending);
    fillIfEmpty(grid, &pending, startX, startY);

    while (!stack_is_empty(&pending)) {
        stack_pop(&pending, &index);
        x = index % GRID_WIDTH;
        y = index / GRID_WIDTH;

        fillIfEmpty(grid, &pending, x + 1, y);
        fillIfEmpty(grid, &pending, x - 1, y);
        fillIfEmpty(grid, &pending, x, y + 1);
        fillIfEmpty(grid, &pending, x, y - 1);

        fillIfEmpty(grid, &pending, x + 1, y + 1);
        fillIfEmpty(grid, &pending, x + 1, y - 1);
        fillIfEmpty(grid, &pending, x - 1, y + 1);
        fillIfEmpty(grid, &pending, x - 1, y - 1);
    }

    stack_free(&pending);
}

void fillPolygonScanline(char grid[GRID_HEIGHT][GRID_WIDTH], int vertices[][2], int count)
{
    int crossings[8];
    int row;

    if (count < 3) {
        return;
    }

    for (row = 0; row < GRID_HEIGHT; row++) {
        int crossingCount = 0;
        int edgeIndex;
        int leftIndex;
        int rightIndex;
        int pairStart;
        int column;

        for (edgeIndex = 0; edgeIndex < count; edgeIndex++) {
            int nextIndex = (edgeIndex + 1) % count;

            int startX = vertices[edgeIndex][0];
            int startY = vertices[edgeIndex][1];
            int endX = vertices[nextIndex][0];
            int endY = vertices[nextIndex][1];

            int topRow = startY;
            int bottomRow = endY;

            if (startY > endY) {
                topRow = endY;
                bottomRow = startY;
            }

            if (topRow <= row && row < bottomRow) {
                double progress = (double)(row - startY) / (endY - startY);
                double exactX = startX + progress * (endX - startX);

                crossings[crossingCount] = (int)(exactX + 0.5);
                crossingCount++;
            }
        }

        for (leftIndex = 0; leftIndex < crossingCount; leftIndex++) {
            for (rightIndex = leftIndex + 1; rightIndex < crossingCount; rightIndex++) {
                if (crossings[rightIndex] < crossings[leftIndex]) {
                    int swapTemp = crossings[leftIndex];
                    crossings[leftIndex] = crossings[rightIndex];
                    crossings[rightIndex] = swapTemp;
                }
            }
        }

        for (pairStart = 0; pairStart + 1 < crossingCount; pairStart += 2) {
            for (column = crossings[pairStart]; column <= crossings[pairStart + 1]; column++) {
                if (grid[row][column] == EMPTY_CHAR) {
                    grid[row][column] = FILL_CHAR;
                }
            }
        }
    }
}

int fillCount(const char grid[GRID_HEIGHT][GRID_WIDTH])
{
    int x;
    int y;
    int total = 0;

    for (y = 0; y < GRID_HEIGHT; y++) {
        for (x = 0; x < GRID_WIDTH; x++) {
            if (grid[y][x] == FILL_CHAR) {
                total++;
            }
        }
    }

    return total;
}
