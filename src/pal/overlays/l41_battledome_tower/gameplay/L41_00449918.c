/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Shape;

typedef struct {
    vu0_q f0;
    vu0_q position;
    u8 pad20[4];
    Shape *shape;
    u8 pad28[0x70 - 0x28];
    f32 f70;
    u8 pad74[0xBC - 0x74];
    s16 type;
    u8 padBE[0xF0 - 0xBE];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Object;

typedef struct {
    s32 f0;
    u8 pad4[0x18 - 4];
    Object *child;
    Object *second;
    u8 pad20[0x76 - 0x20];
    s16 f76;
    u8 pad78[0x84 - 0x78];
    f32 f84;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
} Owner;

extern s32 func_L41_00447588(s32);
extern f32 func_00454328(f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern void moby_update_bounds(Object *);
extern void moby_attach_to_joint(Object *, Object *, s32, s32);

/* Keeps the object it carries above it, spinning, and grown or shrunk by its state; a second object turns with it. */
void func_L41_00449918(Owner *owner) {
    Vars *vars = owner->vars;
    Object *child = vars->child;
    vu0_q offset;

    if (child == NULL) {
        return;
    }
    if (!func_L41_00447588(child->type)) {
        child->fF0 = func_00454328(child->fF0, -0.069813177f);
    } else {
        child->fF8 = func_00454328(child->fF8, -0.069813177f);
    }
    if (vars->f0 == 4 && vars->f76 < 50) {
        owner->f67 = 1;
    }
    if (owner->f67 == 1) {
        func_00476080(&vars->f84, 0.0f, 0.120000005f);
    } else if (vars->f84 < 1.0f) {
        func_00476080(&vars->f84, 1.0f, 0.120000005f);
    }
    child->f70 = child->shape->f24 * 1.2f * vars->f84;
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
