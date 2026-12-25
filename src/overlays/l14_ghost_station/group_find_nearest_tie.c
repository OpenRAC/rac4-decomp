/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Moby;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
} Tie;

extern s16 **D_0021E6F4;
extern Tie *D_00223190;

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(offset, offset), vu0_ones()), saved));
}

/* Returns the index of the scenery piece in a group that is nearest to the object, or -1 when
   the group is -1 or empty. */
s32 group_find_nearest_tie(Moby *moby, s32 group) {
    s32 nearest = -1;
    f32 nearest_distance;
    f32 member_distance;
    s16 *member;
    Tie *tie;

    if (group != -1) {
        nearest_distance = 9999.0f;
        member = D_0021E6F4[group];
        while (member != NULL) {
            if (member[-1] < 0 && member != D_0021E6F4[group]) {
                break;
            }
            tie = &D_00223190[*(u16 *)member & 0x7FFF];
            if (tie == NULL) {
                break;
            }
            member_distance = distance(tie->f30, moby->f10);
            if (member_distance < nearest_distance) {
                nearest_distance = member_distance;
                nearest = *(u16 *)member & 0x7FFF;
            }
            member++;
        }
    }
    return nearest;
}
