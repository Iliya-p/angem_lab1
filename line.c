#include "line.h"

#include <stdlib.h>

void drawLine(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1)
{
    int dx = abs(x1 - x0);
    int dy = -abs(y1 - y0);
    int stepX = 1;
    int stepY = 1;
    if (x0 > x1) {
        stepX = -1;
    }
    if (y0 > y1) {
        stepY = -1;
    }
    int error = dx + dy;
    int doubledError;

    while (x0 != x1 || y0 != y1) {
        setPixel(grid, x0, y0);

        doubledError = 2 * error;
        if (doubledError >= dy) {
            error += dy;
            x0 += stepX;
        }
        if (doubledError <= dx) {
            error += dx;
            y0 += stepY;
        }
    }
    setPixel(grid, x1, y1);
}

void drawTriangle(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1, int x2, int y2)
{
    drawLine(grid, x0, y0, x1, y1);
    drawLine(grid, x1, y1, x2, y2);
    drawLine(grid, x2, y2, x0, y0);
}

void drawSquare(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1)
{
    drawLine(grid, x0, y0, x1, y0);
    drawLine(grid, x1, y0, x1, y1);
    drawLine(grid, x1, y1, x0, y1);
    drawLine(grid, x0, y1, x0, y0);
}

void drawPolygon(char grid[GRID_HEIGHT][GRID_WIDTH], int vertices[][2], int count)
{
    int i;

    for (i = 0; i < count; i++) {
        int next = (i + 1) % count;
        drawLine(grid, vertices[i][0], vertices[i][1], vertices[next][0], vertices[next][1]);
    }
}

void drawLineDDA(char grid[GRID_HEIGHT][GRID_WIDTH], int x0, int y0, int x1, int y1)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int steps;
    float stepX;
    float stepY;
    float x;
    float y;
    int i;

    if (dx > dy) {
        steps = dx;
    } else {
        steps = dy;
    }

    if (steps == 0) {
        setPixel(grid, x0, y0);
        return;
    }

    stepX = (float)(x1 - x0) / (float)steps;
    stepY = (float)(y1 - y0) / (float)steps;
    x = (float)x0;
    y = (float)y0;

    for (i = 0; i <= steps; i++) {
        setPixel(grid, (int)(x + 0.5f), (int)(y + 0.5f));
        x += stepX;
        y += stepY;
    }
}
