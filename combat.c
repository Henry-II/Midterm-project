/*
 * combat.c
 * Module 3: player state, statistics, defense, enemy encounters, and healing.
 *
 * This version implements the combat rules discussed by the team while
 * keeping all supplied group files unchanged.  It follows C89 declaration
 * rules and uses traditional C comments as required by the project guide.
 */

#include <limits.h>          /* INT_MAX protects arithmetic from overflow. */
#include <stddef.h>          /* NULL is used for pointer validation. */
#include <stdio.h>           /* printf provides terminal feedback. */
#include <stdlib.h>          /* rand generates bounded enemy attributes. */
#include "combat.h"          /* Shared Player, Enemy, and function declarations. */
#include "memory_tracker.h" /* Required project header in every .c file. */

/*
 * FUNCTION: initialize_player
 * PURPOSE:
 *   Set all player attributes in one place.  For the agreed starting shield,
 *   main.c should pass PLAYER_STARTING_DEF (5) as starting_def.
 *
 * DESIGN:
 *   The starting DEF is also stored as max_def.  This lets the shield lose
 *   points during combat and recharge gradually without exceeding 5.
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

    if (atk < 0 || starting_def < 0)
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
 *   Check the common Player invariants before modifying player state.
 *
 * NOTE:
 *   HP is deliberately not restricted to max_hp here.  The assignment's
 *   Overheal Toxicity rule halves the combined HP value and does not instruct
 *   us to cap the result afterward.
 */
int player_stats_are_valid(const Player *p)
{
    if (p == NULL)
    {
        return 0;
    }

    if (p->max_hp <= 0 || p->hp < 0 || p->atk < 0)
    {
        return 0;
    }

    if (p->max_def < 0 || p->def < 0 || p->def > p->max_def)
    {
        return 0;
    }

    return 1;
}

/* FUNCTION: player_is_alive
 * PURPOSE: Provide main.c with a consistent player-defeat check.
 */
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
 *   Restore one DEF point after a movement action.  The caller is responsible
 *   for invoking this exactly once for the movement event defined by the team.
 *
 * DESIGN ASSUMPTION:
 *   "Recharge with every movement action" is interpreted as +1 DEF per action,
 *   not an instant refill.  The value is clamped at max_def (normally 5).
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
 *   Apply raw damage from an enemy.  DEF behaves as a shield: it absorbs as
 *   much of the incoming damage as possible before HP is reduced.
 *
 * EXAMPLE:
 *   Incoming damage 15, current DEF 5: DEF becomes 0 and HP loses 10.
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

    /* DEF absorbs the smaller of incoming damage and remaining DEF. */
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
        printf("Defense absorbed %d damage. HP remains %d/%d; DEF is %d/%d.\n",
               absorbed_damage, p->hp, p->max_hp, p->def, p->max_def);
        return COMBAT_DAMAGE_ABSORBED;
    }

    if (hp_damage >= p->hp)
    {
        printf("Defense absorbed %d damage. The remaining %d damage is lethal.\n",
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
 *   Apply the exact Overheal Toxicity mechanic from page 11 of the guide.
 *   If current HP plus healing is GREATER THAN max_hp, the combined amount is
 *   divided by two using integer division.  It is not capped at max_hp.
 */
CombatResult use_health_potion(Player *p, int heal_amount)
{
    int projected_hp;

    if (!player_stats_are_valid(p) || heal_amount <= 0)
    {
        printf("Cannot use potion: invalid player data or healing value.\n");
        return COMBAT_ERROR;
    }

    /* Check before addition so a large potion value cannot overflow an int. */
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
    printf("Potion used successfully. HP is now %d/%d.\n",
           p->hp, p->max_hp);

    return COMBAT_POTION_APPLIED;
}

/*
 * FUNCTION: initialize_enemy
 * PURPOSE:
 *   Generate one enemy's statistics once when a map begins.
 *
 * PROPOSED BALANCE (team-adjustable):
 *   HP ranges from player ATK to 2 * player ATK, so an enemy takes at most
 *   two player attacks to defeat.
 *   Damage ranges from 1 to 20% of player max HP (integer division).
 *   A minimum of 1 is used only when max_hp is below 5, because otherwise
 *   integer 20% would be zero and the enemy could not hurt the player.
 *
 * IMPORTANT:
 *   main.c should call srand() once at program startup if random enemies are
 *   wanted.  Do not reseed here; doing so could repeat values on rapid calls.
 */
int initialize_enemy(Enemy *enemy, const Player *p)
{
    int max_enemy_damage;
    int hp_range;

    if (enemy == NULL || !player_stats_are_valid(p))
    {
        return 0;
    }

    if (p->atk <= 0 || p->atk > INT_MAX / 2)
    {
        return 0;
    }

    enemy->max_hp = p->atk * 2;
    hp_range = enemy->max_hp - p->atk + 1;
    enemy->hp = p->atk + (rand() % hp_range);

    /* Split the percentage calculation to avoid overflowing max_hp * 20. */
    max_enemy_damage = (p->max_hp / 100) * ENEMY_MAX_DAMAGE_PERCENT;
    max_enemy_damage = max_enemy_damage +
        ((p->max_hp % 100) * ENEMY_MAX_DAMAGE_PERCENT) / 100;
    if (max_enemy_damage < 1)
    {
        max_enemy_damage = 1;
    }

    enemy->damage = 1 + (rand() % max_enemy_damage);
    enemy->active = 1;

    return 1;
}

/* FUNCTION: enemy_stats_are_valid
 * PURPOSE: Prevent encounters with missing, defeated, or malformed enemies.
 */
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
 * FUNCTION: is_walkable_retreat_tile
 * PURPOSE:
 *   Confirm that the tile occupied before the attempted enemy move is a safe
 *   place to leave the player after a failed encounter.
 *
 * The current project map uses '#': wall, '.': floor, 'M': potion, and 'E':
 * enemy.  A previous position must not be a wall, enemy, or blank padding.
 */
static int is_walkable_retreat_tile(char cell)
{
    if (cell == '.' || cell == 'M' || cell == 'P')
    {
        return 1;
    }

    return 0;
}

/*
 * FUNCTION: start_enemy_combat
 * PURPOSE:
 *   Resolve one attempt to enter an enemy tile.
 *
 * TURN SEQUENCE:
 *   1. Confirm that the source tile is a valid walkable tile and target is E.
 *   2. Player attacks first, dealing exactly p->atk damage to the enemy.
 *   3. If enemy HP reaches zero, replace E with '.' and move player into it.
 *   4. Otherwise, enemy retaliates with its stored damage value.
 *   5. player_take_damage() lets DEF absorb damage before HP.
 *   6. If enemy survives, player coordinates stay at the previous safe tile.
 *
 * The Enemy object must be retained by main.c between attempts so enemy HP
 * does not reset after the player is pushed back.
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

    if (enemy->active == 0 || map_grid == NULL || player_x == NULL || player_y == NULL)
    {
        return COMBAT_ERROR;
    }

    if (total_rows <= 0 || total_cols <= 0)
    {
        return COMBAT_ERROR;
    }

    previous_x = *player_x;
    previous_y = *player_y;

    /* Check both the current player tile and the target tile before indexing. */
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

    if (!is_walkable_retreat_tile(map_grid[previous_y][previous_x]))
    {
        printf("Combat cancelled: the player's retreat tile is not walkable.\n");
        return COMBAT_ERROR;
    }

    if (map_grid[target_y][target_x] != 'E')
    {
        printf("Combat cancelled: the target tile does not contain an enemy.\n");
        return COMBAT_ERROR;
    }

    /* The E tile must be directly adjacent to the player's current tile. */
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

    /* Player attacks first.  The attack value is the damage for this strike. */
    printf("You strike the enemy for %d damage.\n", p->atk);

    if (p->atk >= enemy->hp)
    {
        enemy->hp = 0;
        enemy->active = 0;
        map_grid[target_y][target_x] = '.';
        *player_x = target_x;
        *player_y = target_y;

        printf("Enemy defeated! The path is now clear.\n");
        return COMBAT_ENEMY_DEFEATED;
    }

    /* The enemy survives this strike; preserve its remaining HP for next time. */
    enemy->hp = enemy->hp - p->atk;
    printf("Enemy survives with %d/%d HP.\n", enemy->hp, enemy->max_hp);

    /* Enemy retaliates only if it survived the player's attack. */
    printf("The enemy retaliates for %d damage.\n", enemy->damage);
    damage_result = player_take_damage(p, enemy->damage);

    /*
     * Knockback: because player coordinates were not advanced onto E, restore
     * the saved source tile explicitly.  That source was checked as walkable.
     */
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

    printf("You are pushed back to (%d, %d).\n", *player_x, *player_y);
    return COMBAT_ENCOUNTER_REPELLED;
}

/*
 * INTEGRATION PLAN FOR THE OTHER MODULES:
 *
 * 1. main.c owns one Player variable and one Enemy variable for this map.
 *    Initialize the player once, passing PLAYER_STARTING_DEF (5) as the
 *    starting_def argument.  Call srand() once in main.c if random enemy
 *    statistics are wanted, then call initialize_enemy(&enemy, &player) once
 *    after the player is initialized.  Do not recreate the enemy on each turn.
 *
 * 2. engine.c already calculates projected_x/projected_y and reads the target
 *    map cell.  Its current check_projected_coords() treats any cell other
 *    than '#' or 'M' as a normal move, so main.c/engine.c must check whether
 *    grid[projected_y][projected_x] == 'E' BEFORE treating the move as normal.
 *    The existing engine.c is intentionally not edited by this combat draft.
 *
 * 3. When an E tile is encountered, call start_enemy_combat() BEFORE updating
 *    the player's x/y coordinates.  Pass the old player coordinates by pointer
 *    and projected_x/projected_y as target coordinates.  If the result is
 *    COMBAT_ENEMY_DEFEATED, the function has changed E to '.' and updated the
 *    player coordinates to the target.  If the result is
 *    COMBAT_ENCOUNTER_REPELLED, coordinates remain at the previous walkable
 *    tile and the E tile remains for the next attempt.  If the result is
 *    COMBAT_PLAYER_DEFEATED, end the game.  If the player is knocked back,
 *    the next attempt uses the reduced Enemy HP stored in enemy.
 *
 * 4. The movement handler should call recharge_player_defense(&player) once
 *    for each movement action according to the team's chosen timing.  This
 *    function restores exactly one DEF point and never exceeds max_def.  The
 *    team should decide whether blocked movement commands count as actions and
 *    whether recharge occurs before or after the encounter resolution.
 *
 * 5. For ordinary enemy damage, start_enemy_combat() passes enemy->damage to
 *    player_take_damage().  That function treats the argument as RAW damage,
 *    uses current DEF as a shield, reduces DEF first, and sends only the
 *    remainder to HP.  The suggested defense range is 0..5.
 *
 * 6. inventory.c should continue to own the linked list.  When a potion is
 *    selected, inventory.c passes its healing value to
 *    use_health_potion(&player, healing_value).  The combat module modifies
 *    the same Player object used by main.c for the status display.
 *
 * 7. This module performs no dynamic allocation, so it needs no MALLOC/FREE
 *    calls.  It includes memory_tracker.h as required and does not call the
 *    standard malloc() or free() functions.
 *
 * 8. This draft supports one persistent Enemy object, matching the single E
 *    tile in the supplied map.map.  Multiple enemies would require one Enemy
 *    record per E tile (or an equivalent map-to-enemy data structure).
 */
