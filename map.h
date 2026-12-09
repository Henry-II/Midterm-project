#ifndef MAP_H
#define MAP_H

extern int max_rows;
extern int max_cols;
extern char **grid;

void get_rows_cols();
void create_dynamic_2d_array(int rows, int cols);
void malloc_dynamic_2d_array(int rows, int cols);
void free_dynamic_2d_array(int rows);
int map_find_player(char **grid, int total_rows, int total_cols, int *x, int *y);
#ifndef MAP_H
#define MAP_H

extern int max_rows;
extern int max_cols;
extern char **grid;

void get_rows_cols();
void create_dynamic_2d_array(int rows, int cols);
void malloc_dynamic_2d_array(int rows, int cols);
void free_dynamic_2d_array(int rows);
int map_find_player(char **grid, int total_rows, int total_cols, int *x, int *y);
#endif