#include <stdio.h>
#include "engine.h"
#include <stdlib.h>
#include <ctype.h>

#include "engine.h"
#include "map.h"
#include "memory_tracker.h"

/*gcc -ansi -pedantic -Wall main.c map.c engine.c memory_tracker.c -o game*/
/* To run C files with strict C89 complience */

void clearScreen(){ /* This function clears the terminal */
    printf("\033[H\033[J");
    fflush(stdout);
}

static void print_map(int herox, int heroy){/* Prints the whole map. The hero is not stored in grid, so we draw P on top. */
    int i, j;
    for (i = 0; i < max_rows; i++) {
        for (j = 0; j < max_cols; j++) {
            if (i == heroy && j == herox) {
                printf("P");
            }
            else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main(){
    int herox = 0, heroy = 0;
    char direction;
    int flag;
    int running = 1;

    get_rows_cols(); /* Returns amount of rows and columns for dynamic 2D array */
    malloc_dynamic_2d_array(max_rows, max_cols);
    create_dynamic_2d_array(max_rows, max_cols);
    
if (!map_find_player(grid, max_rows, max_cols,
                         &herox, &heroy)) {
        printf("Player not found!\n");
        free_dynamic_2d_array(max_rows);
        getMemoryCount();
        return 1;
    }
    
    print_map(herox, heroy);

    while (running) {
        printf("Enter direction: ");
        
        if (scanf(" %c", &direction) != 1) {
            printf("Error reading direction!\n");
            break;
        }
        
        clearScreen();
        
        direction = (char)toupper((unsigned char)direction);
        
        if (direction == 'Q') {
            running = 0;
        }

        projectedCoord(herox, heroy, direction);

        flag = check_projected_coords(projected_x, projected_y, max_cols, max_rows, grid[projected_y][projected_x]);
            
        if(flag ==1 || flag == 2){
                herox = projected_x;
                heroy = projected_y;    
        } else {
            printf("Path blocked!\n");
        }

        print_map(herox, heroy);
    }
    
    free_dynamic_2d_array(max_rows);
    getMemoryCount();
    return 0;
}    
