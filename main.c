#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "engine.h"
#include "map.h"
#include "memory_tracker.h"
#include "inventory.h"

/* gcc -ansi -pedantic -Wall main.c map.c engine.c memory_tracker.c -o game */
/* To run C files with strict C89 compliance */

/* This function clears the terminal */
static void clearScreen(void){
    printf("\033[H\033[J");
    fflush(stdout);
}

/* Prints the whole map on the screen.
   The hero is not stored in grid, so when we reach the hero's place we print P instead of the tile */
static void print_map(int herox, int heroy){

    int row;
    int col;

    for (row = 0; row < max_rows; row++) {      /* one line of the map at a time */

        for (col = 0; col < max_cols; col++) {  /* one tile of that line at a time */

            if (row == heroy && col == herox) {
                putchar('P');                   /* the hero stands here */
            }
            else {
                putchar(grid[row][col]);        /* the tile from the map file */
            }

        }

        putchar('\n');                          /* line finished, go to the next one */
    }

}

int main(void){

    int herox = 0, heroy = 0;
    char direction;
    int flag; /* information about the movement: 0 blocked, 1 moved, 2 item */
    int running = 1;

    get_rows_cols(); /* Finds the amount of rows and columns for the dynamic 2D array */
    createHead();
    malloc_dynamic_2d_array(max_rows, max_cols);
    create_dynamic_2d_array(max_rows, max_cols);

    if (!map_find_player(grid, max_rows, max_cols, &herox, &heroy)) {
        printf("Player not found!\n");
        free_dynamic_2d_array(max_rows);
        getMemoryCount();
        return 1;
    }

    print_map(herox, heroy);

    while (running) {

        printf("Enter direction (W/A/S/D, Q to quit): ");

        if (scanf(" %c", &direction) != 1) {
            printf("Error reading direction!\n");
            break;
        }

        clearScreen();

        direction = (char)toupper((unsigned char)direction);
        
        if (direction == 'Q') {
            running = 0;
        }
        else if (direction == 'W' || direction == 'A' || direction == 'S' || direction == 'D') {

            projectedCoord(herox, heroy, direction);
            if (grid[projected_y][projected_x] == 'M') {

                printf("You found a magic potion!\n");
                pickupItem(head, 'M');
                if(BOOL != 1){
                    grid[projected_y][projected_x] = '.'; /* Remove the potion from the map */
                }
                
            } else if (grid[projected_y][projected_x] == 'S') {

                printf("You found a sword!\n");
                pickupItem(head, 'S');
                if(BOOL != 1){
                    grid[projected_y][projected_x] = '.'; /* Remove the potion from the map */
                }

            } else if (grid[projected_y][projected_x] == 'K') {

                printf("You found a key!\n");
                pickupItem(head, 'K');
                if(BOOL != 1){
                    grid[projected_y][projected_x] = '.'; /* Remove the potion from the map */
                }
            }
            if (boundary_check(projected_x, projected_y, max_cols, max_rows)) {
                flag = 0;
            }
            else {
                flag = check_projected_coords(projected_x, projected_y, max_cols, max_rows, grid[projected_y][projected_x]);
            }

            if (flag == 1 || flag == 2) {
                herox = projected_x;
                heroy = projected_y;
            }
            else {
                printf("Path blocked!\n");
            }
        }
        else {
            printf("Invalid direction! Please enter W, A, S, D or Q.\n");
        }

        print_map(herox, heroy);
        printInventory(head);
    }

    
    
    freeHead();
    free_dynamic_2d_array(max_rows);
    getMemoryCount();
    return 0;
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "engine.h"
#include "map.h"
#include "memory_tracker.h"

/* gcc -ansi -pedantic -Wall main.c map.c engine.c memory_tracker.c -o game */
/* To run C files with strict C89 compliance */

/* This function clears the terminal */
static void clearScreen(void){
    printf("\033[H\033[J");
    fflush(stdout);
}

/* Prints the whole map on the screen.
   The hero is not stored in grid, so when we reach the hero's place we print P instead of the tile */
static void print_map(int herox, int heroy){

    int row;
    int col;

    for (row = 0; row < max_rows; row++) {      /* one line of the map at a time */

        for (col = 0; col < max_cols; col++) {  /* one tile of that line at a time */

            if (row == heroy && col == herox) {
                putchar('P');                   /* the hero stands here */
            }
            else {
                putchar(grid[row][col]);        /* the tile from the map file */
            }

        }

        putchar('\n');                          /* line finished, go to the next one */
    }

}

int main(void){

    int herox = 0, heroy = 0;
    char direction;
    int flag; /* information about the movement: 0 blocked, 1 moved, 2 item */
    int running = 1;

    get_rows_cols(); /* Finds the amount of rows and columns for the dynamic 2D array */

    malloc_dynamic_2d_array(max_rows, max_cols);
    create_dynamic_2d_array(max_rows, max_cols);

    if (!map_find_player(grid, max_rows, max_cols, &herox, &heroy)) {
        printf("Player not found!\n");
        free_dynamic_2d_array(max_rows);
        getMemoryCount();
        return 1;
    }

    print_map(herox, heroy);

    while (running) {

        printf("Enter direction (W/A/S/D, Q to quit): ");

        if (scanf(" %c", &direction) != 1) {
            printf("Error reading direction!\n");
            break;
        }

        clearScreen();

        direction = (char)toupper((unsigned char)direction);

        if (direction == 'Q') {
            running = 0;
        }
        else if (direction == 'W' || direction == 'A' || direction == 'S' || direction == 'D') {

            projectedCoord(herox, heroy, direction);

            if (boundary_check(projected_x, projected_y, max_cols, max_rows)) {
                flag = 0;
            }
            else {
                flag = check_projected_coords(projected_x, projected_y, max_cols, max_rows, grid[projected_y][projected_x]);
            }

            if (flag == 1 || flag == 2) {
                herox = projected_x;
                heroy = projected_y;
            }
            else {
                printf("Path blocked!\n");
            }
        }
        else {
            printf("Invalid direction! Please enter W, A, S, D or Q.\n");
        }

        print_map(herox, heroy);
    }

    free_dynamic_2d_array(max_rows);
    getMemoryCount();
    return 0;
}