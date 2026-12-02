#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "engine.h"
#include "memory_tracker.h"

struct Player{ /*struct which contains Player's coordinates (temporary)*/
    int x;
    int y;
};

int main(){

    int n = 7; /* Size of static 2D array */

    /* Generates random hero coordinates */
    srand(time(NULL));
    int random_x = rand() % n;
    int random_y = rand() % n;

    /* These are all input parameters for engine module */
    char array[n][n]; /* 2D array (Not yet dynamic)*/
    struct Player hero = {random_x, random_y}; /* Player's coordinates */
    char direction; /* The requested direction (w,a,s,d) */


    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            array[i][j] = '.';
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(i == hero.x && j == hero.y){
                printf("H ");
            }else{
                printf("%c ", array[i][j]);
            }    
        }
        printf("\n");
    }

    scanf("Enter command(w,a,s,d): %c", &direction);

    printf("Your direction is %c!", direction);

    return 0;
}