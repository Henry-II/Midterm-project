#ifndef MAP_H
#define MAP_H

extern int max_rows;
extern int max_cols;
extern char **grid;

void get_rows_cols();
void create_dynamic_2d_array(int rows, int cols);
void malloc_dynamic_2d_array(int rows, int cols);
void free_dynamic_2d_array(int rows);

#endif