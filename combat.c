/*
 * combat.c
 * Module 3: player state, statistics, defense, enemy spawning, encounters,
 * and healing.
 *
 * This module does not load maps or control the main game loop. It operates on
 * the Player, Enemy, and map grid objects passed to its public functions.
 *
 * C89 requirements:
 *   - Local variables are declared at the beginning of each block.
 *   - Traditional C comments are used.
 *   - No direct malloc() or free() calls are needed in this module.
 */

#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "combat.h"
#include "memory_tracker.h"

/*
 * FUNCTION: initialize_player
 * PURPOSE:
 *   Establish the initial state of the player. The agreed starting defense is
 *   5, so main.c should pass PLAYER_STARTING_DEF for starting_def.
 *
 * NOTE:
 *   The assignment does not specify starting HP, maximum HP, or ATK values.
 *   Those values are supplied by main.c/the team's balancing decision.
 */
int initialize_player(Player *p, int starting_hp, int max_hp,
                      int atk, int starting_def)
{
    if (p == NULL)
    {
        return 0;
    }

    if (max_hp <= 0 || starting_hp < 0 || starting_hp > max_hp)
    {
        return 0;
    }

    if (atk <= 0 || starting_def < 0)
    {
        return 0;
    }

    p->hp = starting_hp;
    p->max_hp = max_hp;
    p->atk = atk;
    p->def = starting_def;
    p->max_def = starting_def;

    return 1;
}

/*
 * FUNCTION: player_stats_are_valid
 * PURPOSE:
 *   Protect combat operations from invalid player state.
 *
 * IMPORTANT:
 *   hp is not required to be <= max_hp here. The assignment's Overheal
 *   Toxicity formula halves the combined HP and does not instruct the code
 *   to cap the result afterward. For very large healing values, the formula
 *   can therefore still produce a value above max_hp.
 */
int player_stats_are_valid(const Player *p)
{
    if (p == NULL)
    {
        return 0;
    }

    if (p->max_hp <= 0 || p->hp < 0 || p->atk <= 0)
    {
        return 0;
    }

    if (p->max_def < 0 || p->def < 0 || p->def > p->max_def)
    {
        return 0;
    }

    return 1;
}

/* Return 1 for a living player and 0 for invalid/depleted player state. */
int player_is_alive(const Player *p)
{
    if (!player_stats_are_valid(p))
    {
        return 0;
    }

    return (p->hp > 0);
}

/*
 * FUNCTION: recharge_player_defense
 * PURPOSE:
 *   Restore one shield point. The caller must invoke this once at the agreed
 *   point in the movement loop. The shield can never exceed max_def.
 */
int recharge_player_defense(Player *p)
{
    if (!player_stats_are_valid(p))
    {
        return 0;
    }

    if (p->def < p->max_def)
    {
        p->def = p->def + 1;
    }

    return 1;
}

/*
 * FUNCTION: player_take_damage
 * PURPOSE:
 *   Apply raw enemy damage. DEF is a rechargeable shield that absorbs damage
 *   before HP is reduced.
 *
 * EXAMPLE:
 *   Incoming damage = 15; current DEF = 5; HP loses 10; DEF becomes 0.
 */
CombatResult player_take_damage(Player *p, int incoming_damage)
{
    int absorbed_damage;
    int hp_damage;

    if (!player_stats_are_valid(p) || incoming_damage < 0)
    {
        return COMBAT_ERROR;
    }

    if (p->hp <= 0)
    {
        return COMBAT_PLAYER_DEFEATED;
    }

    if (incoming_damage < p->def)
    {
        absorbed_damage = incoming_damage;
    }
    else
    {
        absorbed_damage = p->def;
    }

    p->def = p->def - absorbed_damage;
    hp_damage = incoming_damage - absorbed_damage;

    if (hp_damage == 0)
    {
        printf("Defense absorbed %d damage. HP: %d/%d; DEF: %d/%d.\n",
               absorbed_damage, p->hp, p->max_hp, p->def, p->max_def);
        return COMBAT_DAMAGE_ABSORBED;
    }

    if (hp_damage >= p->hp)
    {
        printf("Defense absorbed %d damage; the remaining %d damage is lethal.\n",
               absorbed_damage, hp_damage);
        p->hp = 0;
        printf("The player has been defeated.\n");
        return COMBAT_PLAYER_DEFEATED;
    }

    p->hp = p->hp - hp_damage;

    printf("Defense absorbed %d damage. Player lost %d HP. HP: %d/%d; DEF: %d/%d.\n",
           absorbed_damage, hp_damage, p->hp, p->max_hp,
           p->def, p->max_def);

    return COMBAT_DAMAGE_APPLIED;
}

/*
 * FUNCTION: use_health_potion
 * PURPOSE:
 *   Follow the assignment's Overheal Toxicity rule exactly:
 *   if (current HP + healing) > max HP, new HP = (current HP + healing) / 2.
 *   The comparison is strictly greater-than, not greater-than-or-equal.
 */
CombatResult use_health_potion(Player *p, int heal_amount)
{
    int projected_hp;

    if (!player_stats_are_valid(p) || heal_amount <= 0)
    {
        printf("Cannot use potion: invalid player data or healing value.\n");
        return COMBAT_ERROR;
    }

    if (p->hp <= 0)
    {
        return COMBAT_PLAYER_DEFEATED;
    }

    /* Prevent signed integer overflow before adding current HP and healing. */
    if (heal_amount > INT_MAX - p->hp)
    {
        printf("Cannot use potion: healing value is too large.\n");
        return COMBAT_ERROR;
    }

    projected_hp = p->hp + heal_amount;

    if (projected_hp > p->max_hp)
    {
        p->hp = projected_hp / 2;
        printf("OVERHEAL TOXICITY! The potion backfires. HP is now %d.\n",
               p->hp);
        return COMBAT_TOXICITY_TRIGGERED;
    }

    p->hp = projected_hp;
    printf("Potion used successfully. HP: %d/%d.\n", p->hp, p->max_hp);
    return COMBAT_POTION_APPLIED;
}

/*
 * FUNCTION: initialize_enemy
 * PURPOSE:
 *   Generate one enemy's statistics. Call once when that enemy is placed on a
 *   map or when a spawn event creates it. Do not call again on every encounter
 *   attempt, because doing so would restore the enemy's HP.
 *
 * PROPOSED BALANCE:
 *   - Enemy HP: Player ATK through 2 * Player ATK.
 *   - Enemy raw damage: 1 through 20% of Player max HP.
 *   - Minimum raw damage is 1 when integer 20% would otherwise be zero.
 *
 * RANDOMNESS:
 *   main.c should call srand() once when the program starts. Tests can use a
 *   fixed seed for repeatable results.
 */
int initialize_enemy(Enemy *enemy, const Player *p)
{
    int max_enemy_damage;
    int hp_range;

    if (enemy == NULL || !player_stats_are_valid(p))
    {
        return 0;
    }

    if (p->atk > INT_MAX / 2)
    {
        return 0;
    }

    enemy->max_hp = p->atk * 2;
    hp_range = enemy->max_hp - p->atk + 1;
    enemy->hp = p->atk + (rand() % hp_range);

    /* Calculate floor(max_hp * 20 / 100) without overflowing the product. */
    max_enemy_damage = (p->max_hp / 100) * ENEMY_MAX_DAMAGE_PERCENT;
    max_enemy_damage = max_enemy_damage +
        ((p->max_hp % 100) * ENEMY_MAX_DAMAGE_PERCENT) / 100;

    if (max_enemy_damage < 1)
    {
        max_enemy_damage = 1;
    }

    enemy->damage = 20 + (rand() % max_enemy_damage);
    enemy->active = 1;

    return 1;
}

/* Validate enemy HP, damage, and active/defeated state. */
int enemy_stats_are_valid(const Enemy *enemy)
{
    if (enemy == NULL)
    {
        return 0;
    }

    if (enemy->max_hp <= 0 || enemy->hp < 0 || enemy->hp > enemy->max_hp)
    {
        return 0;
    }

    if (enemy->damage < 1 || (enemy->active != 0 && enemy->active != 1))
    {
        return 0;
    }

    if ((enemy->active == 1 && enemy->hp == 0) ||
        (enemy->active == 0 && enemy->hp != 0))
    {
        return 0;
    }

    return 1;
}

/*
 * FUNCTION: initialize_enemy_from_map
 * PURPOSE:
 *   Find the first pre-placed E marker in a freshly loaded map and assign its
 *   enemy statistics. This matches the current map, which contains one E.
 *
 * FUTURE MULTIPLE-ENEMY SUPPORT:
 *   For several E markers, main.c must keep one Enemy structure per marker and
 *   associate each structure with its own coordinates. This helper handles
 *   only the first marker so it cannot accidentally give several enemies one
 *   shared HP value.
 */
int initialize_enemy_from_map(Enemy *enemy, const Player *p,
                              char **map_grid, int total_rows, int total_cols,
                              int *enemy_x, int *enemy_y)
{
    int x;
    int y;

    if (enemy == NULL || !player_stats_are_valid(p) || map_grid == NULL ||
        enemy_x == NULL || enemy_y == NULL || total_rows <= 0 || total_cols <= 0)
    {
        return 0;
    }

    for (y = 0; y < total_rows; y++)
    {
        for (x = 0; x < total_cols; x++)
        {
            if (map_grid[y][x] == 'E')
            {
                if (!initialize_enemy(enemy, p))
                {
                    return 0;
                }

                *enemy_x = x;
                *enemy_y = y;
                return 1;
            }
        }
    }

    return 0;
}

/*
 * FUNCTION: is_walkable_tile
 * PURPOSE:
 *   Determine whether the player's previous tile is a legal retreat location.
 *
 * The supplied level includes '.', 'M', 'S', and 'K'. These are traversable
 * floor/item tiles. Walls, enemy markers, and parser padding are not walkable.
 */
static int is_walkable_tile(char cell)
{
    if (cell == '.' || cell == 'M' || cell == 'S' || cell == 'K' ||
        cell == 'A' || cell == 'P')
    {
        return 1;
    }

    return 0;
}

/*
 * FUNCTION: spawn_enemy_at
 * PURPOSE:
 *   Place a newly initialized enemy at a specific, currently empty floor tile.
 *   This is suitable for scripted spawn events or fixed spawn coordinates.
 *
 * The caller supplies the player's current coordinates so the enemy cannot be
 * placed on top of the player (the player's own tile is represented as '.' in
 * the grid because main.c prints P separately).
 */
int spawn_enemy_at(Enemy *enemy, const Player *p,
                   char **map_grid, int total_rows, int total_cols,
                   int spawn_x, int spawn_y,
                   int player_x, int player_y)
{
    if (enemy == NULL || !player_stats_are_valid(p) || map_grid == NULL ||
        total_rows <= 0 || total_cols <= 0)
    {
        return 0;
    }

    if (spawn_x < 0 || spawn_x >= total_cols ||
        spawn_y < 0 || spawn_y >= total_rows)
    {
        return 0;
    }

    if (player_x < 0 || player_x >= total_cols ||
        player_y < 0 || player_y >= total_rows)
    {
        return 0;
    }

    if (spawn_x == player_x && spawn_y == player_y)
    {
        return 0;
    }

    if (map_grid[spawn_y][spawn_x] != '.')
    {
        return 0;
    }

    if (!initialize_enemy(enemy, p))
    {
        return 0;
    }

    map_grid[spawn_y][spawn_x] = 'E';
    return 1;
}

/*
 * FUNCTION: spawn_enemy_on_map
 * PURPOSE:
 *   Support a future random spawn event. It selects one '.' tile, excluding
 *   the player's current coordinate, creates the Enemy data, and writes E.
 *
 * This function does not switch levels or load map files. It can be called on
 * any already-loaded map, including a future level if the team later adds
 * level transitions in main.c/map.c.
 */
int spawn_enemy_on_map(Enemy *enemy, const Player *p,
                       char **map_grid, int total_rows, int total_cols,
                       int player_x, int player_y,
                       int *spawn_x, int *spawn_y)
{
    int x;
    int y;
    int available_tiles;
    int selected_tile;

    if (enemy == NULL || !player_stats_are_valid(p) || map_grid == NULL ||
        spawn_x == NULL || spawn_y == NULL || total_rows <= 0 || total_cols <= 0)
    {
        return 0;
    }

    if (player_x < 0 || player_x >= total_cols ||
        player_y < 0 || player_y >= total_rows)
    {
        return 0;
    }

    available_tiles = 0;

    /* First pass: count eligible floor tiles without allocating memory. */
    for (y = 0; y < total_rows; y++)
    {
        for (x = 0; x < total_cols; x++)
        {
            if (map_grid[y][x] == '.' && !(x == player_x && y == player_y))
            {
                if (available_tiles == INT_MAX)
                {
                    return 0;
                }
                available_tiles++;
            }
        }
    }

    if (available_tiles == 0)
    {
        return 0;
    }

    selected_tile = rand() % available_tiles;

    /* Second pass: locate the selected eligible tile. */
    for (y = 0; y < total_rows; y++)
    {
        for (x = 0; x < total_cols; x++)
        {
            if (map_grid[y][x] == '.' && !(x == player_x && y == player_y))
            {
                if (selected_tile == 0)
                {
                    if (spawn_enemy_at(enemy, p, map_grid, total_rows, total_cols,
                                       x, y, player_x, player_y))
                    {
                        *spawn_x = x;
                        *spawn_y = y;
                        return 1;
                    }
                    return 0;
                }
                selected_tile--;
            }
        }
    }

    return 0;
}

/*
 * FUNCTION: start_enemy_combat
 * PURPOSE:
 *   Resolve one attempted move from the player's current safe tile onto E.
 *
 * ORDER:
 *   1. Validate player, enemy, map coordinates, and adjacent E marker.
 *   2. Player attacks first for exactly Player.atk damage.
 *   3. If enemy HP reaches zero, E becomes '.' and the player enters that tile.
 *   4. Otherwise the enemy retaliates for its stored raw damage value.
 *   5. DEF absorbs damage before HP is reduced.
 *   6. If the enemy survives, the player remains at the previous walkable tile.
 *
 * The caller must retain the Enemy object after COMBAT_ENCOUNTER_REPELLED so
 * the next attempt continues with reduced enemy HP.
 */
CombatResult start_enemy_combat(Player *p, Enemy *enemy,
                                char **map_grid, int total_rows, int total_cols,
                                int *player_x, int *player_y,
                                int target_x, int target_y)
{
    int previous_x;
    int previous_y;
    int horizontal_distance;
    int vertical_distance;
    CombatResult damage_result;

    if (!player_stats_are_valid(p) || !enemy_stats_are_valid(enemy))
    {
        return COMBAT_ERROR;
    }

    if (!player_is_alive(p))
    {
        return COMBAT_PLAYER_DEFEATED;
    }

    if (enemy->active == 0 || map_grid == NULL ||
        player_x == NULL || player_y == NULL)
    {
        return COMBAT_ERROR;
    }

    if (total_rows <= 0 || total_cols <= 0)
    {
        return COMBAT_ERROR;
    }

    previous_x = *player_x;
    previous_y = *player_y;

    if (previous_x < 0 || previous_x >= total_cols ||
        previous_y < 0 || previous_y >= total_rows)
    {
        return COMBAT_ERROR;
    }

    if (target_x < 0 || target_x >= total_cols ||
        target_y < 0 || target_y >= total_rows)
    {
        return COMBAT_ERROR;
    }

    if (!is_walkable_tile(map_grid[previous_y][previous_x]))
    {
        printf("Combat cancelled: the player's previous tile is not walkable.\n");
        return COMBAT_ERROR;
    }

    if (map_grid[target_y][target_x] != 'E')
    {
        printf("Combat cancelled: the target tile does not contain an enemy.\n");
        return COMBAT_ERROR;
    }

    horizontal_distance = target_x - previous_x;
    vertical_distance = target_y - previous_y;

    if (!((horizontal_distance == 0 &&
           (vertical_distance == 1 || vertical_distance == -1)) ||
          (vertical_distance == 0 &&
           (horizontal_distance == 1 || horizontal_distance == -1))))
    {
        printf("Combat cancelled: enemy tile is not adjacent.\n");
        return COMBAT_ERROR;
    }

    printf("You strike the enemy for %d damage.\n", p->atk);

    if (p->atk >= enemy->hp)
    {
        enemy->hp = 0;
        enemy->active = 0;
        map_grid[target_y][target_x] = '.';
        *player_x = target_x;
        *player_y = target_y;

        printf("Enemy defeated! The E tile is now a walkable path.\n");
        return COMBAT_ENEMY_DEFEATED;
    }

    enemy->hp = enemy->hp - p->atk;
    printf("Enemy survives with %d/%d HP.\n", enemy->hp, enemy->max_hp);

    printf("The enemy retaliates for %d raw damage.\n", enemy->damage);
    damage_result = player_take_damage(p, enemy->damage);

    /* Coordinates were not advanced, so the player stays on the safe tile. */
    *player_x = previous_x;
    *player_y = previous_y;

    if (damage_result == COMBAT_ERROR)
    {
        return COMBAT_ERROR;
    }

    if (damage_result == COMBAT_PLAYER_DEFEATED)
    {
        return COMBAT_PLAYER_DEFEATED;
    }

    printf("You are pushed back to the previous walkable tile (%d, %d).\n",
           *player_x, *player_y);
    return COMBAT_ENCOUNTER_REPELLED;
}

/*
 * INTEGRATION NOTES FOR THE TEAM
 *
 * 1. main.c should include combat.h and own a Player variable. Initialize it
 *    once with the team's agreed HP, max HP, and ATK values, passing
 *    PLAYER_STARTING_DEF (5) for starting_def.
 *
 * 2. Call srand() once in main.c if randomized enemy statistics are desired.
 *    Do not call srand() inside initialize_enemy(), because rapid repeated
 *    seeding can generate repeated values.
 *
 * 3. For an E marker already written in a map file, call
 *    initialize_enemy_from_map() once after the grid is loaded. Keep its Enemy
 *    object and do not initialize it again after each failed attack.
 *
 * 4. For a later scripted/random spawn, call spawn_enemy_at() or
 *    spawn_enemy_on_map(). These functions work on the currently loaded grid;
 *    level loading/switching remains the responsibility of main.c/map.c.
 *
 * 5. The current map contains one E marker, so one Enemy object is sufficient.
 *    If multiple enemies are added later, main.c must store a separate Enemy
 *    structure for each E marker and pass the matching structure to combat.
 *
 * 6. main.c/engine.c must detect E before ordinary movement is processed and
 *    call start_enemy_combat() before updating the player's coordinates. On
 *    COMBAT_ENEMY_DEFEATED, combat.c updates the coordinates and clears E. On
 *    COMBAT_ENCOUNTER_REPELLED, coordinates remain on the previous walkable
 *    tile and the enemy retains its reduced HP.
 *
 * 7. Call recharge_player_defense() once at the agreed point for each movement
 *    action. The team must decide whether blocked moves count. A natural rule
 *    is to recharge after successful movement, including entering a defeated
 *    enemy's former tile, but not after a blocked move or failed encounter.
 *
 * 8. inventory.c remains responsible for linked-list selection and removal.
 *    When a health potion is consumed, it should call
 *    use_health_potion(&player, healing_value). The healing value for M still
 *    needs to be agreed and implemented in inventory.c.
 *
 * 9. This module does not allocate memory. It includes memory_tracker.h to
 *    follow the project requirement but needs no MALLOC/FREE calls itself.
 *
 * 10. Optional future level changes do not require rewriting combat.c. After
 *     main.c/map.c loads a new map, initialize its pre-placed E marker with
 *     initialize_enemy_from_map(), or create a runtime spawn with one of the
 *     spawn functions. The new Enemy object must belong to that new spawn.
 */
