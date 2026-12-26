/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 hero_trails_l00[];
s32 current_level = -1;

/* Returns 1 if a new trail point is due: the hero is at least 4 units in x and y from the last
   recorded one, or none is recorded. Returns 0 in hero state 12, when +0x2F0 is 0, or in levels
   1 and 21 with an object of class 0x20F0 at +0x2EC. */
s32 hero_trail_point_due(u8 *hero) {
    union { vu0_q q; f32 x; } slot0;
    s32 count;
    u8 *trail;
    s32 level;
    u8 *object;
    vu0_q offset;

    trail = ((*(s32 *)(hero + 0x2F10) * 0x110) + hero_trails_l00);
    if (*(s16 *)(hero + 0x430) == 12) {
        return 0;
    }
    level = current_level;
    if (*(s32 *)(hero + 0x2F0) == 0) {
        goto block27;
    }
    if (level == 1) {
        goto block20;
    }
    if (level != 21) {
        goto block29;
    }
block20: ;
    object = *(u8 **)(hero + 0x2EC);
    if (object == 0) {
        goto block29;
    }
    if (*(s16 *)(object + 0xBC) != 0x20F0) {
        goto block29;
    }
block27: ;
    return 0;
block29: ;
    count = *(s32 *)(trail + 0x104);
    if (count <= 0) {
        goto block48;
    }
    offset = vu0_sub_xyz(*(vu0_q *)(hero + 0xA0), *(vu0_q *)((u8 *)((s32)((u32)(*(s32 *)(trail + 0x100)) << 5) + (u32)trail)));
    slot0.q = vu0_sum_xy(vu0_mul(offset, offset));
    if ((vec_x(slot0.q) < 16.0f) != 0) {
        return 0;
    }
block48: ;
    return 1;
}
