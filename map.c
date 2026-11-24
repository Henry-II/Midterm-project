#include <stdio.h>
#include <stdlib.h>
#include "map.h"
#include "memory_tracker.h"

/* Create a random map */
int generateMap(Map *map, int rows, int cols)
{
    int i, j;

    if (rows < 5 || cols < 5) {
        return 0;
    }

    map->rows = rows;
    map->cols = cols;
    map->tiles = NULL;

    /* Allocate memory for rows */
    map->tiles = (char **)MALLOC(rows * sizeof(char *));

    if (map->tiles == NULL) {
        return 0;
    }

    /* Initialize row pointers */
    for (i = 0; i < rows; i++) {
        map->tiles[i] = NULL;
    }

    /* Create each row */
    for (i = 0; i < rows; i++) {
        map->tiles[i] = (char *)MALLOC(cols * sizeof(char));

        if (map->tiles[i] == NULL) {
            freeMap(map);
            return 0;
        }
    }

    /* Generate terrain */
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {

            /* Map border */
            if (i == 0 || i == rows - 1 ||
                j == 0 || j == cols - 1) {
                map->tiles[i][j] = '#';
            }
            /* Keep a clear path through the middle */
            else if (i == rows / 2 || j == cols / 2) {
                map->tiles[i][j] = '.';
            }
            /* Random walls */
            else if (rand() % 100 < 25) {
                map->tiles[i][j] = '#';
            }
            /* Empty space */
            else {
                map->tiles[i][j] = '.';
            }
        }
    }

    return 1;
}

/* Display the map */
void displayMap(const Map *map)
{
    int i, j;

    if (map == NULL || map->tiles == NULL) {
        return;
    }

    for (i = 0; i < map->rows; i++) {
        for (j = 0; j < map->cols; j++) {
            printf("%c ", map->tiles[i][j]);
        }
        printf("\n");
    }
}

/* Release map memory */
void freeMap(Map *map)
{
    int i;

    if (map == NULL || map->tiles == NULL) {
        return;
    }

    for (i = 0; i < map->rows; i++) {
        FREE(map->tiles[i]);
    }

    FREE(map->tiles);

    map->tiles = NULL;
    map->rows = 0;
    map->cols = 0;
}