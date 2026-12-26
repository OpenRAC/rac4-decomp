/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby {
    vu0_q f0;
    vu0_q position;
    u8 pad20[0x9C];
    s16 type;
    u8 padBE[0x22];
    vu0_q forward;
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby;

typedef struct {
    s32 f0;
    Moby *child;
    u8 pad8[0x18];
    Moby *second;
    f32 x, y, z;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x30];
    vu0_q forward;
} Owner;

extern s32 item_stand_is_empty_pal(Owner *);
extern f32 angle_add_pal(f32, f32);
extern void moby_update_bounds(Moby *);
extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The square of a vector's length. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q product = vu0_square(v);
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Keeps the object it carries in its place, spinning, and the second object turned with it. */
void item_stand_spin_model(Owner *owner) {
    Vars *vars = owner->vars;
    Moby *child;
    f32 *by;
    vu0_q zw, scale, step, offset, forward, own;

    if (item_stand_is_empty_pal(owner)) {
        return;
    }
    child = vars->child;
    if (child == 0) {
        return;
    }
    if (child->type != 0x1B0C) {
        child->fF0 = angle_add_pal(child->fF0, 0.041887905f);
    } else {
        child->fF8 = angle_add_pal(child->fF8, 0.041887905f);
    }
    offset = vu0_scale_xyz(vu0_scale_xyz(child->f0, vu0_const_x(0x3F800000)), vu0_const_x(0x3A800000));
    child->position = vu0_add_xyz(child->position, vu0_sub_xyz(owner->position, offset));
    forward = owner->forward;
    by = &vars->x;
    own = join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0));
    if (length2(own) > 0.0f) {
        forward = vu0_copy(own);
    }
    forward = vu0_resize_at(&forward, vec_w(offset) * 0.0009765625f);
    step = forward;
    child->position = vu0_add_xyz(child->position, step);
    moby_update_bounds(child);
    if (child->type == 0x2106 && vars->second != 0) {
        moby_attach_to_joint(child, vars->second, 1, 0);
        vars->second->fF0 = child->fF0;
        moby_update_bounds(vars->second);
    }
}
