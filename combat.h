#ifndef COMBAT_H
#define COMBAT_H

/*
 * combat.h
 * Shared data structures and public function declarations for combat.c.
 * main.c should include this header when it owns Player and Enemy variables.
 */

#define PLAYER_STARTING_DEF 5
#define ENEMY_MAX_DAMAGE_PERCENT 20

typedef struct Player
{
    int hp;       /* Current player health. */
    int max_hp;   /* Maximum player health. */
    int atk;      /* Damage dealt by one player attack. */
    int def;      /* Current rechargeable defense shield. */
    int max_def;  /* Maximum defense shield; normally 5. */
} Player;

typedef struct Enemy
{
    int hp;       /* Current enemy health; persists between encounters. */
    int max_hp;   /* Enemy's original health. */
    int damage;   /* Fixed raw damage dealt on each retaliation. */
    int active;   /* 1 while the enemy exists; 0 after defeat. */
} Enemy;

typedef enum CombatResult
{
    COMBAT_ERROR = -1,
    COMBAT_NOT_IMPLEMENTED = 0, /* Kept for compatibility with earlier drafts. */
    COMBAT_POTION_APPLIED = 1,
    COMBAT_TOXICITY_TRIGGERED = 2,
    COMBAT_DAMAGE_APPLIED = 3,
    COMBAT_PLAYER_DEFEATED = 4,
    COMBAT_ENCOUNTER_REPELLED = 5,
    COMBAT_ENEMY_DEFEATED = 6,
    COMBAT_DAMAGE_ABSORBED = 7
} CombatResult;

/* Initialize player health, attack, and defense statistics. */
int initialize_player(Player *p, int starting_hp, int max_hp,
                      int atk, int starting_def);

/* Return 1 when the Player fields satisfy the module's rules. */
int player_stats_are_valid(const Player *p);

/* Return 1 when the player has positive HP. */
int player_is_alive(const Player *p);

/* Restore one DEF point, without exceeding max_def. */
int recharge_player_defense(Player *p);

/* Apply raw incoming damage: DEF absorbs first, then HP loses the remainder. */
CombatResult player_take_damage(Player *p, int incoming_damage);

/* Apply healing and the required Overheal Toxicity rule. */
CombatResult use_health_potion(Player *p, int heal_amount);

/* Generate one enemy's HP and damage values. Call once per enemy spawn. */
int initialize_enemy(Enemy *enemy, const Player *p);

/* Initialize the first E marker already present on a loaded map. */
int initialize_enemy_from_map(Enemy *enemy, const Player *p,
                              char **map_grid, int total_rows, int total_cols,
                              int *enemy_x, int *enemy_y);

/* Validate enemy attributes and active/defeated state. */
int enemy_stats_are_valid(const Enemy *enemy);

/*
 * Spawn an enemy on a specified '.' floor tile.
 * The player coordinates are supplied so an enemy cannot spawn underneath P.
 * Returns 1 on success and 0 if the requested tile is unavailable/invalid.
 */
int spawn_enemy_at(Enemy *enemy, const Player *p,
                   char **map_grid, int total_rows, int total_cols,
                   int spawn_x, int spawn_y,
                   int player_x, int player_y);

/*
 * Randomly select an available '.' floor tile (excluding the player's tile),
 * initialize an enemy there, and write 'E' into the grid.
 * spawn_x and spawn_y receive the selected coordinates.
 * This supports future spawn events and future maps; it does not switch maps.
 */
int spawn_enemy_on_map(Enemy *enemy, const Player *p,
                       char **map_grid, int total_rows, int total_cols,
                       int player_x, int player_y,
                       int *spawn_x, int *spawn_y);

/*
 * Resolve an attempted move from player_x/player_y onto an adjacent E tile.
 * If the enemy dies, E becomes '.' and the player enters that tile.
 * If the enemy survives, it retaliates and the player remains on the previous
 * walkable tile. The Enemy object must be retained between attempts.
 */
CombatResult start_enemy_combat(Player *p, Enemy *enemy,
                                char **map_grid, int total_rows, int total_cols,
                                int *player_x, int *player_y,
                                int target_x, int target_y);

#endif /* COMBAT_H */
