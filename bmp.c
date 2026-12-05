#include "bmp.h"

#include <stdio.h>

#define BMP_HEADER_SIZE 54
#define BMP_COLOR_DEPTH 3
#define FILL_SYMBOL '*'

// Пишет число младшим байтом вперёд — BMP требует little-endian
static void writeValue(FILE *file, unsigned int value, int byteCount)
{
    while (byteCount-- > 0) {
        putc(value & 0xFF, file);
        value >>= 8;
    }
}

static unsigned int chooseColor(char symbol)
{
    if (symbol == PIXEL_CHAR)  return 0x000000; 
    if (symbol == FILL_SYMBOL) return 0x5AA0DC;  
    return 0xFFFFFF;                          
}

int saveGridBmp(const char grid[GRID_HEIGHT][GRID_WIDTH], const char *fileName, int scale)
{
    FILE *file;
    int widthPixels, heightPixels, rowSize, pad, imageSize, fileSize;
    int pixelRow, pixelColumn, row;
    unsigned int color;

    if (scale < 1) {
        return 0;
    }

    widthPixels  = GRID_WIDTH * scale;
    heightPixels = GRID_HEIGHT * scale;
    rowSize = widthPixels * BMP_COLOR_DEPTH;
    pad = (4 - rowSize % 4) % 4;
    imageSize = (rowSize + pad) * heightPixels;
    fileSize = BMP_HEADER_SIZE + imageSize;

    file = fopen(fileName, "wb");
    if (file == NULL) {
        return 0;
    }

 //Заголовок: 14 байт BITMAPFILEHEADER + 40 байт BITMAPINFOHEADER
    putc('B', file);
    putc('M', file);
    writeValue(file, fileSize, 4);
    writeValue(file, 0, 4);
    writeValue(file, BMP_HEADER_SIZE, 4);

    writeValue(file, 40, 4);
    writeValue(file, widthPixels, 4);
    writeValue(file, heightPixels, 4);
    writeValue(file, 1, 2);
    writeValue(file, 24, 2);
    writeValue(file, 0, 4);
    writeValue(file, imageSize, 4);
    writeValue(file, 2835, 4);
    writeValue(file, 2835, 4);
    writeValue(file, 0, 4);
    writeValue(file, 0, 4);

    for (pixelRow = heightPixels - 1; pixelRow >= 0; pixelRow--) {
        row = pixelRow / scale;

        for (pixelColumn = 0; pixelColumn < widthPixels; pixelColumn++) {
            color = chooseColor(grid[row][pixelColumn / scale]);

            putc(color & 0xFF, file);          
            putc((color >> 8) & 0xFF, file);   
            putc((color >> 16) & 0xFF, file);  
        }

        for (pixelColumn = 0; pixelColumn < pad; pixelColumn++) {
            putc(0, file);
        }
    }

    return fclose(file) == 0;
}
