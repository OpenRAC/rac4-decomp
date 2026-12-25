/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[4];
    u8 green;
    u8 blue;
    u8 red;
    u8 alpha;
    s16 life;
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

extern void func_004915B0(Particle *);

/* Its colour drifts down a little and its alpha rises for 25 frames and falls for the rest of its life; it spins,
 * moves by its velocity and rises faster and faster. */
void func_L00_00613670(Particle *p) {
    Vars *vars = &p->vars;
    s32 time, life;
    f32 factor, r, g, b, total;
    u8 blue, green, red, alpha;

    ++p->life;
    time = p->life;
    life = vars->life;
    if (time > life) {
        func_004915B0(p);
        return;
    }
    total = life;
    factor = (f32)time / total;
    factor = 1.0f - factor;
    g = vars->green + -0.001f * factor;
    b = vars->blue + -0.0011f * factor;
    r = vars->red + -0.00111f * factor;
    red = r;
    green = g;
    blue = b;
    if (time < 25) {
        factor = (f32)time / 25.0f;
        alpha = vars->alpha * factor;
    } else {
        factor = (f32)(time - 25) / (f32)(life - 25);
        factor = 1.0f - factor;
        alpha = vars->alpha * factor;
    }
    p->color = (alpha << 24) | (red << 16) | (blue << 8) | green;
    p->angle++;
    p->position = vu0_add_xyz(p->position, vars->velocity);
    vars->velocity = vu0_add_z(vars->velocity, vu0_const_x(0x3A3CBE63));
}
