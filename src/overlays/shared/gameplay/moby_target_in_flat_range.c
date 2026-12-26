/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x9C];
    s16 class_id;
} Moby;

extern s32 func_00510CA8(Moby *);
extern s32 multiplayer_match_mode;
extern u8 *hero_pointers[10];

static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(b, a);

    d = vu0_sum_xy(vu0_mul(d, d));
    saved[0] = d;
    return vu0_read_x(d);
}

/* Whether an object that can be reached lies within the reach of another one over the ground; a hero who is in
 * vehicle state 9 already is not. */
s32 moby_target_in_flat_range(Moby *from, Moby *target) {
    f32 reach;
    s32 i;
    s32 near;

    if (!target) {
        return 0;
    }
    reach = 8.0f;
    if (multiplayer_match_mode != 1) {
        reach = 14.0f;
    }
    if (func_00510CA8(target)) {
        u8 *hero = hero_pointers[0];

        for (i = 0; i < 10; hero = hero_pointers[++i]) {
            if (hero && *(Moby **)(hero + 0x2EF0) == target && *(s32 *)(hero + 0x25D4) == 9 && *(s32 *)(hero + 0x25CC) != 0x37) {
                return 0;
            }
        }
    }
    near = 0;
    if (func_00510CA8(target) || target->class_id == 0x268B) {
        if (distance2_xy(from->pos, target->pos) < reach * reach) {
            near = 1;
        }
    }
    return near;
}
