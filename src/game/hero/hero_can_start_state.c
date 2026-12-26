#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* US port of the matched PAL object-action eligibility routine. */

extern s32 game_state;

/* Tells whether the hero may start the action or state given by new_state and arg2 from the current
   state, game state and state group. */
s32 hero_can_start_state(u8 *hero, s32 new_state, s32 arg2) {
    s32 is_exception = 0;
    s32 current_state = *(s32 *)(hero + 0x25CC);

    if (current_state == 0x39 || current_state == 0x8E ||
        (current_state == 0x99 && (*(s32 *)(hero + 0x25D8) == 0x39 ||
                          *(s32 *)(hero + 0x25D8) == 0x8E))) {
        if (new_state == 0x7A || new_state == 0x7E || new_state == 0x7B ||
            new_state == 0x76 || new_state == 0x94) {
            is_exception = 1;
        }
    }
    if (is_exception == 0 && *(s32 *)(hero + 0x25D4) == 0x14 &&
        (new_state != 0x63 || arg2 != 2)) {
        return 0;
    }
    if ((game_state == 2 || game_state == 6) && arg2 != 2) {
        return 0;
    }
    if (is_exception == 0 && *(f32 *)(hero + 0x2E20) == 0.0f &&
        (*(s32 *)(hero + 0x25D4) == 2 || *(s32 *)(hero + 0x25D4) == 7)) {
        if (new_state != 6 && new_state != 0x39 && new_state != 0x76 &&
            new_state != 0x7A && new_state != 0x7B && new_state != 0x7E &&
            new_state != 0x6A && new_state != 0x7F && new_state != 0x81 &&
            new_state != 0x99 && new_state != 0x94) {
            return 0;
        }
    }
    return 1;
}
