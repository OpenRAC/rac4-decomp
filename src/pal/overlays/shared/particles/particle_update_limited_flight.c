/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x, y, z;
    s32 color;
    u8 spin;
    u8 life;
    u8 alpha;
    u8 flags;
    u8 reach;
    u8 start_speed;
    u8 end_speed;
    u8 travelled;
    f32 start_size;
    f32 end_size;
} Vars;

typedef struct {
    u8 type;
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
extern u32 color_mix_pal(s32, s32, f32);
extern f32 math_square_pal(f32);
extern void particle_free(Particle *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Flies along its direction, its speed, size and colour going from one value to another, until it has gone its reach;
 * then spins in place. At the end of its life it fades out over 20 more frames and frees itself. */
void particle_update_limited_flight(Particle *particle) {
    Vars *vars = &particle->vars;
    vu0_q direction;
    vu0_q step;
    f32 start, end, reach, travelled;
    f32 t, fade, speed;

    direction = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));
    start = (f32)vars->start_speed * 0.0078125f;
    end = (f32)vars->end_speed * 0.0078125f;
    reach = (f32)vars->reach * 0.0078125f;
    travelled = (f32)vars->travelled * 0.0078125f;
    platform_carry_point(&particle->position, &particle->position, 0);
    t = 1.0f - (f32)particle->life / (f32)vars->life;
    if ((vars->flags & 1) == 0) {
        particle->color = color_mix_pal(0x103080, vars->color, t) | (vars->alpha << 24);
        speed = start + (end - start) * t;
        particle->size = vars->start_size + (vars->end_size - vars->start_size) * t;
    } else {
        fade = math_square_pal(t);
        speed = end;
        particle->color = vars->color | ((s32)((f32)vars->alpha - (f32)vars->alpha * fade) << 24);
    }
    if ((vars->flags & 2) == 0) {
        step = vu0_scale_xyz(direction, vu0_float_x(speed)); particle->position = vu0_add_xyz(particle->position, step);
        travelled = travelled + speed;
        if (travelled <= reach) {
            vars->travelled = (s32)(travelled * 128.0f);
        } else {
            vars->flags = vars->flags | 2;
            step = vu0_scale_xyz(direction, vu0_float_x(reach - travelled));
            particle->position = vu0_add_xyz(step, particle->position);
        }
    }
    particle->angle = particle->angle + vars->spin;
    if (timer_tick_short(&particle->life) != 0) {
        if ((vars->flags & 1) == 0) {
            vars->flags = vars->flags | 1;
            vars->life = 17;
            particle->life = 17;
        } else {
            particle_free(particle);
        }
    }
}
