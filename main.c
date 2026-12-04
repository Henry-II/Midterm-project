#include <stdio.h>
#include "engine.h"



/* These are input variables for engine.c */
int herox = 0, heroy = 0;
int n = 0;
char direction = 'A';
char array[5][5];


/* Don't touch this variable*/
int flag;

int main(){


    /* This function returns projected coords */
    /* Input parameters are hero's coordinates and the direction from the user */
    projectedCoord(herox, heroy, direction);

    /* This variable contains informaiton about movement*/
    flag = check_projected_coords(projected_x, projected_y, n, n, array[projected_x][projected_y]);
    
    

    return 0;
}