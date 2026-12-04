#include <stdio.h>
#include <stdlib.h>

#include "map.h"
#include "memory_tracker.h"

int main(){

    get_rows_cols(); /* Returns amount of rows and columns for dynamic 2D array */

    
    malloc_dynamic_2d_array(max_rows, max_cols);
    create_dynamic_2d_array(max_rows, max_cols);


    printf("\n");
    for (int i = 0; i < max_rows; i++) {
        for (int j = 0; j < max_cols; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

    free_dynamic_2d_array(max_rows);
    
    getMemoryCount();
    


    return 0;
}