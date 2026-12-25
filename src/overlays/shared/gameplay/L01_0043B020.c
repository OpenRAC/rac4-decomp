/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x3E0];
    vu0_q target;
    u8 pad3F0[0x4D0 - 0x3F0];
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

extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_jump_sync_anim(Moby *, f32, f32, f32);
extern void func_L01_005AC168(Moby *, vu0_q, f32);

/* Sets the z of a point. */
static __inline__ void setHeight(vu0_q *point, f32 z) {
    *point = vu0_set_z(*point, vu0_float_x(z));
}

/* Handler of the jump state: the jump starts towards a point 1.7 units beyond the ledge, dropped to the ground. */
s32 func_L01_0043B020(Moby *moby, s32 event) {
    Vars *vars = moby->vars;

    switch (event) {
    case 0: {
        vu0_q position = moby->position;
        vu0_q direction = vu0_set_zw(vu0_sub_xyz(vars->target, position), pcpyld_asm(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0)));
        vu0_q point = vars->point;
        vu0_q step;
        f32 height;

        height = (vec_z(point) + 1.0f) - vec_z(position);
        step = vu0_resize_copy_xy(direction, 1.7f);
        point = vu0_add_xyz(point, step);
        setHeight(&point, collision_ground_height(point, 0, 0, 1.0f, 32.0f));
        func_L01_005AC168(moby, point, height);
        break;
    }
    case 1:
        moby_jump_sync_anim(moby, 7.0f, 19.0f, 31.0f);
        break;
    case 4:
        moby_set_state(moby, moby->nextState, -1);
        break;
    }
    return 1;
}
