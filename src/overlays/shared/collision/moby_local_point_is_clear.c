/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[4];
} Moby;

extern vu0_q D_00221540;
vu0_q *D_00221550 = &D_00221540;
extern void *local_hero_get(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

static __inline__ vu0_q up_of(const vu0_q *m) {
    return m[2];
}

/* Whether nothing stands in the way at a point given in the object's own frame. */
s32 moby_local_point_is_clear(Moby *moby, vu0_q offset) {
    vu0_q from, to;
    vu0_q tenth_scale = vu0_const_x(0x3DCCCCCD);
    vu0_q place = vu0_add_xyz(vu0_turn(vu0_scale_xyz(offset, vu0_const_x(0x3A800000)), moby->basis), moby->position);

    from = vu0_add_xyz(vu0_add_xyz(place, *D_00221550), vu0_scale_xyz(vu0_scale_xyz(up_of(moby->basis), tenth_scale), vu0_const_x(0x40A00000)));
    to = vu0_sub_xyz(vu0_sub_xyz(place, *D_00221550), vu0_scale_xyz(up_of(moby->basis), tenth_scale));
    return coll_test_line(&from, &to, 2, local_hero_get(0), 0) == 0;
}
