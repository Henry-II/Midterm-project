#include <stddef.h>
#ifndef MEMORY_TRACKER
#define MEMORY_TRACKER

extern int allocationCount;
extern int freeCount;

void MALLOC(int rows, int cols);
void FREE(int rows);
char* MALLOC1(size_t size); /*  char* */
char** MALLOC2(size_t size); /* char**  */
void FREE1(char* pointer);
void FREE2(char** pointer);
void getMemoryCount();

#endif