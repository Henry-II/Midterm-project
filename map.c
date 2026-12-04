#include <stdio.h>
#include <stdlib.h>

#include "memory_tracker.h"
#define N 100 /* size of row to read row in .map file */
#define MAP "level1.map"

int max_rows = -1;
int max_cols = -1;
static int i = 0, j = 0; /* Static hides the variables from other files to avoid conflict */
char **grid;

void get_rows_cols(){ /* Returns amount of rows and columns for dynamic 2D array */

    char row[N]; /* row is used to read a row in .map file and store it */
    int cols = 0, rows = 0; /* for counting rows and columns of the map */
    int run0 = 0; /* run0 is like a bool to ignore rows after === */
    int run1 = 0; /* this run1 is a bool to ignore counting cols for 2nd time */

    FILE *file = fopen(MAP, "r"); /* Opens the file */

    if(file == NULL){ /* Checks for file's existance */
        printf("Cannot open file!\n");
        exit(1);
    }
    
    while(fgets(row, sizeof(row), file) != NULL){
    
        if(row[0] == '#' && row[1] == ' '){ /* Ignore rows that start with commments */
            continue;
        } else if(row[0] == '=' && row[1] == '=' && row[2] == '='){ /* run0 becomes 1. This tells that there is no need to read rows after === */
            run0 = 1;
        } else if(run0 == 1){ /* Ignores the rows after === */
            continue;
        } else{

            if(row[0] == '#' && row[1] == '#' && run1 != 1){ /* If row starts with ##, we count all the elements of row */
                for(i = 0; i < N; i++){
                    if(row[i] == '#'){
                        cols++;
                    }
                }
                run1 = 1;
            }
            rows++;
        }

    }

    max_rows = rows;
    max_cols = cols;

    fclose(file);

}


void create_dynamic_2d_array(int rows, int cols){

    char row[N]; /* row is used to read a row in .map file and store it */
    int run0 = 0; /* run0 is like a bool to ignore rows after === */
    int k = 0; /* for counting columns */

    /* Opens again the .map file and assigns values to the new created dynamic 2D array */
    FILE *file = fopen(MAP, "r");

    if(file == NULL){ /* Checks for file's existance */
        printf("Cannot open file!\n");
        exit(1);
    }

    while(fgets(row, sizeof(row), file) != NULL){
    
        if(row[0] == '#' && row[1] == ' '){
            continue;
        } else if(row[0] == '=' && row[1] == '=' && row[2] == '='){
            run0 = 1;
        } else if(run0 == 1){
            continue;
        } else{
            
            for(j = 0; j < cols; j++){
                grid[k][j] = row[j];
            }
            k++;
        }

    }

    fclose(file);

}

void malloc_dynamic_2d_array(int rows, int cols){

    MALLOC(rows, cols);

}

void free_dynamic_2d_array(int rows){

    FREE(rows);

}