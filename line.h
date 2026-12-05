#ifndef LINE_H
#define LINE_H

#include "grid.h"

void drawLine(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1);
void drawTriangle(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1, int x2, int y2);
void drawLineDDA(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1);
void drawSquare(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1);
void drawPolygon(char grid[GRID_HEIGHT][GRID_WIDTH], int vertices[][2], int count);

#endif
