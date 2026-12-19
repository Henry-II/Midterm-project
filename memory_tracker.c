#include <stdio.h>
#include <stdlib.h>

#include "map.h"
#include "memory_tracker.h"
#include "inventory.h"

/* BUG FIX: Match the allocationCount symbol declared in memory_tracker.h. */
int allocationCount = 0;
int freeCount = 0;
static int i = 0; /* Static hides the variables from other files to avoid conflict */

char* MALLOC1(size_t size){

    char* pointer = malloc(size);

    if(pointer == NULL){
        printf("Memory allocation failed\n");
        exit(1);
    }

    allocationCount++;
    return pointer;

}
char** MALLOC2(size_t size){
    char** pointer = malloc(size);

    if(pointer == NULL){
        printf("Memory allocation failed\n");
        exit(1);
    }

    allocationCount++;
    return pointer;
}

Node* MALLOC3(size_t size){
    Node* pointer = malloc(size);

    if(pointer == NULL){
        printf("Memory allocation failed\n");
        exit(1);
    }

    allocationCount++;
    return pointer;
}
void FREE1(char* pointer){

    if(pointer == NULL){
        printf("Attemp to free the memory failed\n");
        exit(1);
    }

    free(pointer);

    freeCount++;

}
void FREE2(char** pointer){

    if(pointer == NULL){
        printf("Attemp to free the memory failed\n");
        exit(1);
    }

    free(pointer);

    freeCount++;

}
void FREE3(Node* pointer){

    if(pointer == NULL){
        printf("Attemp to free the memory failed\n");
        exit(1);
    }

    free(pointer);

    freeCount++;

}
void getMemoryCount(){

    printf("Allocation count: %d, Free count: %d\n", allocationCount, freeCount);

}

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

void FREE(int rows){

    /* BUG FIX: Respect the rows argument instead of silently using max_rows.
       The caller supplies the number of allocated row pointers, and this keeps
       allocation and release counts aligned if a future map has a new size. */
    for (i = 0; i < rows; i++) {
        FREE1(grid[i]); /* char* */
    }
    FREE2(grid); /* char** */
    grid = NULL;

}
