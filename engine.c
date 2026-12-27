#include <stdio.h>
#include "engine.h"
#include "memory_tracker.h"

int projected_x = -1;
int projected_y = -1;

/* Returns projected coordinates of the Hero based on the direction from the user */
void projectedCoord(int x, int y, char direction){  
    projected_x = x;
    projected_y = y;
    switch (direction){
        case 'W':
            projected_y = y - 1;
            break;
        case 'A':
            projected_x = x - 1;
            break;
        case 'S':
            projected_y = y + 1;
            break;
        case 'D':
            projected_x = x + 1;
            break;
        default:
            printf("Error! Wrong Direction!\n");
            break;
    }
}

/* Checks projected coords for out of boundary (1 - true: out of boundary, 0 - false: inside of boundary) */
int boundary_check(int x, int y, int max_cols, int max_rows){ /*x and y are projected coords*/
    if((x < 0 || x >= max_cols) || (y < 0 || y >= max_rows)){
        return 1;
    }else{
        return 0;
    }
}

/* Checks a tile for a wall or for blank space outside the map's shape
   (1 - blocked, 0 - not blocked). */
int wall_check(char cell){ /* array[i][j] as a parameter*/
    return (cell == '#' || cell == ' ');
}

/* Checks projected coords for magic potion (1 - true: there is potion, 0 - false: no potion) */
int item_check(char cell){
    return (cell == 'M');
}

/*
This function contains sequence of checks
-1 - error
0 - for blocked 
1 - for successful move
2 - for item pickup
*/
int check_projected_coords(int x, int y, int max_cols, int max_rows, char cell){
    if(boundary_check(x, y, max_cols, max_rows) == 1 || wall_check(cell) == 1){
        return 0;
    } else if(item_check(cell) == 1){
        return 2;
    } else if(boundary_check(x, y, max_cols, max_rows) == 0 && wall_check(cell) == 0 && item_check(cell) == 0){
        return 1;
    } else{
        return -1;
    }
}