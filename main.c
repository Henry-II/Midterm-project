#include <stdio.h>
#include "map.h"
#include "memory_tracker.h"

#define MAP_ROWS 10
#define MAP_COLS 20

int main(void)
{
    Map gameMap;

    srand((unsigned int)time(NULL));

    if (!generateMap(&gameMap, 15, 25)) {
        printf("Failed to generate map.\n");
        return 1;
    }

    printf("===== DUNGEON MAP =====\n");
    displayMap(&gameMap);

    freeMap(&gameMap);

    return 0;
}
