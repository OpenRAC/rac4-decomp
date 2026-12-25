/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* What a particle that may ride on a moby keeps behind its place: where it is from the moby, how fast it moves. */
typedef struct {
    f32 x, y, z, w;
    f32 dx, dy, dz;
    u8 *moby;
} Ride;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    vu0_q pos;
    Ride ride;
} Particle;

extern void func_00490AC8(Particle *);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00453508(s16 *);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

/* Adds a step to a place. A macro: the two uses below stay two pieces of code. */
#define ADD_STEP(place, step) __asm__("vadd.xyz %0, %0, %1" : "+j"(place) : "j"(step))

/* Moves a particle by its speed, with the moby it rides on if it has one, and fades it out; one whose time is up is
 * released. */
void func_L00_00614C20(Particle *particle) {
    Ride *ride = &particle->ride;

    if (ride->moby != 0) {
        f32 *speed = &ride->dx;
        vu0_q offset = *(vu0_q *)ride;
        vu0_q pos;

        ADD_STEP(offset, join(vu0_load_pair(speed[0], speed[1]), vu0_load_pair(speed[2], 0)));
        *(vu0_q *)ride = offset;
        pos = *(vu0_q *)(ride->moby + 0x10);
        ADD_STEP(pos, offset);
        particle->pos = pos;
    } else {
        f32 *speed = &ride->dx;
        vu0_q pos = particle->pos;

        ADD_STEP(pos, join(vu0_load_pair(speed[0], speed[1]), vu0_load_pair(speed[2], 0)));
        particle->pos = pos;
    }
    if (func_00453508(&particle->life) != 0) {
        func_00490AC8(particle);
        return;
    }
    if (ride->moby != 0) {
        particle->color = func_00453C68(particle->color & 0xFFFFFF, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    } else {
        particle->color = func_00453C68(0, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    }
}
