/*
 * combat.c
 *
 * First-draft skeleton for Module 3 of the Terminal Dungeon RPG Engine.
 * Responsibilities from the assignment guide:
 *   1. Maintain and use the Player state/statistics structure.
 *   2. Apply health-potion healing.
 *   3. Enforce the special Overheal Toxicity rule.
 *   4. Provide an entry point for enemy encounters detected by engine.c.
 *
 * IMPORTANT SHARED-HEADER CONTRACT:
 * Player and CombatResult are declared in combat.h.  Other modules should
 * include that same header instead of creating their own Player structure.
 */

#include <limits.h>          /* INT_MAX: protects the HP addition from overflow. */
#include <stddef.h>          /* NULL: used to validate Player pointers. */
#include <stdio.h>           /* printf: the required toxicity feedback message. */
#include "combat.h"          /* Shared Player structure and public function declarations. */
#include "memory_tracker.h" /* Required by the assignment in every .c file. */

/*
 * FUNCTION: use_health_potion
 * PURPOSE:
 *   Apply the healing value of a potion directly to the Player structure.
 *   The Player pointer is required so that the actual game state is changed,
 *   not merely a local copy of the player's HP.
 *
 * OVERHEAL TOXICITY RULE (mandatory):
 *   Calculate current HP + potion healing first.
 *   If that total is GREATER THAN max_hp, set HP to half of the combined
 *   total using integer division.  Do not cap it at max_hp and do not use
 *   ordinary healing logic in this branch.
 *   If the total is equal to or below max_hp, apply the healing normally.
 *
 * RETURN VALUE:
 *   COMBAT_ERROR             Invalid pointer/data or unsafe arithmetic.
 *   COMBAT_POTION_APPLIED    Potion was applied without toxicity.
 *   COMBAT_TOXICITY_TRIGGERED Overheal Toxicity was triggered.
 */
CombatResult use_health_potion(Player *p, int heal_amount)
{
    int projected_hp;

    /* A null pointer means there is no Player state to update. */
    if (p == NULL)
    {
        printf("Cannot use potion: player data is unavailable.\n");
        return COMBAT_ERROR;
    }

    /* Reject invalid healing data and an invalid maximum-health setting. */
    if (p->max_hp <= 0 || p->hp < 0 || heal_amount <= 0)
    {
        printf("Cannot use potion: invalid player HP or healing value.\n");
        return COMBAT_ERROR;
    }

    /*
     * Check before adding so that p->hp + heal_amount cannot overflow int.
     * This keeps the subsequent comparison and division well-defined.
     */
    if (heal_amount > INT_MAX - p->hp)
    {
        printf("Cannot use potion: healing value is too large.\n");
        return COMBAT_ERROR;
    }

    /* Calculate the proposed HP before modifying the Player structure. */
    projected_hp = p->hp + heal_amount;

    /*
     * IMPORTANT: The comparison is strictly greater-than.
     * Reaching max_hp exactly is normal healing and does not cause toxicity.
     */
    if (projected_hp > p->max_hp)
    {
        /* Assignment rule: halve the combined HP using integer division. */
        p->hp = projected_hp / 2;

        /* The guide specifically requires a terminal message for the backfire. */
        printf("OVERHEAL TOXICITY! The potion backfires. HP is now %d.\n",
               p->hp);

        return COMBAT_TOXICITY_TRIGGERED;
    }

    /* Normal healing: the projected value is at or below maximum HP. */
    p->hp = projected_hp;
    printf("Potion used successfully. HP is now %d/%d.\n",
           p->hp, p->max_hp);

    return COMBAT_POTION_APPLIED;
}

/*
 * FUNCTION: player_is_alive
 * PURPOSE:
 *   Give main.c a small, consistent way to determine whether the player can
 *   continue.  The main loop can check this after combat or another action.
 *   A null pointer is treated as unavailable/not alive.
 *
 * NOTE:
 *   The guide does not prescribe this helper's exact name; it is a proposed
 *   convenience function for checking the Player state.
 */
int player_is_alive(const Player *p)
{
    if (p == NULL)
    {
        return 0;
    }

    if (p->hp > 0)
    {
        return 1;
    }

    return 0;
}

/*
 * FUNCTION: start_enemy_combat
 * PURPOSE:
 *   Public entry point for an enemy collision.  engine.c can call this after
 *   detecting an 'E' tile, as described in the movement/interaction section.
 *
 * PLANNED IMPLEMENTATION:
 *   1. Receive the shared Player pointer.
 *   2. Load or receive the enemy's agreed statistics.
 *   3. Resolve player/enemy turns using the team's agreed rules.
 *   4. Update the Player structure through the pointer.
 *   5. Return a documented result for main.c to process and render.
 */
CombatResult start_enemy_combat(Player *p)
{
    if (p == NULL)
    {
        printf("Cannot start combat: player data is unavailable.\n");
        return COMBAT_ERROR;
    }

    if (p->hp <= 0)
    {
        printf("Cannot start combat: the player has no remaining HP.\n");
        return COMBAT_ERROR;
    }

    /* TODO: Replace this message and return value with the agreed combat rules. */
    printf("Enemy encountered. Combat resolution is not implemented yet.\n");
    return COMBAT_NOT_IMPLEMENTED;
}

/*
 * INTEGRATION PLAN:
 *
 * 1. combat.h defines the shared Player structure and the public function
 *    prototypes.  main.c creates/initializes one Player variable, then passes
 *    its address to this module.  engine.c and inventory.c include combat.h
 *    so every module uses the same structure definition.
 *
 * 2. engine.c checks the adjacent map tile.  If it is 'E', it calls
 *    start_enemy_combat(&player).  If it is 'M', it routes the pickup to
 *    inventory.c instead.  The exact enemy-combat rules must be agreed upon
 *    by the team before the placeholder above becomes a full implementation.
 *
 * 3. inventory.c manages the linked-list item and, when the player chooses a
 *    health potion, passes its healing value to
 *    use_health_potion(&player, healing_value).  This module updates the
 *    Player HP directly and prints the required Overheal Toxicity message.
 *
 * 4. main.c remains responsible for the input loop and terminal UI.  After
 *    an action, it can read the shared Player fields to redraw the status bar
 *    (HP, maximum HP, ATK, and DEF), and can call player_is_alive() to decide
 *    whether the game should continue.
 *
 * 5. This file does not allocate dynamic memory in the current design.  The
 *    required memory_tracker.h is included, and no direct malloc() or free()
 *    calls are used.  If a later agreed feature needs dynamic allocation, it
 *    must use the assignment's MALLOC() and FREE() wrappers.
 */
