/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void moby_set_state(void *object, s32 state, s32 animation);
extern s32 func_L01_005A2F40(void *, void *);

static __inline__ s32 first_time(u8 *m) {
    s32 f = m[0xBE];
    if (!(f & 2)) {
        m[0xBE] = f | 2;
        return 1;
    }
    return 0;
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return r & 0xFF;
}

/* Handles the drone's current action (moby +0x69): on the first frame of each it picks the next
   state, and in one case lifts the saved point at least 3.8 units above the ground height. */
void drone_handle_action(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    switch (moby[0x69]) {
    case 0:
        if (first_time(moby) && *(s32 *)(vars + 0x40C) != -1) {
            moby_set_state(moby, 4, -1);
        }
        if (func_L01_005A2F40(moby, vars + 0x310)) {
            if (!vars[0x592] && *(s32 *)(vars + 0x418) >= 0) {
                moby_set_state(moby, 6, 1);
            } else {
                moby_set_state(moby, 7, 3);
                *(vu0_q *)(vars + 0x550) = *(vu0_q *)(moby + 0x10);
            }
        }
        break;
    case 1:
        break;
    case 2:
        if (func_L01_005A2F40(moby, vars + 0x310)) {
            moby_set_state(moby, 8, 3);
            *(vu0_q *)(vars + 0x550) = *(vu0_q *)(moby + 0x10);
        }
        break;
    case 3:
        if (first_time(moby)) {
            f32 k = 3.8f;
            if (below(*(f32 *)(moby + 0x18) - k, *(f32 *)(vars + 0x134))) {
                *(vu0_q *)(vars + 0x550) = vu0_set_z(*(vu0_q *)(vars + 0x550), vu0_float_x(*(f32 *)(vars + 0x134) + 3.8f));
            }
        }
        if (*(s32 *)(vars + 0x334) < 0 && (moby[0x20] == 8 || moby[0x20] == 0xB)) {
            moby_set_state(moby, 3, 2);
        }
        break;
    }
}
