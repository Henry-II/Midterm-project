#ifndef ENGINE_H
#define ENGINE_H

extern int projected_x;
extern int projected_y;

void projectedCoord(int x, int y, char direction);
int boundary_check(int x, int y, int max_cols, int max_rows);
int wall_check(char cell);
int item_check(char cell);
int check_projected_coords(int x, int y, int max_cols, int max_rows, char cell); 


#ifndef ENGINE_H
#define ENGINE_H

extern int projected_x;
extern int projected_y;

void projectedCoord(int x, int y, char direction);
int boundary_check(int x, int y, int max_cols, int max_rows);
int wall_check(char cell);
int item_check(char cell);
int check_projected_coords(int x, int y, int max_cols, int max_rows, char cell); 


#endif