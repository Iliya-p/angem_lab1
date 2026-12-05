#ifndef FILL_H
#define FILL_H

#include "grid.h"

void fillArea4(char grid[GRID_HEIGHT][GRID_WIDTH], int startX, int startY);
void fillArea8(char grid[GRID_HEIGHT][GRID_WIDTH], int startX, int startY);
void fillPolygonScanline(char grid[GRID_HEIGHT][GRID_WIDTH],
                         int vertices[][2], int count);
int fillCount(const char grid[GRID_HEIGHT][GRID_WIDTH]);

#endif
