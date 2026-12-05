#ifndef BMP_H
#define BMP_H

#include "grid.h"

int saveGridBmp(const char grid[GRID_HEIGHT][GRID_WIDTH], const char *fileName, int scale);

#endif
