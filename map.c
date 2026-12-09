#include <stdio.h>
#include <stdlib.h>

#include "map.h"
#include "memory_tracker.h"
#define N 1000 /* size of row to read row in .map file */

int max_rows = -1;
int max_cols = -1;
char **grid;

static int read_row(FILE *file, char *row){

    int len;

    while(fgets(row, N, file) != NULL){

        if(row[0] == '=' && row[1] == '=' && row[2] == '='){ /* === means: ignore everything after */
            return 0;
        }

        /* A comment is # followed by a space (or the end of the line).
           A wall row like #P...# also starts with #, so we need the 2nd character. */
        if(row[0] == '#' && row[1] <= ' '){
            continue;
        }

        len = 0;
        while(row[len] != '\0' && row[len] != '\n' && row[len] != '\r'){
            len++;
        }

        if(len > 0){
            return len;
        }
    }

    return 0;
}





void get_rows_cols(){ /* Returns amount of rows and columns for dynamic 2D array */

    char row[N]; /* row is used to read a row in .map file and store it */
    int cols = 0, rows = 0; /* for counting rows and columns of the map */
    int len = 0;

    FILE *file = fopen("level1.map", "r"); /* Opens the file */

    if(file == NULL){ /* Checks for file's existance */
        printf("Cannot open file!\n");
        exit(1);
    }
    
    len = read_row(file, row);
    while(len > 0){
    
        if(len > cols){ /* Ignore rows that start with commments */
           cols = len;
        } 
        rows++;
        len = read_row(file, row);
    }

    fclose(file);

    if(rows == 0){
        printf("No rows found in the map file!\n");
        exit(1);
    }

    max_rows = rows;
    max_cols = cols;

}


void create_dynamic_2d_array(int rows, int cols){

    char row[N]; /* row is used to read a row in .map file and store it */
    int len = 0;
    int k = 0; /* for counting columns */
    int j = 0; /* for counting rows */
    /* Opens again the .map file and assigns values to the new created dynamic 2D array */
    FILE *file = fopen("level1.map", "r");

    if(file == NULL){ /* Checks for file's existance */
        printf("Cannot open file!\n");
        free_dynamic_2d_array(rows);
        exit(1);
    }

    for(k = 0; k < rows; k++){
        len = read_row(file, row);
        for(j = 0; j < cols; j++){
            if(j < len){
                grid[k][j] = row[j];
            } else {
                grid[k][j] = ' '; /* Fill the rest of the row with spaces */
            }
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

int map_find_player(char **grid, int total_rows, int total_cols, int *x, int *y)
{
    int r;
    int c;

    for (r = 0; r < total_rows; r++) {
        for (c = 0; c < total_cols; c++) {
            if (grid[r][c] == 'P') {
                *x = c;
                *y = r;
                grid[r][c] = '.';
                return 1;
            }
        }
    }
    return 0;
#include <stdio.h>
#include <stdlib.h>

#include "map.h"
#include "memory_tracker.h"
#define N 1000 /* size of row to read row in .map file */

int max_rows = -1;
int max_cols = -1;
char **grid;

static int read_row(FILE *file, char *row){

    int len;

    while(fgets(row, N, file) != NULL){

        if(row[0] == '=' && row[1] == '=' && row[2] == '='){ /* === means: ignore everything after */
            return 0;
        }

        /* A comment is # followed by a space (or the end of the line).
           A wall row like #P...# also starts with #, so we need the 2nd character. */
        if(row[0] == '#' && row[1] <= ' '){
            continue;
        }

        len = 0;
        while(row[len] != '\0' && row[len] != '\n' && row[len] != '\r'){
            len++;
        }

        if(len > 0){
            return len;
        }
    }

    return 0;
}





void get_rows_cols(){ /* Returns amount of rows and columns for dynamic 2D array */

    char row[N]; /* row is used to read a row in .map file and store it */
    int cols = 0, rows = 0; /* for counting rows and columns of the map */
    int len = 0;

    FILE *file = fopen("level1.map", "r"); /* Opens the file */

    if(file == NULL){ /* Checks for file's existance */
        printf("Cannot open file!\n");
        exit(1);
    }
    
    len = read_row(file, row);
    while(len > 0){
    
        if(len > cols){ /* Ignore rows that start with commments */
           cols = len;
        } 
        rows++;
        len = read_row(file, row);
    }

    fclose(file);

    if(rows == 0){
        printf("No rows found in the map file!\n");
        exit(1);
    }

    max_rows = rows;
    max_cols = cols;

}


void create_dynamic_2d_array(int rows, int cols){

    char row[N]; /* row is used to read a row in .map file and store it */
    int len = 0;
    int k = 0; /* for counting columns */
    int j = 0; /* for counting rows */
    /* Opens again the .map file and assigns values to the new created dynamic 2D array */
    FILE *file = fopen("level1.map", "r");

    if(file == NULL){ /* Checks for file's existance */
        printf("Cannot open file!\n");
        free_dynamic_2d_array(rows);
        exit(1);
    }

    for(k = 0; k < rows; k++){
        len = read_row(file, row);
        for(j = 0; j < cols; j++){
            if(j < len){
                grid[k][j] = row[j];
            } else {
                grid[k][j] = ' '; /* Fill the rest of the row with spaces */
            }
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

int map_find_player(char **grid, int total_rows, int total_cols, int *x, int *y)
{
    int r;
    int c;

    for (r = 0; r < total_rows; r++) {
        for (c = 0; c < total_cols; c++) {
            if (grid[r][c] == 'P') {
                *x = c;
                *y = r;
                grid[r][c] = '.';
                return 1;
            }
        }
    }
    return 0;
}