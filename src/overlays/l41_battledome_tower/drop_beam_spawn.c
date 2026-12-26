/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

/* The square root of the x lane; the sum and the root stay on the stack. */
static __inline__ vu0_q root_x(vu0_q sum) {
    vu0_q root, saved[2];

    root = vu0_sqrt(sum, saved);
    return root;
}

typedef struct {
    s32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    s32 pad18[2];
    vu0_q anchor_position;
} Vars;

typedef struct {
    char p0[0x10];
    vu0_q position;
    char p20[0x10];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_flags;
    char p36[0xAC - 0x36];
    Vars *pvars;
    char pB0[0x10];
    vu0_q fC0;
    vu0_q fD0;
    vu0_q up_direction;
    vu0_q fF0;
} Moby;

extern Moby *moby_spawn(s32, s32);
extern s32 vehicle_color_get(s32);
extern void moby_set_state(Moby *, s32, s32);
extern void drop_beam_update(Moby *);
extern s32 drop_beam_color[];

/* spawn the linked child of a moby, offset along its third axis */
Moby *drop_beam_spawn(Moby *parent) {
    Moby *child = moby_spawn(0x277E, 0x30);
    Vars *v;
    vu0_q root;
    vu0_q tmp;
    f32 len;

    if (child == 0) {
        return 0;
    }
    child->f31 = 0;
    child->f30 = 0xFF;
    child->f32 = 0x80;
    child->mode_flags |= 0x101;
    v = child->pvars;
    child->fF0 = parent->fF0;
    child->fC0 = parent->fC0;
    child->fD0 = parent->fD0;
    child->up_direction = parent->up_direction;
    tmp = vu0_add_xyz(parent->position, vu0_scale_xyz(parent->up_direction, vu0_const_x(0x3ED70A3D)));
    v->f4 = 3.4f;
    v->anchor_position = tmp;
    v->f8 = 2.75f;
    root = root_x(vu0_sum_xyz(vu0_square(parent->fC0), vu0_ones()));
    len = vu0_read_x(root);
    v->fC = v->f4 * len;
    child->position = vu0_sub_xyz(v->anchor_position, vu0_scale_xyz(vu0_scale_xyz(parent->up_direction, vu0_const_x(0x3FB47AE1)), vu0_float_x(v->fC)));
    v->f10 = drop_beam_color[0] & 0x00FFFFFF;
    v->f14 = vehicle_color_get(10) | 0xFF000000;
    moby_set_state(child, 1, -1);
    drop_beam_update(child);
    return child;
}
