#include <stdio.h>
#include <stdlib.h>
#include "memory_tracker.h"

static int allocationCount = 0;
static int freeCount = 0;

void *trackedMalloc(size_t size, const char *file, int line)
{
    void *pointer;

    pointer = malloc(size);

    if (pointer == NULL) {
        fprintf(stderr, "Memory allocation failed at %s:%d\n", file, line);
        return NULL;
    }

    allocationCount++;
    return pointer;
}

void trackedFree(void *pointer, const char *file, int line)
{
    if (pointer == NULL) {
        return;
    }

    free(pointer);
    freeCount++;

    (void)file;
    (void)line;
}

int getAllocationCount(void)
{
    return allocationCount;
}

int getFreeCount(void)
{
    return freeCount;
}

void showMemoryReport(void)
{
    printf("\n--- Memory Report ---\n");
    printf("Allocations: %d\n", allocationCount);
    printf("Frees: %d\n", freeCount);

    if (allocationCount == freeCount) {
        printf("Memory check passed.\n");
    } else {
        printf("Warning: possible memory leak.\n");
    }
}
