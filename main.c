#include <stdio.h>
#include <stdlib.h>

#include "map.h"
#include "memory_tracker.h"

int i = 0, j = 0;

/* gcc -ansi -pedantic -Wall main.c -o game */
/* To run C files with strict C89 complience */
int main(){

    get_rows_cols(); /* Returns amount of rows and columns for dynamic 2D array */

    
    malloc_dynamic_2d_array(max_rows, max_cols);
    create_dynamic_2d_array(max_rows, max_cols);


    printf("\n");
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