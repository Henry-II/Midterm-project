/*
 * combat.c
 *
 * Module 3: Combat, player state, statistics, and item-use logic.
 *
 * Requirements explicitly stated in the assignment guide:
 *   1. Work with the Player state/statistics structure.
 *   2. Apply health-potion healing.
 *   3. Enforce the special Overheal Toxicity rule.
 *   4. Provide a cross-module entry point for enemy encounters.
 *
 * Independent helper functions added in this draft:
 *   - initialize_player(): sets a Player's starting attributes.
 *   - player_stats_are_valid(): checks basic Player data consistency.
 *   - player_take_damage(): applies a damage value already calculated by
 *     the caller.  It does not assume how ATK or DEF are used.
 *
 * IMPORTANT SHARED-HEADER CONTRACT:
 * Player and CombatResult are declared in combat.h.  Other modules should
 * include that same header instead of declaring their own versions.
 */

#include <limits.h>          /* INT_MAX: protects the HP addition from overflow. */
#include <stddef.h>          /* NULL: used to validate Player pointers. */
#include <stdio.h>           /* printf: terminal feedback for potion use. */
#include "combat.h"          /* Shared Player structure and public declarations. */
#include "memory_tracker.h" /* Required by the assignment in every .c file. */

/*
 * FUNCTION: initialize_player
 * PURPOSE:
 *   Initialize one Player structure using values selected by the game setup
 *   code in main.c.  Keeping this in one function avoids repeating field
 *   assignments across different parts of the program.
 *
 * INPUT:
 *   p           Address of the Player structure to initialize.
 *   starting_hp Initial HP; must be from 0 through max_hp.
 *   max_hp      Maximum HP; must be greater than zero.
 *   atk, def    Initial attack and defense attributes; must be non-negative.
 *
 * RETURN:
 *   1 if all values are valid and the structure was initialized; 0 otherwise.
 *
 * NOTE:
 *   The assignment guide does not prescribe starting attribute values.
 *   main.c should choose those values and pass them into this function.
 */
int initialize_player(Player *p, int starting_hp, int max_hp,
                      int atk, int def)
{
    if (p == NULL)
    {
        return 0;
    }

    if (max_hp <= 0 || starting_hp < 0 || starting_hp > max_hp)
    {
        return 0;
    }

    if (atk < 0 || def < 0)
    {
        return 0;
    }

    p->hp = starting_hp;
    p->max_hp = max_hp;
    p->atk = atk;
    p->def = def;

    return 1;
}

/*
 * FUNCTION: player_stats_are_valid
 * PURPOSE:
 *   Centralize basic checks so other combat functions do not each repeat
 *   the same pointer and attribute validation.
 *
 * IMPORTANT:
 *   This checks that max_hp is positive and that the numeric attributes are
 *   non-negative.  It does not impose hp <= max_hp, because the assignment's
 *   Overheal Toxicity formula must be followed exactly and calculates HP
 *   from the combined pre-backfire total divided by two.
 */
int player_stats_are_valid(const Player *p)
{
    if (p == NULL)
    {
        return 0;
    }

    if (p->max_hp <= 0 || p->hp < 0 || p->atk < 0 || p->def < 0)
    {
        return 0;
    }

    return 1;
}

/*
 * FUNCTION: player_is_alive
 * PURPOSE:
 *   Give main.c a consistent way to determine whether the player can
 *   continue.  A null or invalid Player pointer is treated as not alive.
 */
int player_is_alive(const Player *p)
{
    if (!player_stats_are_valid(p))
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
 * FUNCTION: player_take_damage
 * PURPOSE:
 *   Subtract a damage amount from the Player's HP and prevent HP from
 *   dropping below zero.
 *
 * IMPORTANT INTEGRATION BOUNDARY:
 *   The 'damage' argument is the FINAL damage amount.  This function does
 *   not calculate enemy attack power or apply the Player's DEF statistic,
 *   because the assignment guide does not specify a defense formula.
 *   Once the team agrees on that formula, the enemy-combat code can calculate
 *   the final amount and pass it here.
 *
 * RETURN:
 *   COMBAT_ERROR          Invalid Player data or negative damage.
 *   COMBAT_DAMAGE_APPLIED Player remains alive after damage.
 *   COMBAT_PLAYER_DEFEATED HP reached zero.
 */
CombatResult player_take_damage(Player *p, int damage)
{
    if (!player_stats_are_valid(p) || damage < 0)
    {
        return COMBAT_ERROR;
    }

    if (p->hp <= 0)
    {
        return COMBAT_PLAYER_DEFEATED;
    }

    /* A lethal hit sets HP to zero rather than allowing negative health. */
    if (damage >= p->hp)
    {
        p->hp = 0;
        return COMBAT_PLAYER_DEFEATED;
    }

    p->hp = p->hp - damage;
    return COMBAT_DAMAGE_APPLIED;
}

/*
 * FUNCTION: use_health_potion
 * PURPOSE:
 *   Apply a potion's healing value directly to the Player structure.
 *   The Player pointer ensures that the actual game state is modified.
 *
 * OVERHEAL TOXICITY RULE (mandatory):
 *   Calculate current HP + potion healing first.
 *   If the total is GREATER THAN max_hp, set HP to half of that combined
 *   total using integer division.  Do not cap it at max_hp.
 *   If the total is equal to or below max_hp, apply healing normally.
 *
 * RETURN:
 *   COMBAT_ERROR              Invalid pointer/data or unsafe arithmetic.
 *   COMBAT_POTION_APPLIED     Potion applied without toxicity.
 *   COMBAT_TOXICITY_TRIGGERED Overheal Toxicity was triggered.
 */
CombatResult use_health_potion(Player *p, int heal_amount)
{
    int projected_hp;

    if (!player_stats_are_valid(p) || heal_amount <= 0)
    {
        printf("Cannot use potion: invalid player data or healing value.\n");
        return COMBAT_ERROR;
    }

    /* Check before adding to prevent signed integer overflow. */
    if (heal_amount > INT_MAX - p->hp)
    {
        printf("Cannot use potion: healing value is too large.\n");
        return COMBAT_ERROR;
    }

    /* Calculate the proposed HP before modifying the Player structure. */
    projected_hp = p->hp + heal_amount;

    /* Strictly greater-than: exact maximum HP does not trigger toxicity. */
    if (projected_hp > p->max_hp)
    {
        /* Required rule: halve the combined HP using integer division. */
        p->hp = projected_hp / 2;

        printf("OVERHEAL TOXICITY! The potion backfires. HP is now %d.\n",
               p->hp);

        return COMBAT_TOXICITY_TRIGGERED;
    }

    /* Normal healing: projected HP is at or below the maximum. */
    p->hp = projected_hp;
    printf("Potion used successfully. HP is now %d/%d.\n",
           p->hp, p->max_hp);

    return COMBAT_POTION_APPLIED;
}

/*
 * FUNCTION: start_enemy_combat
 * PURPOSE:
 *   Public entry point for an enemy collision.  engine.c can call this after
 *   detecting an 'E' tile, as described in the assignment guide.
 *
 * FIRST-DRAFT STATUS:
 *   This remains a placeholder because the guide does not define enemy HP,
 *   enemy attack values, damage formulas, turn order, victory conditions,
 *   or combat rewards.  The team should agree on those rules before this
 *   function is completed.
 */
CombatResult start_enemy_combat(Player *p)
{
    if (!player_stats_are_valid(p))
    {
        printf("Cannot start combat: player data is invalid.\n");
        return COMBAT_ERROR;
    }

    if (!player_is_alive(p))
    {
        printf("Cannot start combat: the player has no remaining HP.\n");
        return COMBAT_ERROR;
    }

    /* TODO: Replace this placeholder after the team agrees on enemy rules. */
    printf("Enemy encountered. Combat resolution is not implemented yet.\n");
    return COMBAT_NOT_IMPLEMENTED;
}

/*
 * INTEGRATION PLAN:
 *
 * 1. Shared Player data:
 *    combat.h defines Player and the public function prototypes.  main.c
 *    should create one Player variable and initialize it by calling
 *    initialize_player().  All other modules should include combat.h rather
 *    than making separate Player definitions.
 *
 * 2. Player initialization and status:
 *    main.c chooses the starting HP, max HP, ATK, and DEF values.  It passes
 *    those values to initialize_player().  The UI in main.c reads the fields
 *    to render the status bar; player_is_alive() can be used to check whether
 *    the game should continue.
 *
 * 3. Enemy collision:
 *    engine.c detects an 'E' tile and calls start_enemy_combat(&player).
 *    Once the team establishes enemy statistics and combat rules, that
 *    function will calculate the encounter outcome and can call
 *    player_take_damage() with the final damage amount.
 *
 * 4. Damage and defense:
 *    player_take_damage() only applies a final damage value.  It deliberately
 *    does not decide how DEF reduces damage.  That formula must be agreed on
 *    by the team and implemented in the enemy-combat calculation before the
 *    final damage value is passed to this helper.
 *
 * 5. Potion use:
 *    inventory.c owns the linked list and identifies which potion the player
 *    selected.  It passes the potion's healing value to
 *    use_health_potion(&player, healing_value).  combat.c changes the shared
 *    Player HP and prints the required Overheal Toxicity feedback.
 *
 * 6. Memory management:
 *    This module currently allocates no dynamic memory.  It includes the
 *    required memory_tracker.h and uses no direct malloc() or free() calls.
 *    Any future dynamic allocation must use the assignment's MALLOC() and
 *    FREE() wrappers.
 */
