#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 multiplayer_match_mode;
extern s32 weapon_get_special_mod(s32, s32);

/* Fills the spread, tilt, range and number of shots per side of a shock cannon blast, adjusted
   for the weapon's mod; the range is 20 when `multiplayer_match_mode` is 1. */
void shock_cannon_get_reach(u8 *hero, f32 *reach) {
    if (reach != 0) {
        reach[0] = 25.0f;
        reach[1] = 13.5f;
        reach[2] = 30.0f;
        if (multiplayer_match_mode == 1) {
            reach[2] = 20.0f;
        }
        *(s32 *)(reach + 3) = 3;
        if (hero != 0) {
            if (weapon_get_special_mod(*(s32 *)(hero + 0x26E4), 3) == 3) {
                reach[0] += -11.0f;
                reach[2] += 4.0f;
            }
            if (weapon_get_special_mod(*(s32 *)(hero + 0x26E4), 3) == 2) {
                reach[0] += 16.0f;
                reach[1] += 10.0f;
                reach[2] += -3.0f;
                *(s32 *)(reach + 3) += 1;
            }
            if (multiplayer_match_mode == 1) {
                reach[2] = 20.0f;
            }
        }
    }
}
