/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

/* What a particle that may ride on a moby keeps behind its place: where it is from the moby, how fast it moves. */
typedef struct {
    f32 x, y, z, w;
    f32 velocity_x, velocity_y, velocity_z;
    u8 *moby;
} RideVars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    vu0_q pos;
    RideVars ride;
} Particle;

extern void particle_free(Particle *);
extern s32 color_mix(s32, s32, f32);
extern s32 timer_tick_short(s16 *);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

/* Adds a step to a place. A macro: the two uses below stay two pieces of code. */
#define ADD_STEP(place, step) __asm__("vadd.xyz %0, %0, %1" : "+j"(place) : "j"(step))

/* Moves a particle by its speed, with the moby it rides on if it has one, and fades it out; one whose time is up is
 * released. */
void particle_update_ride_moby(Particle *particle) {
    RideVars *vars = &particle->ride;

    if (vars->moby != 0) {
        f32 *speed = &vars->velocity_x;
        vu0_q offset = *(vu0_q *)vars;
        vu0_q pos;

        ADD_STEP(offset, join(vu0_load_pair(speed[0], speed[1]), vu0_load_pair(speed[2], 0)));
        *(vu0_q *)vars = offset;
        pos = *(vu0_q *)(vars->moby + 0x10);
        ADD_STEP(pos, offset);
        particle->pos = pos;
    } else {
        f32 *speed = &vars->velocity_x;
        vu0_q pos = particle->pos;

        ADD_STEP(pos, join(vu0_load_pair(speed[0], speed[1]), vu0_load_pair(speed[2], 0)));
        particle->pos = pos;
    }
    if (timer_tick_short(&particle->life) != 0) {
        particle_free(particle);
        return;
    }
    if (vars->moby != 0) {
        particle->color = color_mix(particle->color & 0xFFFFFF, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    } else {
        particle->color = color_mix(0, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    }
}
