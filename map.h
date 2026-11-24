#ifndef MAP_H
#define MAP_H

typedef struct {
    int rows;
    int cols;
    char **tiles;
} Map;

int generateMap(Map *map, int rows, int cols);
void displayMap(const Map *map);
void freeMap(Map *map);

#endif