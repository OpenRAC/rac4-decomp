/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    f32 rate;
    s32 to;
    s32 from;
    u8 spin;
} Motion;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;

extern s32 color_mix(s32, s32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Spins, moves by the velocity, fades its colour in and out over the life and frees itself at the end. */
void particle_update_spin_color_fade(Particle *p) {
    Motion *motion = &p->motion;

    p->angle += motion->spin;
    p->position = vu0_add_xyz(p->position, p->motion.velocity);
    p->color = color_mix(motion->from, motion->to, fabs_asm((f32)p->life * motion->rate - 1.0f));
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    }
}
