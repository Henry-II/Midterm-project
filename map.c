#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "map.h"
#include "memory_tracker.h"
#define N 1000 /* size of row to read row in .map file */

#define ITEM_TYPES 4
#define ITEM_SPAWN_PERCENT 30 /* chance for each original item to come back */

static const char item_symbols[] = "MSKA";
static int item_totals[ITEM_TYPES]; /* items on the map as first loaded */

int max_rows = -1;
int max_cols = -1;
char **grid;

/* Returns 1 when a line starting with # is a comment and not a row of walls.
   A wall row holds only map symbols; "# " rows must also end with a wall. */
static int is_comment(const char *row, int len){
    int i;
    int last = 0;

    if(row[0] != '#'){
        return 0;
    }

    for(i = 0; i < len; i++){
        if(strchr("#.PEMSKA ", row[i]) == NULL){
            return 1;
        }
        if(row[i] != ' '){
            last = i;
        }
    }

    return len == 1 || (row[1] == ' ' && row[last] != '#');
}

/* Reads the next map row, skipping comments and blank lines. Returns its
   length, or 0 at the end of the file or at the === footer. */
static int read_row(FILE *file, char *row){

    int len;

    while(fgets(row, N, file) != NULL){

        if(row[0] == '=' && row[1] == '=' && row[2] == '='){ /* === means: ignore everything after */
            return 0;
        }

        len = 0;
        while(row[len] != '\0' && row[len] != '\n' && row[len] != '\r'){
            len++;
        }

        if(len > 0 && !is_comment(row, len)){
            return len;
        }
    }

    return 0;
}


/* First pass over the map file: finds the number of rows and columns. */
void get_rows_cols(){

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


/* Second pass over the map file: copies each row into the grid and pads
   short rows with spaces. */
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

/* Allocates the grid through the memory tracker. */
void malloc_dynamic_2d_array(int rows, int cols){

    MALLOC(rows, cols);

}

/* Releases the grid through the memory tracker. */
void free_dynamic_2d_array(int rows){

    FREE(rows);

}

/* Finds the starting P, stores its position and turns that tile into floor.
   Returns 1 if found, 0 otherwise. */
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

/* Count the items on the freshly loaded map; a reset never spawns more. */
void map_remember_items(void){
    int r, c, i;

    for(i = 0; i < ITEM_TYPES; i++){
        item_totals[i] = 0;
        for(r = 0; r < max_rows; r++){
            for(c = 0; c < max_cols; c++){
                if(grid[r][c] == item_symbols[i]){
                    item_totals[i]++;
                }
            }
        }
    }
}

/* Mark with ',' every floor tile the player can walk to. Anything outside the
   walls is never reached, whatever the map's shape. */
static void mark_reachable(int player_x, int player_y){
    int r, c, changed;

    grid[player_y][player_x] = ',';
    do{
        changed = 0;
        for(r = 0; r < max_rows; r++){
            for(c = 0; c < max_cols; c++){
                if(grid[r][c] == '.' &&
                   ((r > 0 && grid[r - 1][c] == ',') ||
                    (r < max_rows - 1 && grid[r + 1][c] == ',') ||
                    (c > 0 && grid[r][c - 1] == ',') ||
                    (c < max_cols - 1 && grid[r][c + 1] == ','))){
                    grid[r][c] = ',';
                    changed = 1;
                }
            }
        }
    } while(changed);
}

/* Put symbol on a random reachable tile that is not within 1 tile (diagonals
   included) of the player. Does nothing when no such tile is left. */
static void place_randomly(char symbol, int player_x, int player_y){
    int r, c;
    int found = 0;
    int pick_r = 0, pick_c = 0;

    for(r = 0; r < max_rows; r++){
        for(c = 0; c < max_cols; c++){
            if(grid[r][c] == ',' &&
               (abs(r - player_y) > 1 || abs(c - player_x) > 1)){
                /* Each eligible tile ends up equally likely to be picked. */
                found++;
                if(rand() % found == 0){
                    pick_r = r;
                    pick_c = c;
                }
            }
        }
    }

    if(found > 0){
        grid[pick_r][pick_c] = symbol;
    }
}

/* Remove all items, then spawn one new enemy and possibly some new items. */
void map_reset(int player_x, int player_y){
    int r, c, i, n;

    for(r = 0; r < max_rows; r++){
        for(c = 0; c < max_cols; c++){
            if(grid[r][c] == 'M' || grid[r][c] == 'S' || grid[r][c] == 'K' ||
               grid[r][c] == 'A' || grid[r][c] == 'E'){
                grid[r][c] = '.';
            }
        }
    }

    mark_reachable(player_x, player_y);

    /* The enemy goes first so items can never take its last free tile. */
    place_randomly('E', player_x, player_y);

    for(i = 0; i < ITEM_TYPES; i++){
        for(n = 0; n < item_totals[i]; n++){
            if(rand() % 100 < ITEM_SPAWN_PERCENT){
                place_randomly(item_symbols[i], player_x, player_y);
            }
        }
    }

    for(r = 0; r < max_rows; r++){
        for(c = 0; c < max_cols; c++){
            if(grid[r][c] == ','){
                grid[r][c] = '.';
            }
        }
    }
}
