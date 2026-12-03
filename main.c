/* Compile:  gcc -ansi -Wall main.c map.c memory_tracker.c -o game(or whatever you want the name it) */

#include <stdio.h>
#include "memory_tracker.h"
#include "map.h"

#define DEFAULT_MAP_FILE "map.map"

int main(int argc, char *argv[])
{
    char **grid;
    int rows;
    int cols;
    int px;
    int py;
    int r;
    int c;
    int result;
    const char *map_path;

    /* ---- Which file? ---- */
    if (argc > 1) {
        map_path = argv[1];
    } else {
        map_path = DEFAULT_MAP_FILE;
    }

    /* ---- Load it ---- */
    result = map_load(map_path, &grid, &rows, &cols);
    if (result != MAP_OK) {
        printf("Error: cannot load map '%s' (%s).\n", map_path, map_error_text(result));
        return 1;
    }
    printf("Loaded %d rows x %d cols\n", rows, cols);

    /* ---- Find the player ---- */
    px = -1;   /* -1 = not found, so nothing gets drawn as P */
    py = -1;
    if (map_find_player(grid, rows, cols, &px, &py)) {
        printf("Player start: x=%d, y=%d\n\n", px, py);
    } else {
        printf("No 'P' found in the map.\n\n");
    }

    /* ---- Print the map (map_find_player turned P into '.', so draw P again) ---- */
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            if (r == py && c == px) {
                putchar('P');
            } else {
                putchar(grid[r][c]);
            }
        }
        putchar('\n');
    }

    /* ---- Clean up ---- */
    map_free(grid, rows);

    return 0;
    
}
