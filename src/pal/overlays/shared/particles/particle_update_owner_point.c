/* cflags: -mvu0-use-vf0-vf2 */
#include "pal/effect_bounds.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range_signed(f32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);

typedef struct {
    u8 pad00[0x150];
    vu0_q point1, point3;
    u8 pad170[0x270 - 0x170];
    vu0_q point2;
} AttachmentPoints;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    AttachmentPoints *points;
} AttachmentOwner;

typedef struct {
    vu0_q velocity;
    f32 scale;
    s16 factor;
    s16 mode;
    u32 color;
    AttachmentOwner *owner;
} OwnerPointVars;

typedef struct {
    u8 pad00[4];
    u32 color;
    u8 phase;
    u8 pad09;
    s16 life;
    u8 pad0C[4];
    vu0_q position;
    OwnerPointVars motion;
} Effect;

/* Keeps a particle at one of its owner's points (mode 1 to 4) or moves it by its velocity, steps
   its phase by a random amount, sets alpha from the life left and frees it when outside the
   bounds or out of time. */
void particle_update_owner_point(Effect *particle) {
    OwnerPointVars *vars;
    vu0_q delta;
    s32 phase;
    s16 mode, time, factor;
    f32 scale;
    u32 color;

    vars = &particle->motion;
    if ((u8)effect_outside_bounds(particle->position))
        goto remove;

    mode = vars->mode;
    if (mode == 1) {
        particle->position = vars->owner->points->point1;
    } else if (mode == 3) {
        particle->position = vars->owner->points->point3;
    } else if (mode == 2) {
        particle->position = vars->owner->points->point2;
    } else if (mode == 4) {
        /* Follow the owner with a vertical offset of 0.2. */
        particle->position = vars->owner->position;
        particle->position = vu0_add_z(particle->position, vu0_scalar(0x3E4CCCCD));
    } else {
        delta = vars->velocity;
        particle->position = vu0_add_xyz(particle->position, delta);
    }
    if ((u8)effect_outside_bounds(particle->position))
        goto remove;

    phase = particle->phase;
    phase += (s32)rand_range_signed(0.0f, 64.0f);
    if (phase >= 256)
        phase -= 255;
    particle->phase = phase;
    if (timer_tick_short(&particle->life)) {
    remove:
        particle_free(particle);
        return;
    }
    time = particle->life;
    scale = vars->scale;
    factor = vars->factor;
    color = vars->color;
    particle->color = ((u32)(s32)((f32)time * scale * (f32)factor) << 24) | color;
}
