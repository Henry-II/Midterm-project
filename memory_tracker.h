#ifndef MEMORY_TRACKER_H
#define MEMORY_TRACKER_H

#include <stddef.h>

void *trackedMalloc(size_t size, const char *file, int line);
void trackedFree(void *pointer, const char *file, int line);
void showMemoryReport(void);
int getAllocationCount(void);
int getFreeCount(void);

#define MALLOC(size) trackedMalloc((size), __FILE__, __LINE__)
#define FREE(pointer) trackedFree((pointer), __FILE__, __LINE__)

#endif
