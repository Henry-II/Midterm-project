#include <stdio.h>
#include <ctype.h>
#include "engine.h"
#include "map.h"
#include "memory_tracker.h"

int i = 0, j = 0;

/* These are temporary variables */
char direction;

int flag; /* This variable contains informaiton about movement*/

/* gcc -ansi -pedantic -Wall main.c -o game */
/* To run C files with strict C89 complience */

/* This function clears the terminal */
void clearScreen(){
    printf("\033[H\033[J");
    fflush(stdout);
}

int main(){

    get_rows_cols(); /* Returns amount of rows and columns for dynamic 2D array */

    
    malloc_dynamic_2d_array(max_rows, max_cols); /* Allocates memory for 2D array*/
    create_dynamic_2d_array(max_rows, max_cols); /* creates dynamic 2D array and assigns values */
    
    /* Prints the 2D array */
    for (i = 0; i < max_rows; i++) {
        for (j = 0; j < max_cols; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

    /* Asks for input */
    printf("Enter your action (W,A,S,D): ");
    scanf(" %c", &direction);
    /* Change to upper case */
    direction = (char)toupper((unsigned int)direction);
    printf(" %c\n", direction);
    
    while(direction != 'Q'){ 

        findCurrentPlayersCoord(); /* Returns current Player's coordinates on the map */
        projectedCoord(player_x, player_y, direction); /* Returns projected coordinates of the hero which depends on the direction */
        
        /* This variable(flag) contains informaiton about movement*/
        /*
            -1 - error
            0 - for blocked 
            1 - for successful move
            2 - for item pickup
        */
        flag = check_projected_coords(projected_x, projected_y, max_rows, max_cols, grid[projected_x][projected_y]);

        clearScreen();
        if(flag == 1){
            grid[projected_x][projected_y] = 'P';
            grid[player_x][player_y] = '.';

            for (i = 0; i < max_rows; i++) {
                for (j = 0; j < max_cols; j++) {
                    printf("%c", grid[i][j]);
                }
                printf("\n");
            }
        }else if(flag == 0){
            /* Prints the 2D array */
            for (i = 0; i < max_rows; i++) {
                for (j = 0; j < max_cols; j++) {
                    printf("%c", grid[i][j]);
                }
                printf("\n");
            }
            printf("Path is blocked\n");
        }else if(flag == -1){
            printf("%d\n", flag);
            printf("Error\n");
        }

        printf("Enter your action (W,A,S,D): ");
        scanf(" %c", &direction);
        printf("\n");
        
    }

    free_dynamic_2d_array(max_rows);
    printf("Player's coordinates: %d, %d\n", player_x, player_y);
    getMemoryCount();

    return 0;
}