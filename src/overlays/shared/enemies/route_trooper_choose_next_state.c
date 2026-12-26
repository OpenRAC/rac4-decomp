/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern vu0_q func_L01_004B3898(u8 *);
extern s32 route_trooper_pick_attack(u8 *);
extern s32 rand_below(s32);
extern void moby_set_state(u8 *, s32, s32);

/* Picks state 0x10, 0x11 or 0x12 for the moby: by its hit count and, without a partner (-1), by the
   squared distance in the plane to its target point. */
void route_trooper_choose_next_state(u8 *moby) {
    union { vu0_q q; f32 x; } squared;
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q target;
    vu0_q offset;
    f32 distance;

    if (*(s16 *)(vars + 0x67E) == -1) {
        *(s16 *)(vars + 0x67E) = route_trooper_pick_attack(moby);
    }
    if (*(s16 *)(vars + 0x67E) == 0) {
        moby_set_state(moby, 0x12, 5);
    } else if (*(s32 *)(vars + 0x46C) != -1) {
        if (vars[0x687] < 2) {
            moby_set_state(moby, 0x12, 5);
        } else if (rand_below(4)) {
            moby_set_state(moby, 0x12, 5);
        } else {
            moby_set_state(moby, 0x11, 5);
        }
    } else {
        target = func_L01_004B3898(moby);
        offset = vu0_sub_xyz(*(vu0_q *)(moby + 0x10), target);
        squared.q = vu0_sum_xy(vu0_square(offset));
        distance = vu0_read_x(squared.q);
        if (vars[0x687] < 2) {
            moby_set_state(moby, 0x12, 5);
        } else if (64.0f < distance && distance < 900.0f) {
            moby_set_state(moby, 0x12, 5);
        } else {
            moby_set_state(moby, 0x10, 5);
        }
    }
}
