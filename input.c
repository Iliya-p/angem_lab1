#include "input.h"

#include <stdio.h>
#include <stdlib.h>

#include "grid.h"

static void clearInputLine(void)
{
    int symbol = getchar();
    while (symbol != '\n' && symbol != EOF) {
        symbol = getchar();
    }
}

int readCoordinate(const char *axisName, int maximum)
{
    int value;
    int status;
    do {
        printf("%s (0..%d): ", axisName, maximum);
        status = scanf("%d", &value);
        if (status == EOF) {
            exit(EXIT_FAILURE);
        }
        clearInputLine();
    } while (status != 1 || value < 0 || value > maximum);
    return value;
}

void readPoint(int *x, int *y)
{
    *x = readCoordinate("  x", GRID_WIDTH - 1);
    *y = readCoordinate("  y", GRID_HEIGHT - 1);
}
