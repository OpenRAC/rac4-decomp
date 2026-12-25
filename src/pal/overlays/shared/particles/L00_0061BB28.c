/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    f32 x, y, z;
    s32 color;
    u8 spin;
    u8 life;
    u8 alpha;
    u8 flags;
    f32 start_size;
    f32 end_size;
    f32 speed;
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

extern s32 timer_tick_short(s16 *);
extern s32 func_00454480(s32, s32, f32);
extern f32 func_004743C0(f32);
extern void particle_free(Particle *);
extern f32 func_004743C8(f32);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Flies along its direction, its speed, size and colour going from one value to another over its life. At the end it
 * fades out over 17 more frames at its full speed and frees itself. */
void func_L00_0061BB28(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q direction[1], way;
    vu0_q step, speed;
    f32 t, fade;

    way = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));
    direction[0] = way;
    func_004EDD90(&p->position, &p->position, 0);
    t = 1.0f - (f32)p->life / (f32)vars->life;
    if (vars->flags == 0) {
        p->color = func_00454480(0x103080, vars->color, t) | (vars->alpha << 24);
        p->size = vars->start_size + (vars->end_size - vars->start_size) * t;
        step = vu0_scale_xyz(way, vu0_float_x(vars->speed * func_004743C8(t)));
    } else {
        fade = func_004743C0(t);
        p->color = vars->color | ((s32)((f32)vars->alpha - (f32)vars->alpha * fade) << 24);
        do {
            speed = vu0_load_x(vars->speed);
            step = vu0_scale_xyz(direction[0], speed);
        } while (0);
    }
    p->position = vu0_add_xyz(step, p->position);
    p->angle = p->angle + vars->spin;
    if (timer_tick_short(&p->life) != 0) {
        if (vars->flags == 0) {
            vars->flags = 1;
            vars->life = 17;
            p->life = 17;
        } else {
            particle_free(p);
        }
    }
}
