#include <stdio.h>
#include <string.h>
#include "memory_tracker.h"
#include "map.h"

#define LINE_SIZE 4096

/* 1: reading a map file */

/* A comment line starts with '#' followed by a space (or nothing).
   We cannot just test "starts with #", because wall rows such as
   "#P....#" also start with '#' and must be kept. */
static int is_comment(const char *line)
{
    return line[0] == '#' && (line[1] == ' ' || line[1] == '\0');
}

/* The footer starts with === and everything after it is ignored. */
static int is_separator(const char *line)
{
    return line[0] == '=' && line[1] == '=' && line[2] == '=';
}

/* Reads the next real map row into line.
   Returns 1 if a row was read, 0 at the end of the map.
   Both passes over the file use this one function, so they always agree. */
static int read_map_row(FILE *fp, char *line)
{
    size_t len;

    while (fgets(line, LINE_SIZE, fp) != NULL) {
        /* Remove the \n (and the \r that Windows files have) at the end */
        len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            len--;
            line[len] = '\0';
        }

        if (is_separator(line)) {
            return 0;
        }
        if (is_comment(line) || line[0] == '\0') {
            continue;
        }
        return 1;
    }
    return 0;
}

/* Loads the map in two passes:
     pass 1: count the rows and find the longest row
     pass 2: allocate exactly that much memory, then copy the rows in

   grid is a "pointer to a char**" so we can hand the new array back:

     *grid ---> [ row0 ] ---> "#####"
                [ row1 ] ---> "#P..#"
                [ row2 ] ---> "#####"                                   */
int map_load(const char *filename, char ***grid, int *total_rows, int *total_cols)
{
    FILE *fp;
    char line[LINE_SIZE];
    char **rows;
    int n_rows;
    int n_cols;
    int len;
    int r;
    int c;

    *grid = NULL;
    *total_rows = 0;
    *total_cols = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return MAP_ERR_OPEN;
    }

    /* Pass 1: measure */
    n_rows = 0;
    n_cols = 0;
    while (read_map_row(fp, line)) {
        len = (int)strlen(line);
        if (len > n_cols) {
            n_cols = len;
        }
        n_rows++;
    }
    if (n_rows == 0 || n_cols == 0) {
        fclose(fp);
        return MAP_ERR_EMPTY;
    }

    /* Allocate the array of row pointers */
    rows = (char **)MALLOC(n_rows * sizeof(char *));
    if (rows == NULL) {
        fclose(fp);
        return MAP_ERR_MEMORY;
    }

    /* Pass 2: go back to the start of the file and fill the rows */
    rewind(fp);
    for (r = 0; r < n_rows; r++) {
        read_map_row(fp, line);
        rows[r] = (char *)MALLOC(n_cols + 1);
        if (rows[r] == NULL) {
            map_free(rows, r);
            fclose(fp);
            return MAP_ERR_MEMORY;
        }
        len = (int)strlen(line);
        for (c = 0; c < n_cols; c++) {
            /* Short rows are padded with spaces so every row has the same width */
            if (c < len) {
                rows[r][c] = line[c];
            } else {
                rows[r][c] = ' ';
            }
        }
        rows[r][n_cols] = '\0';
    }
    fclose(fp);

    *grid = rows;
    *total_rows = n_rows;
    *total_cols = n_cols;
    return MAP_OK;
}

void map_free(char **grid, int total_rows)
{
    int r;

    if (grid == NULL) {
        return;
    }
    for (r = 0; r < total_rows; r++) {
        FREE(grid[r]);
    }
    FREE(grid);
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

const char *map_error_text(int code)
{
    switch (code) {
    case MAP_ERR_OPEN:
        return "file missing or unreadable";
    case MAP_ERR_EMPTY:
        return "file contains no map rows";
    case MAP_ERR_MEMORY:
        return "out of memory";
    default:
        return "unknown error";
    }
}
