#ifndef COMBAT_H
#define COMBAT_H

/*
 * combat.h
 * Shared declarations for the combat module.
 *
 * This header is a proposed interface for the current team design.  Other
 * team files are not modified by this draft.  Before integration, the team
 * should agree that this is the single shared definition of Player.
 */

#define PLAYER_STARTING_DEF 5
#define ENEMY_MAX_DAMAGE_PERCENT 20

typedef struct Player
{
    int hp;       /* Current player health. */
    int max_hp;   /* Maximum player health. */
    int atk;      /* Damage dealt by one player attack. */
    int def;      /* Current rechargeable defense shield. */
    int max_def;  /* Maximum defense shield, normally 5. */
} Player;

typedef struct Enemy
{
    int hp;       /* Current enemy health; persists between encounters. */
    int max_hp;   /* Enemy's starting health. */
    int damage;   /* Raw damage dealt whenever the enemy retaliates. */
    int active;   /* 1 while the enemy exists; 0 after defeat. */
} Enemy;

typedef enum CombatResult
{
    COMBAT_ERROR = -1,
    COMBAT_NOT_IMPLEMENTED = 0, /* Retained for compatibility with the first draft. */
    COMBAT_POTION_APPLIED = 1,
    COMBAT_TOXICITY_TRIGGERED = 2,
    COMBAT_DAMAGE_APPLIED = 3,
    COMBAT_PLAYER_DEFEATED = 4,
    COMBAT_ENCOUNTER_REPELLED = 5,
    COMBAT_ENEMY_DEFEATED = 6,
    COMBAT_DAMAGE_ABSORBED = 7
} CombatResult;

/* Initialize player attributes.  The supplied DEF becomes current and max DEF. */
int initialize_player(Player *p, int starting_hp, int max_hp,
                      int atk, int starting_def);

/* Validate the shared player data before a combat operation. */
int player_stats_are_valid(const Player *p);

/* Return 1 if the player has positive HP; otherwise return 0. */
int player_is_alive(const Player *p);

/* Restore one point of DEF, stopping at max_def.  Call once per movement action. */
int recharge_player_defense(Player *p);

/*
 * Apply RAW incoming damage.  Current DEF absorbs damage first, then remaining
 * damage is subtracted from HP.  Returns an error, absorbed damage, damage
 * applied to HP, or player defeated.
 */
CombatResult player_take_damage(Player *p, int incoming_damage);

/* Apply potion healing and the assignment's Overheal Toxicity rule. */
CombatResult use_health_potion(Player *p, int heal_amount);

/*
 * Generate one enemy for the current map.  The proposed balance range is:
 *   enemy HP:     player ATK through 2 * player ATK
 *   enemy damage: 1 through 20% of player max HP (minimum 1 for tiny max HP)
 * Call once when a map starts, not on every encounter attempt.
 * The main program should seed rand() once with srand(), if randomized levels
 * are desired.
 */
int initialize_enemy(Enemy *enemy, const Player *p);

/* Validate enemy attributes. */
int enemy_stats_are_valid(const Enemy *enemy);

/*
 * Resolve an attempted move from the player's CURRENT safe tile onto target_x,
 * target_y, which must contain 'E'.  player_x/player_y point to the player's
 * position BEFORE the attempted move.  On victory, the enemy tile becomes '.'
 * and the player coordinates move onto it.  If the enemy survives, the player
 * stays on the previous walkable tile (the knockback/retreat result).
 *
 * map_grid is indexed as map_grid[y][x], matching map.c and engine.c.
 */
CombatResult start_enemy_combat(Player *p, Enemy *enemy,
                                char **map_grid, int total_rows, int total_cols,
                                int *player_x, int *player_y,
                                int target_x, int target_y);

#endif /* COMBAT_H */
