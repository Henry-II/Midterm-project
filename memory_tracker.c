#include <stdio.h>
#include <stdlib.h>

#include "map.h"
#include "memory_tracker.h"
#include "inventory.h"

int allocationCount = 0;
int freeCount = 0;
static int i = 0; /* Static hides the variables from other files to avoid conflict */

/* Tracked allocation for one map row. */
char* MALLOC1(size_t size){

    char* pointer = malloc(size);

    if(pointer == NULL){
        printf("Memory allocation failed\n");
        exit(1);
    }

    allocationCount++;
    return pointer;

}
/* Tracked allocation for the array of row pointers. */
char** MALLOC2(size_t size){
    char** pointer = malloc(size);

    if(pointer == NULL){
        printf("Memory allocation failed\n");
        exit(1);
    }

    allocationCount++;
    return pointer;
}

/* Tracked allocation for one inventory node. */
Node* MALLOC3(size_t size){
    Node* pointer = malloc(size);

    if(pointer == NULL){
        printf("Memory allocation failed\n");
        exit(1);
    }

    allocationCount++;
    return pointer;
}
/* Tracked release of one map row. */
void FREE1(char* pointer){

    if(pointer == NULL){
        printf("Attemp to free the memory failed\n");
        exit(1);
    }

    free(pointer);

    freeCount++;

}
/* Tracked release of the array of row pointers. */
void FREE2(char** pointer){

    if(pointer == NULL){
        printf("Attemp to free the memory failed\n");
        exit(1);
    }

    free(pointer);

    freeCount++;

}
/* Tracked release of one inventory node. */
void FREE3(Node* pointer){

    if(pointer == NULL){
        printf("Attemp to free the memory failed\n");
        exit(1);
    }

    free(pointer);

    freeCount++;

}
/* Prints both counters; equal numbers mean no leaks. */
void getMemoryCount(){

    printf("Allocation count: %d, Free count: %d\n", allocationCount, freeCount);

}

/* Allocates a rows x cols map grid. */
void MALLOC(int rows, int cols){

    grid = MALLOC2(rows * sizeof(char *)); /* Allocates memory for rows */

    if(grid == NULL){ /* Checks for memory allocation */
        printf("Cannot allocate memory!\n");
        exit(1);
    }

    for(i = 0; i < rows; i++){ /* Allocate memory for each row*/
        grid[i] = MALLOC1(cols * sizeof(char));
        if(grid[i] == NULL){
            printf("Cannot allocate map columns!\n");
            exit(1);
        }
    }

}

/* Frees every map row, then the row pointer array. */
void FREE(int rows){

    for (i = 0; i < rows; i++) {
        FREE1(grid[i]); /* char*  */ 
    }
    FREE2(grid); /* char**  */

}
