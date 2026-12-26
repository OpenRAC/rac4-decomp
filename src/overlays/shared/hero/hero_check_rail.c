/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 hero_find_rail(u8 *, vu0_q, s32 *, vu0_q *, s32 *, f32 *, s32 *, s32, s32, s32);
extern void hero_update_weapon_11_link(u8 *);

/* Look for a rail the player can get on and store its point when it is close to his feet. */
void hero_check_rail(u8 *hero) {
    vu0_q point;
    s32 rail;
    s32 segment;
    f32 fraction;
    s32 w60;
    f32 height_above;
    s32 state_type;
    s32 state;

    *(s32 *)(hero + 0x4AC) = 0;
    if (*(s16 *)(hero + 0x3FE) != 0) {
        return;
    }
    state_type = *(s32 *)(hero + 0x25D4);
    if (state_type != 2 && state_type != 0 && state_type != 1 && state_type != 6) {
        state = *(s32 *)(hero + 0x25CC);
        if (state != 1 && !(((u32)(state - 0x28) < 2 || state == 0x3F) &&
                            (*(s32 *)(hero + 0x4B0) != 0 || *(s32 *)(hero + 0x504) != 0))) {
            if (state_type != 4) {
                return;
            }
            if (hero[0x1D0E] == 0 && *(s16 *)(hero + 0x400) == 0) {
                return;
            }
        }
    }
    if (hero_find_rail(hero, *(vu0_q *)(hero + 0xA0), &rail, &point, &segment, &fraction, &w60, 0, 0, 0) != 0) {
        if (*(s32 *)(hero + 0x25CC) == 0x28) {
            return;
        }
        if (*(s32 *)(hero + 0x25CC) == 0x3F && *(s32 *)(hero + 0x504) != 0 && rail == *(s32 *)(hero + 0x4A0)) {
            return;
        }
        height_above = vu0_lane_z(*(vu0_q *)(hero + 0xA0)) - vec_z(point);
        if (-0.5f < height_above) {
            if (height_above < 0.57f || *(s16 *)(hero + 0x400) != 0) {
                *(vu0_q *)(hero + 0x440) = point;
                *(s32 *)(hero + 0x4A0) = rail;
                *(s32 *)(hero + 0x4A4) = segment;
                *(f32 *)(hero + 0x4A8) = fraction;
                *(s32 *)(hero + 0x4C4) = w60;
                *(s32 *)(hero + 0x4AC) = 1;
            }
        }
    }
    hero_update_weapon_11_link(hero);
}
