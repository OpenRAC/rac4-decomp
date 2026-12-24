/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xA0];
    vu0_q fC0[4];
} Moby;

extern vu0_q D_00221540;
vu0_q *D_00221550 = &D_00221540;
extern void *func_00510BE8(s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

static __inline__ vu0_q up_of(const vu0_q *m) {
    return m[2];
}

/* Whether nothing stands in the way at a point given in the object's own frame. */
s32 func_L01_00440B80(Moby *moby, vu0_q offset) {
    vu0_q from, to;
    vu0_q tenth = vu0_const_x(0x3DCCCCCD);
    vu0_q place = vu0_add_xyz(vu0_turn(vu0_scale_xyz(offset, vu0_const_x(0x3A800000)), moby->fC0), moby->f10);

    from = vu0_add_xyz(vu0_add_xyz(place, *D_00221550), vu0_scale_xyz(vu0_scale_xyz(up_of(moby->fC0), tenth), vu0_const_x(0x40A00000)));
    to = vu0_sub_xyz(vu0_sub_xyz(place, *D_00221550), vu0_scale_xyz(up_of(moby->fC0), tenth));
    return func_00441088(&from, &to, 2, func_00510BE8(0), 0) == 0;
}
