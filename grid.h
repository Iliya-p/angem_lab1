#ifndef GRID_H
#define GRID_H

#define GRID_WIDTH 40
#define GRID_HEIGHT 20
#define EMPTY_CHAR '.'
#define PIXEL_CHAR '#'

void clearGrid(char grid[GRID_HEIGHT][GRID_WIDTH]);
void setPixel(char grid[GRID_HEIGHT][GRID_WIDTH], int x, int y);
void printGrid(const char grid[GRID_HEIGHT][GRID_WIDTH]);

#endif
