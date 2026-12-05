#include "grid.h"

#include <stdio.h>

void clearGrid(char grid[GRID_HEIGHT][GRID_WIDTH])
{
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int column = 0; column < GRID_WIDTH; column++) {
            grid[row][column] = EMPTY_CHAR;
        }
    }
}

void setPixel(char grid[GRID_HEIGHT][GRID_WIDTH], int x, int y)
{
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
        return;
    }
    grid[y][x] = PIXEL_CHAR;
}

void printGrid(const char grid[GRID_HEIGHT][GRID_WIDTH])
{
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int column = 0; column < GRID_WIDTH; column++) {
            putchar(grid[row][column]);
        }
        putchar('\n');
    }
}
