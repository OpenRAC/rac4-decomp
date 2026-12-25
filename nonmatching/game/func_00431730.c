/* Not matching yet: SIZE ours 612 / disc 628 (tools/try_func.py func_00431730 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xE0];
    vu0_q up;
} FlareJoint;

typedef struct {
    u8 pad00[0x5C0];
    vu0_q f5C0;
    u8 pad5D0[0x2660 - 0x5D0];
    u8 f2660;
    u8 pad2661[0x2EF0 - 0x2661];
    FlareJoint *f2EF0;
} FlareOwner;

typedef struct {
    u8 pad00[0x88];
    FlareOwner *owner;
    u8 pad8C[0x98 - 0x8C];
    s16 light;
    s16 timer;
} FlareVars;

typedef struct {
    u8 pad00[0x54];
    u8 state;
    u8 pad55[0xAC - 0x55];
    FlareVars *vars;
    u8 padB0[0xD0 - 0xB0];
    vu0_q fD0;
} FlareMoby;

typedef struct {
    vu0_q color;
    vu0_q pos;
} FlareLight;

extern FlareLight D_0023F880[];
extern void func_0046C978(void *, s32, vu0_q *);
extern s32 func_00461130(const void *position, f32 x, f32 y, f32 z, f32 w, f32 size);
extern void func_00461240(s32);
extern s32 func_00453508(s16 *);

/* Keeps the flare's light at its owner while the timer runs, fading it in the last frames, and frees the light afterwards. */
void func_00431730(FlareMoby *self)
{
    FlareVars *vars = self->vars;
    vu0_q pos;
    vu0_q offset;
    f32 amount;
    f32 unit;
    f32 red;
    f32 green;
    f32 blue;

    if (vars->owner == 0) {
        return;
    }
    if (self->state != 2 && vars->timer > 0) {
        if (vars->timer >= 13) {
            amount = 15 - vars->timer;
            unit = 0.33333334f;
            red = amount * unit;
            green = amount * 0.5f * unit;
            blue = amount * 0.8f * unit;
        } else {
            amount = vars->timer;
            unit = 0.083333336f;
            red = amount * unit;
            green = amount * 0.5f * unit;
            blue = amount * 0.8f * unit;
        }
        if (vars->owner->f2660) {
            offset = self->fD0;
            offset = vu0_scale_lit(offset, -1.0f);
            func_0046C978(self, 0, &pos);
        } else {
            offset = vars->owner->f5C0;
            func_0046C978(self, 0, &pos);
        }
        pos = vu0_add_xyz(pos, offset);
        pos = vu0_add_xyz(pos, vu0_scale_lit(vars->owner->f2EF0->up, 0.3f));
        if (vars->light == -1) {
            vars->light = func_00461130(&pos, 8.0f, 0.0f, red, blue, green);
        } else {
            vu0_q color = vu0_pack(vu0_pair_floats(red, blue), vu0_z_float(green));
            FlareLight *light = &D_0023F880[vars->light];
            vu0_q at = pos;
            light->pos = at;
            at = vu0_set_w(at, vu0_w_const(0x4100));
            light->pos = at;
            light->color = vu0_set_xyz(light->color, color);
        }
        func_00453508(&vars->timer);
    } else if (vars->light != -1) {
        func_00461240(vars->light);
        vars->light = -1;
        vars->timer = 0;
    }
    if (self->state == 2) {
        if (vars->light != -1) {
            func_00461240(vars->light);
        }
        vars->light = -1;
        vars->timer = 0;
    }
}
