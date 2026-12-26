#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

s32 arena_menu_find_active_entry();
s32 arena_menu_find_unfinished_entry();
s32 arena_menu_find_marked_entry();
s32 challenge_set_level_get(s32);
extern s32 current_level;
extern s32 challenge_menu_level;

// Choose a result: `arena_menu_find_active_entry` when `current_level` equals
// `challenge_set_level_get`(`challenge_menu_level`), else `arena_menu_find_unfinished_entry`, `arena_menu_find_active_entry` and
// `arena_menu_find_marked_entry` in turn until one gives something other than -1. Returns 0 when
// all give -1.
s32 arena_menu_default_selection(void) {
    s32 result;

    result = -1;
    if (current_level == challenge_set_level_get(challenge_menu_level)) {
        result = arena_menu_find_active_entry();
    }
    if (result == -1) {
        result = arena_menu_find_unfinished_entry();
        if (result == -1) {
            result = arena_menu_find_active_entry();
            if (result == -1) {
                result = arena_menu_find_marked_entry();
            }
        }
    }
    return result == -1 ? 0 : result;
}
