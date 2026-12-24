/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u32 color;
    s32 age;
    s16 spin_rate;
    f32 growth;
    vu0_q drift;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern u8 *D_00270974[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);

/* Spawns a puff of smoke somewhere near position: it turns one way or the other, grows at a random rate and drifts
 * along drift. */
Particle *func_00492368(vu0_q *position, s32 spin_rate, vu0_q *drift, u32 color, f32 spread, f32 slowest,
                        f32 fastest, f32 size, s32 fade_start) {
    Particle *p = func_00490968(0x17);

    if (p != 0) {
        Vars *vars;
        f32 x, y, z;

        p->position = *position;
        p->blend = 0;
        p->kind = 0x74;
        p->render = 0x48;
        p->color = color | 0x20000000;
        vars = &p->vars;
        p->size = size;
        p->angle = 0;
        p->texture = *D_00270974[0];
        x = func_00472630(0.0f, spread);
        y = func_00472630(0.0f, spread);
        z = func_00472630(0.0f, spread);
        p->position = vu0_add_xyz(p->position, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        p->position = vu0_set_w(p->position, vu0_w_float(fade_start));
        p->life = 10;
        vars->age = 0;
        vars->color = color;
        if (func_00472560(2)) {
            vars->spin_rate = spin_rate;
        } else {
            vars->spin_rate = -spin_rate;
        }
        vars->growth = func_004725D8(slowest, fastest);
        vars->drift = *drift;
        vars->drift = vu0_set_w(vars->drift, vu0_w_bits(0x41F00000));
    }
    return p;
}
