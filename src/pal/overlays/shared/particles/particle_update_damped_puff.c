/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "ee_color.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef struct {
    vu0_q velocity;
    s32 alpha, color, duration;
} DampedVars;
typedef struct {
    u32 pad, color;
    u8 frame, gap;
    s16 remaining;
    f32 angle;
    vu0_q pos;
    DampedVars motion;
} Particle;
extern u32 color_mix_pal(u32, u32, f32);
extern f32 rand_range(f32, f32);
/* The US symbol without the suffix is a different routine, mapped to PAL 0x004EFE10. */
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern void hero_turn_joint_vector(s32, s32, void *);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Moves a particle with a velocity damped by 0.99, turns and animates it, fades its alpha and
   color with the time left and frees it when the timer ends. */
void particle_update_damped_puff(Particle *particle) {
    DampedVars *vars = &particle->motion;
    f32 fraction = (f32)particle->remaining / vars->duration;
    s32 alpha = (s32)(vars->alpha * fraction);
    u32 color = color_mix_pal(0, vars->color, fraction * 0.5f);
    particle->frame++;
    particle->angle += rand_range(0.004f, 0.012f) * 210000.0f;
    particle->pos = vu0_add_xyz(particle->pos, particle->motion.velocity);
    /* Apply 0.99 damping before transforming both vectors. */
    particle->motion.velocity = vu0_scale_xyz(particle->motion.velocity, vu0_scalar(0x3F7D70A4));
    platform_carry_point(&particle->pos, &particle->pos, 0);
    hero_turn_joint_vector((s32)&vars->velocity, (s32)&vars->velocity, NULL);
    particle->color = color | ee_alpha(alpha);
    if (timer_tick_short(&particle->remaining))
        particle_free(particle);
}
