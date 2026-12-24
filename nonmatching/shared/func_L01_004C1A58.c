/* Not matching yet: BYTES 3/396 (tools/try_func.py func_L01_004C1A58 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x3E0];
    vu0_q target;
    u8 pad3F0[0x4F0 - 0x3F0];
    vu0_q point;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x68 - 0x20];
    u8 nextState;
    u8 pad69[0xAC - 0x69];
    Vars *vars;
} Moby;

extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_L01_005ABDE8(Moby *, f32, f32, f32);
extern void func_L01_005AC168(Moby *, vu0_q, f32);

static __inline__ void setHeight(vu0_q *point, f32 z) {
    *point = vu0_set_z(*point, vu0_float_x(z));
}

/* Handler of the jump state: the jump starts towards a point 1.7 units beyond the ledge, dropped to the ground. */
s32 func_L01_004C1A58(Moby *moby, s32 event) {
    Vars *vars = moby->vars;

    switch (event) {
    case 0: {
        vu0_q position = moby->position;
        vu0_q point = vars->point;
        vu0_q dir;
        vu0_q step;
        f32 height;

        dir = vu0_set_zw(vu0_sub_xyz(vars->target, position),
                         pcpyld_asm(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0)));
        height = (vec_z(point) + 1.0f) - vec_z(position);
        step = vu0_resize_copy_xy(dir, 1.7f);
        point = vu0_add_xyz(point, step);
        setHeight(&point, func_00473FE8(point, 0, 0, 1.0f, 32.0f));
        func_L01_005AC168(moby, point, height);
        break;
    }
    case 1:
        func_L01_005ABDE8(moby, 10.0f, 20.0f, 32.0f);
        break;
    case 4:
        func_00473A88(moby, moby->nextState, -1);
        break;
    }
    return 1;
}
