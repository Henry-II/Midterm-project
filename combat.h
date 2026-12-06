#ifndef COMBAT_H
#define COMBAT_H

/*
 * Shared player data contract for the Terminal Dungeon RPG Engine.
 *
 * The assignment guide shows HP, ATK, and DEF in the status bar and uses
 * hp/max_hp in the Overheal Toxicity example.  All modules should include
 * this header and use this one Player definition (or replace it with the
 * team's agreed shared definition).  Do not define Player again elsewhere.
 */
typedef struct Player
{
    int hp;       /* Player's current health. */
    int max_hp;   /* Player's maximum health. */
    int atk;      /* Player's attack statistic. */
    int def;      /* Player's defense statistic. */
} Player;

/*
 * Return values let the calling module react to an operation without
 * needing to interpret terminal messages.
 */
typedef enum CombatResult
{
    COMBAT_ERROR = -1,
    COMBAT_NOT_IMPLEMENTED = 0,
    COMBAT_POTION_APPLIED = 1,
    COMBAT_TOXICITY_TRIGGERED = 2,
    COMBAT_DAMAGE_APPLIED = 3,
    COMBAT_PLAYER_DEFEATED = 4
} CombatResult;

/* Set the initial player attributes.  Returns 1 on success and 0 on error. */
int initialize_player(Player *p, int starting_hp, int max_hp,
                      int atk, int def);

/* Check that the Player pointer and its basic statistics are usable. */
int player_stats_are_valid(const Player *p);

/* Return 1 while HP is positive; otherwise return 0. */
int player_is_alive(const Player *p);

/*
 * Apply a final damage amount to the player.
 * 'damage' must already include any agreed defense calculation; this
 * function deliberately does not invent or apply a DEF formula.
 */
CombatResult player_take_damage(Player *p, int damage);

/* Apply a potion's healing value and enforce the Overheal Toxicity rule. */
CombatResult use_health_potion(Player *p, int heal_amount);

/* Enemy encounter hook; full mechanics must be agreed upon by the team. */
CombatResult start_enemy_combat(Player *p);

#endif /* COMBAT_H */
