#ifndef COMBAT_H
#define COMBAT_H

/*
 * Shared player data contract for the first draft of combat.c.
 *
 * The guide explicitly uses hp and max_hp in its Overheal Toxicity example
 * and displays HP, ATK, and DEF in the sample terminal status bar.  The team
 * should use this one shared definition across modules.  If the project
 * already has a central Player structure, keep that definition instead and
 * adapt the combat.c field references to it; do not define Player twice.
 */
typedef struct Player
{
    int hp;       /* Player's current health. */
    int max_hp;   /* Player's maximum health. */
    int atk;      /* Player's attack statistic, shown in the status bar. */
    int def;      /* Player's defense statistic, shown in the status bar. */
} Player;

/* Result codes shared with the caller (for example, inventory.c or main.c). */
typedef enum CombatResult
{
    COMBAT_ERROR = -1,
    COMBAT_NOT_IMPLEMENTED = 0,
    COMBAT_POTION_APPLIED = 1,
    COMBAT_TOXICITY_TRIGGERED = 2
} CombatResult;

/* Apply a potion's healing value and enforce the Overheal Toxicity rule. */
CombatResult use_health_potion(Player *p, int heal_amount);

/* Return 1 while HP is positive; otherwise return 0. */
int player_is_alive(const Player *p);

/* Enemy encounter hook; full mechanics must be agreed upon by the team. */
CombatResult start_enemy_combat(Player *p);

#endif /* COMBAT_H */
