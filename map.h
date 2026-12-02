#ifndef MAP_H
#define MAP_H

/* Return codes for the map functions */
#define MAP_OK 0
#define MAP_ERR_OPEN 1
#define MAP_ERR_EMPTY 2
#define MAP_ERR_MEMORY 3

/* Reads a .map file. On success *grid points to an array of rows,
   and *total_rows / *total_cols hold its size. */
int map_load(const char *filename, char ***grid, int *total_rows, int *total_cols);

/* Frees every row, then the array of row pointers. */
void map_free(char **grid, int total_rows);

/* Finds 'P' in the grid, stores its position in *x and *y, and
   replaces it with '.'. Returns 1 if found, 0 if not. */
int map_find_player(char **grid, int total_rows, int total_cols, int *x, int *y);

/* Turns a MAP_ERR_ code into a message */
const char *map_error_text(int code);

#endif
