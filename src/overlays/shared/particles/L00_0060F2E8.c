/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    s32 pad00;
    Moby *moby;
    s32 time;
} Glow;

typedef struct {
    u8 pad00[2];
    u8 texture;
    u8 pad03;
    u8 colour[4];
    u8 angle;
    u8 pad09;
    s16 life;
    f32 size;
    vu0_q position;
    Glow glow;
} Particle;

f32 D_0021ED0C = 140000.0f;
u32 D_0021ED10 = 0x20FFFF20;
f32 D_0021ED14 = 0.0f;
u8 D_0021ED18 = 1;
extern vu0_q camera_position[];
extern u8 *D_00276748[];
extern void particle_free(Particle *);

/* Runs a glow that hangs on a moby: it is held a set distance from the moby's middle, away from the camera, turns a
 * little each frame and runs through 16 textures in 31 frames, over and over. */
void func_L00_0060F2E8(Particle *particle) {
    Glow *glow = &particle->glow;
    vu0_q away;

    *(u32 *)particle->colour = D_0021ED10;
    particle->size = D_0021ED0C;
    particle->angle += D_0021ED18;
    away = vu0_sub_xyz(glow->moby->position, camera_position[0]);
    away = vu0_resize_own(away, D_0021ED14);
    particle->position = vu0_add_xyz(glow->moby->position, away);
    particle->texture = D_00276748[27][glow->time / 2];
    if (++glow->time >= 31) {
        glow->time = 0;
    }
    if (particle->life == 0) {
        particle_free(particle);
    }
}
