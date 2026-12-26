/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 time_left;
    s32 f4;
    f32 angle_step;
    f32 angle;
    s32 max_alpha;
} SpinFadeVars;

typedef struct {
    u8 pad00[3];
    u8 render;
    u32 color;
    s8 rotation;
    u8 pad09[0x17];
    SpinFadeVars f20;
} SpinFadeParticle;

s32 particle_spin_fade_duration = 0;
extern s32 timer_tick(SpinFadeVars *);
extern void particle_free(SpinFadeParticle *);
extern f32 angle_add(f32, f32);

/* Turns a particle's sprite at a steady rate, fades its alpha in over the first quarter of its
   duration and out over the last, and frees it when the timer ends. */
void particle_update_spinning_fade(SpinFadeParticle *particle)
{
    SpinFadeVars *vars = &particle->f20;
    f32 angle;
    s32 time_left;
    s32 duration;
    u32 alpha;

    if (timer_tick(vars)) {
        particle_free(particle);
        return;
    }

    angle = angle_add(vars->angle, vars->angle_step);
    vars->angle = angle;
    time_left = vars->time_left;
    particle->rotation = (s32)((angle * 128.0f) / 3.1415927f) - 0x80;
    duration = particle_spin_fade_duration;

    {
        s32 a;
        if (time_left > (duration * 3) / 4) {
            a = (vars->max_alpha * (duration - time_left)) / (duration / 4);
            alpha = (u32)a << 24;
        } else if (time_left < duration / 4) {
            a = (vars->max_alpha * time_left) / (duration / 4);
            alpha = (u32)a << 24;
        } else {
            alpha = (u32)vars->max_alpha << 24;
        }
    }
    if (particle->render == 0x48) {
        particle->color = alpha + 0x004F4F4F;
    } else {
        particle->color = alpha + 0x007F7F7F;
    }
}
