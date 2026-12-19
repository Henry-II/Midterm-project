TERMINAL DUNGEON RPG - COMBAT INTEGRATION BUILD
================================================

This directory is a separate integrated copy of the group's latest files.
The originally uploaded files were not overwritten or edited in place.

FILES
-----
main.c             Integrates the combat module into the main game loop.
combat.c/.h        Player, Enemy, damage, healing, spawning, and combat logic.
inventory.c/.h     Original inventory behavior plus item lookup/removal helpers.
engine.c/.h        Original movement helpers; boundary_check has a parameter bug fix.
map.c/.h           Group map loader and map declarations.
memory_tracker.c/.h Group tracker plus counter spelling and FREE(rows) fixes.
level1.map         Current Level 1 map.
combat_test.c      Standalone tests for combat.c; not part of the game executable.

BUILD THE GAME
--------------
gcc -ansi -pedantic -Wall -Wextra main.c map.c engine.c memory_tracker.c inventory.c combat.c -o game

Run:
./game

BUILD THE STANDALONE COMBAT TESTS
---------------------------------
gcc -ansi -pedantic -Wall -Wextra combat.c combat_test.c -o combat_test
./combat_test

The standalone test program has its own main() and must not be included in the
full game build.

MAIN CONTROLS
-------------
W/A/S/D : Move.
I       : Use an inventory item. At the selection prompt, enter M for a
          Health Potion.
Q       : Quit.

CURRENT INTEGRATED BEHAVIOR
---------------------------
1. main.c initializes Player with 100 current/max HP, 20 ATK, and DEF 5.
   These are initial balancing values based on the assignment's UI example;
   the team can adjust the constants near the top of main.c.
2. main.c seeds rand() once and initializes the first E marker in the loaded map.
3. An E tile is intercepted before ordinary engine movement logic.
4. The player attacks first for exactly Player.atk damage.
5. If the enemy survives, it retaliates using its stored raw damage. DEF absorbs
   damage before HP; a surviving enemy keeps its reduced HP and the player stays
   on the previous walkable tile.
6. When the enemy is defeated, E becomes '.' and the player moves into that tile.
7. DEF regenerates by one after each successful movement, including entering a
   defeated enemy's tile. Blocked moves and repelled combat do not regenerate DEF.
8. An M item is a Health Potion with a healing value of 20, using the assignment's
   Overheal Toxicity mechanic. The item is consumed only if combat.c accepts use.
9. The displayed HUD shows HP, ATK, and current/max DEF after each action.

INVENTORY STATUS
----------------
The current inventory code has default items S and A, plus map pickups M, S, K.
Only M (Health Potion) currently has an implemented use effect. S, A, and K
remain stored items until the group defines their effects. The inventory's
five-item capacity and map-squeezing behavior are retained.

FUTURE ENEMY SPAWNING / LEVEL SUPPORT
-------------------------------------
The current map has one pre-placed E marker, so this integrated main.c tracks
one Enemy structure and its coordinates. combat.c already provides:
  initialize_enemy_from_map(...)
  spawn_enemy_at(...)
  spawn_enemy_on_map(...)

When a future game event decides an enemy should spawn at a specific coordinate,
main.c can call:
  if (spawn_enemy_at(&enemy, &player, grid, max_rows, max_cols,
                     spawn_x, spawn_y, herox, heroy)) {
      enemy_ready = 1;
      enemy_x = spawn_x;
      enemy_y = spawn_y;
  }

For a random spawn location, use spawn_enemy_on_map(...) and assign its returned
spawn_x/spawn_y values to enemy_x/enemy_y. These functions operate on an already
loaded grid. They do not switch levels or load another map. If levels are added
later, map.c/main.c will load the new map and call the relevant enemy setup
function. A separate Enemy record is required for every simultaneously active E.

CHANGES AND REASONS
-------------------
main.c:
  - Included combat.h and time.h; main owns Player/Enemy and seeds random values.
  - Initialized Player and the first E marker after loading the map.
  - Added the E-tile branch before ordinary movement so E is not treated as floor.
  - Called start_enemy_combat before changing the player's current coordinates.
  - Recharged DEF only after successful movement, not after blocked/repelled moves.
  - Added the [I] item-use control, status display, and game-over handling.
  - Moved tile access after a bounds check. The previous code read grid using
    projected coordinates before checking whether those coordinates were valid.
  - Freed the inventory list in the player-not-found startup error path.
  - Added comments beside every new integration block/change in main.c.

inventory.c/.h:
  - Added inventory_has_item() and inventory_remove_item() so main.c can safely
    check for an M potion and remove its node after successful use.
  - Decremented the item count and released the consumed node through FREE3().
  - Reset head/max_item in freeHead() after list cleanup.

engine.c:
  - Fixed boundary_check() to check its x/y parameters instead of unrelated
    projected_x/projected_y globals. This makes it a correct reusable check.

memory_tracker.c/.h:
  - Corrected allocaitonCount to allocationCount to match the header declaration.
  - Changed FREE(rows) to loop over rows instead of silently using max_rows.
  - Set grid to NULL after releasing the map pointer array.

combat.c:
  - Added A as a recognized walkable dropped-inventory tile so a player standing
    over a dropped A item can still be pushed back from an enemy encounter.

KNOWN LIMITATIONS / TEAM DECISIONS
----------------------------------
1. The game currently supports one active enemy record. Multiple E markers need
   a collection/array of Enemy records associated with tile coordinates.
2. No level switch is implemented. The spawn APIs can be reused after a future
   map load, without changing their combat rules.
3. Confirm starting HP/ATK and enemy HP/damage balance with the team.
4. Confirm that M should heal 20 HP. This value follows the assignment example.
5. Define what S, A, and K do when selected; currently only M is usable.
6. The inventory API still models the existing five-item list. The current
   item-selection prompt chooses by symbol, not by numbered slot.
7. The map loader still opens the fixed filename level1.map.

MEMORY TRACKING
---------------
The integrated inventory uses MALLOC3/FREE3 for linked-list nodes. The map uses
MALLOC1/MALLOC2 and FREE1/FREE2. The tracker names now match and the tested game
exit reports the same allocation and free count for the exercised paths.
