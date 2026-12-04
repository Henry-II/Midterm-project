#include <stdio.h>
#include "engine.h"
#include <stdlib.h>
#include "map.h"
#include "memory_tracker.h"

int i = 0, j = 0;

/* These are temporary variables */
int herox = 0, heroy = 0;
char direction = 'D';

int flag; /* This variable contains informaiton about movement*/

/* gcc -ansi -pedantic -Wall main.c -o game */
/* To run C files with strict C89 complience */

int main(){

    get_rows_cols(); /* Returns amount of rows and columns for dynamic 2D array */

    
    malloc_dynamic_2d_array(max_rows, max_cols);
    create_dynamic_2d_array(max_rows, max_cols);
    
    projectedCoord(herox, heroy, direction); /* Returns projected coordinates of the hero which depends on the direction */

    /* This variable contains informaiton about movement*/
    flag = check_projected_coords(projected_x, projected_y, max_rows, max_cols, grid[projected_x][projected_y]);

    /* Prints the 2D array */
    
    for (i = 0; i < max_rows; i++) {
        for (j = 0; j < max_cols; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

    free_dynamic_2d_array(max_rows);
    
    getMemoryCount();

    return 0;
}  