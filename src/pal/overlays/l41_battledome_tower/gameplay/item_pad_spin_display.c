/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 base_scale;
} MobyClass;

typedef struct {
    vu0_q f0;
    vu0_q position;
    u8 pad20[4];
    MobyClass *shape;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xBC - 0x74];
    s16 type;
    u8 padBE[0xF0 - 0xBE];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby;

typedef struct {
    s32 f0;
    u8 pad4[0x18 - 4];
    Moby *child;
    Moby *second;
    u8 pad20[0x76 - 0x20];
    s16 f76;
    u8 pad78[0x84 - 0x78];
    f32 grow_factor;
} ItemPadVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    ItemPadVars *vars;
} Owner;

extern s32 pickup_class_keeps_angle(s32);
extern f32 angle_add_pal(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern void moby_update_bounds(Moby *);
extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);

/* Keeps the object it carries above it, spinning, and grown or shrunk by its state; a second object turns with it. */
void item_pad_spin_display(Owner *owner) {
    ItemPadVars *vars = owner->vars;
    Moby *child = vars->child;
    vu0_q offset;

    if (child == NULL) {
        return;
    }
    if (!pickup_class_keeps_angle(child->type)) {
        child->fF0 = angle_add_pal(child->fF0, -0.069813177f);
    } else {
        child->fF8 = angle_add_pal(child->fF8, -0.069813177f);
    }
    if (vars->f0 == 4 && vars->f76 < 50) {
        owner->f67 = 1;
    }
    if (owner->f67 == 1) {
        math_approach(&vars->grow_factor, 0.0f, 0.120000005f);
    } else if (vars->grow_factor < 1.0f) {
        math_approach(&vars->grow_factor, 1.0f, 0.120000005f);
    }
    child->scale = child->shape->base_scale * 1.2f * vars->grow_factor;
    offset = vu0_scale_xyz(vu0_scale_xyz(child->f0, vu0_const_x(0x3F800000)), vu0_const_x(0x3A800000));
    child->position = vu0_add_xyz(child->position, vu0_sub_xyz(owner->position, offset));
    child->position = vu0_add_z(child->position, vu0_float_x(vec_w(offset) * 0.0009765625f));
    child->position = vu0_add_z(child->position, vu0_const_x(0x3ECCCCCD));
    moby_update_bounds(child);
    if (child->type == 0x2106) {
        moby_attach_to_joint(child, vars->second, 1, 0);
        vars->second->fF0 = child->fF0;
        moby_update_bounds(vars->second);
    }
}
