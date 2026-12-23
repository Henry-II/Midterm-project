#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>       /* COMBAT INTEGRATION: Seed enemy generation once per game. */

#include "engine.h"
#include "map.h"
#include "memory_tracker.h"
#include "inventory.h"
#include "combat.h"    /* COMBAT INTEGRATION: Exposes Player, Enemy, and combat APIs. */

/* COMBAT INTEGRATION: Compile every module used by the integrated project. */
/* gcc -ansi -pedantic -Wall main.c map.c engine.c memory_tracker.c inventory.c combat.c -o game */
/* To run C files with strict C89 compliance. */

/* COMBAT INTEGRATION: The guide's UI example shows 100 maximum HP and 20 ATK.
   The Overheal Toxicity example uses a potion healing value of 20. These are
   the initial balancing values for this integrated build and can be adjusted
   by the team without changing combat.c. */
#define PLAYER_STARTING_HP 100
#define PLAYER_MAX_HP 100
#define PLAYER_STARTING_ATK 20
#define HEALTH_POTION_HEAL_AMOUNT 20

/* This function clears the terminal. */
static void clearScreen(void){
    printf("\033[H\033[J");
    fflush(stdout);
}

/* Prints the whole map on the screen. The hero is not stored in grid, so the
   hero's current coordinates are printed as P. */
static void print_map(int herox, int heroy){
    int row;
    int col;

    for (row = 0; row < max_rows; row++){
        for (col = 0; col < max_cols; col++){
            if (row == heroy && col == herox){
                putchar('P');
            }
            else{
                putchar(grid[row][col]);
            }
        }
        putchar('\n');
    }
}

/* COMBAT INTEGRATION: Print the live Player structure after movement, item
   usage, or combat so the HUD always reflects combat.c's latest state. */
static void print_player_status(const Player *player){
    printf("[STATUS] HP: %d/%d | ATK: %d | DEF: %d/%d\n",
           player->hp, player->max_hp, player->atk,
           player->def, player->max_def);
}

/* COMBAT INTEGRATION: The PDF's [I] Use Item control is connected to the
   health-potion function here. M is the map/inventory symbol for a magic
   potion. The potion is removed only after the combat function accepts it. */
static void use_inventory_item(Player *player){
    char selected_item;
    CombatResult result;

    printf("Use which item? Enter M for Health Potion: ");
    if(scanf(" %c", &selected_item) != 1){
        printf("Could not read an item selection.\n");
        return;
    }

    selected_item = (char)toupper((unsigned char)selected_item);

    if(selected_item != 'M'){
        printf("That item's effect has not been implemented yet.\n");
        return;
    }

    if(!inventory_has_item(head, 'M')){
        printf("You do not have a Health Potion.\n");
        return;
    }

    result = use_health_potion(player, HEALTH_POTION_HEAL_AMOUNT);

    if(result == COMBAT_POTION_APPLIED ||
       result == COMBAT_TOXICITY_TRIGGERED){
        /* Remove M only after use_health_potion has successfully changed HP. */
        if(inventory_remove_item(head, 'M')){
            printf("Health Potion consumed.\n");
        }
    }
}

/* COMBAT INTEGRATION: Centralize the repeated screen rendering so the map,
   Player status, and inventory are refreshed together after every action. */
static void print_game_screen(int herox, int heroy, const Player *player){
    printf("=====================================================\n");
    printf("TERMINAL DUNGEON - LEVEL 1\n");
    printf("=====================================================\n");
    print_player_status(player);
    printf("-----------------------------------------------------\n");
    printf("[MAP]\n");
    print_map(herox, heroy);
    printf("-----------------------------------------------------\n");
    printInventory(head);
}

int main(void){
    int herox;                 /* Existing map coordinate: player's column. */
    int heroy;                 /* Existing map coordinate: player's row. */
    char direction;            /* Input command from the player. */
    char target_tile;          /* Tile read only after boundary validation. */
    int flag;                  /* Existing engine result: blocked/move/item. */
    int running;               /* Main loop state; set to 0 on quit or defeat. */
    int enemy_ready;           /* COMBAT INTEGRATION: 1 when enemy has stats. */
    int enemy_x;               /* COMBAT INTEGRATION: tracked enemy column. */
    int enemy_y;               /* COMBAT INTEGRATION: tracked enemy row. */
    int map_loaded;            /* Tracks whether map memory needs cleanup. */
    Player player;             /* COMBAT INTEGRATION: shared player attributes. */
    Enemy enemy;               /* COMBAT INTEGRATION: persistent enemy state. */
    CombatResult combat_result; /* COMBAT INTEGRATION: outcome of an encounter. */

    /* COMBAT INTEGRATION: Start the RNG once. initialize_enemy() uses rand()
       for enemy HP and damage, so it must not reseed on every encounter. */
    srand((unsigned int)time(NULL));

    /* COMBAT INTEGRATION: Initialize the shared Player state before creating
       an Enemy, because enemy balancing depends on Player ATK and max HP. */
    if(!initialize_player(&player, PLAYER_STARTING_HP, PLAYER_MAX_HP,
                          PLAYER_STARTING_ATK, PLAYER_STARTING_DEF)){
        printf("Could not initialize player statistics.\n");
        return 1;
    }

    /* COMBAT INTEGRATION: Start with an explicitly inactive Enemy. A valid
       Enemy is assigned below only if the loaded map contains an E marker. */
    enemy.hp = 0;
    enemy.max_hp = 0;
    enemy.damage = 0;
    enemy.active = 0;
    enemy_ready = 0;
    enemy_x = -1;
    enemy_y = -1;

    /* Preserve the group's existing map and linked-list initialization flow. */
    herox = 0;
    heroy = 0;
    running = 1;
    get_rows_cols();
    createHead();
    defaultInventory(head);
    malloc_dynamic_2d_array(max_rows, max_cols);
    create_dynamic_2d_array(max_rows, max_cols);
    map_loaded = 1;

    if(!map_find_player(grid, max_rows, max_cols, &herox, &heroy)){
        printf("Player not found!\n");
        /* BUG FIX: Also free the inventory sentinel/default nodes on startup
           failure; previously this path released the map but leaked the list. */
        freeHead();
        free_dynamic_2d_array(max_rows);
        getMemoryCount();
        return 1;
    }

    /* COMBAT INTEGRATION: Initialize the first pre-placed E exactly once after
       the map grid and player coordinates are ready. Keep this same Enemy
       object after failed encounters so its reduced HP is not regenerated. */
    if(initialize_enemy_from_map(&enemy, &player, grid, max_rows, max_cols,
                                 &enemy_x, &enemy_y)){
        enemy_ready = 1;
        printf("Enemy initialized at map coordinate (%d, %d).\n",
               enemy_x, enemy_y);
    }
    else{
        printf("No pre-placed enemy found on this map.\n");
    }

    /* FUTURE SPAWN INTEGRATION HOOK:
       When another gameplay event decides that an enemy should appear, call
       spawn_enemy_at(...) for a fixed coordinate or spawn_enemy_on_map(...)
       for a random floor tile. On success, set enemy_ready = 1 and save the
       returned coordinates in enemy_x/enemy_y. No level switch is required:
       these combat functions operate on whichever map grid is currently loaded.
       This remains a comment until the team defines an actual spawn event. */

    /* COMBAT INTEGRATION: The shared screen now includes live HP/ATK/DEF. */
    print_game_screen(herox, heroy, &player);

    /* COMBAT INTEGRATION: Stop accepting actions immediately after defeat. */
    while(running && player_is_alive(&player)){
        printf("Enter command (W/A/S/D move, I use item, Q quit): ");

        if(scanf(" %c", &direction) != 1){
            printf("Error reading command!\n");
            break;
        }

        clearScreen();
        direction = (char)toupper((unsigned char)direction);

        if(direction == 'Q'){
            running = 0;
        }
        /* COMBAT INTEGRATION: I opens the item-use path, allowing an M item
           to invoke use_health_potion() and then be removed from the list. */
        else if(direction == 'I'){
            use_inventory_item(&player);
        }
        else if(direction == 'W' || direction == 'A' ||
                direction == 'S' || direction == 'D'){

            /* Existing engine code calculates the projected destination. */
            projectedCoord(herox, heroy, direction);

            /* BUG FIX: Validate projected coordinates before reading grid.
               The previous main.c read grid[projected_y][projected_x] for
               item checks before checking boundaries, risking out-of-bounds
               memory access when the player moved toward an outer edge. */
            if(boundary_check(projected_x, projected_y,
                              max_cols, max_rows) != 0){
                flag = 0;
                printf("Path blocked: map boundary.\n");
            }
            else{
                /* It is now safe to read the projected map tile. */
                target_tile = grid[projected_y][projected_x];

                /* COMBAT INTEGRATION: E must be handled before the ordinary
                   movement checker, because that checker treats unknown
                   non-wall/non-potion cells as a normal walkable move. */
                if(target_tile == 'E'){
                    if(enemy_ready && enemy.active == 1 &&
                       projected_x == enemy_x && projected_y == enemy_y){
                        /* Call combat before changing herox/heroy. combat.c
                           needs the previous walkable coordinates for retreat. */
                        combat_result = start_enemy_combat(
                            &player, &enemy, grid, max_rows, max_cols,
                            &herox, &heroy, projected_x, projected_y);

                        if(combat_result == COMBAT_ENEMY_DEFEATED){
                            /* Victory moves the player onto the cleared tile.
                               It is a successful movement, so recharge one DEF. */
                            enemy_ready = 0;
                            enemy_x = -1;
                            enemy_y = -1;
                            recharge_player_defense(&player);
                        }
                        else if(combat_result == COMBAT_PLAYER_DEFEATED){
                            /* COMBAT INTEGRATION: End the game after lethal
                               retaliation; cleanup still runs after the loop. */
                            running = 0;
                        }
                        else if(combat_result == COMBAT_ENCOUNTER_REPELLED){
                            /* A surviving enemy keeps its reduced HP. The
                               player remains on the original walkable tile. */
                            printf("Enemy remains at (%d, %d). Try again later.\n",
                                   enemy_x, enemy_y);
                        }
                        else{
                            printf("Combat could not be completed.\n");
                        }
                    }
                    else{
                        /* The current Enemy model supports one E marker at a
                           time. This prevents a second untracked E from sharing
                           the first enemy's HP/damage by mistake. */
                        printf("This E marker has no initialized Enemy record.\n");
                    }
                }
                else{
                    /* Preserve the existing engine's wall/item/path checks,
                       now only after safe coordinate validation. */
                    flag = check_projected_coords(projected_x, projected_y,
                                                  max_cols, max_rows, target_tile);

                    if(flag == 1 || flag == 2){
                        /* Existing item pickup remains owned by inventory.c.
                           The tile is cleared unless map-squeezing dropped an
                           older item onto the same coordinate (BOOL == 1). */
                        if(target_tile == 'M' || target_tile == 'S' ||
                           target_tile == 'K' || target_tile == 'A'){
                            if(target_tile == 'M'){
                                printf("You found a magic potion!\n");
                            }
                            else if(target_tile == 'S'){
                                printf("You found a sword!\n");
                            }
                            else if(target_tile == 'K'){
                                printf("You found a key!\n");
                            } else if(target_tile == 'A'){
                                printf("You found an armor!\n");
                            }

                            pickupItem(head, target_tile);
                            if(BOOL != 1){
                                grid[projected_y][projected_x] = '.';
                            }
                        }

                        /* COMBAT INTEGRATION: Update location only after the
                           engine accepts movement. Failed/wall movement does
                           not recharge DEF. */
                        herox = projected_x;
                        heroy = projected_y;
                        recharge_player_defense(&player);
                    }
                    else{
                        printf("Path blocked!\n");
                    }
                }
            }
        }
        else{
            printf("Invalid command! Please enter W, A, S, D, I or Q.\n");
        }

        /* COMBAT INTEGRATION: Refresh the player HUD after every action so
           combat damage, defense recharge, and potion healing are visible. */
        print_game_screen(herox, heroy, &player);

        if(!player_is_alive(&player)){
            running = 0;
        }
    }

    if(!player_is_alive(&player)){
        printf("GAME OVER: Your character has been defeated.\n");
    }

    /* Preserve the existing cleanup sequence. The inventory helpers added for
       potion use remove consumed nodes with FREE3, so the tracker remains aware. */
    freeHead();
    if(map_loaded){
        free_dynamic_2d_array(max_rows);
    }
    getMemoryCount();
    return 0;
}
