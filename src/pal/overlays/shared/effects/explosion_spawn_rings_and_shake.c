/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q eye;
    u8 pad10[0x10];
    f32 shake;
    u8 pad24[4];
    s32 frames;
    s32 elapsed;
} Camera;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern Camera mp_players_pal;
extern s32 D_L00_00222390[2];
extern u8 * particle_spawn_flat_ring(vu0_q *, s32, u32, s32, s32, vu0_q, f32, f32, f32, s32);
extern u8 * particle_spawn_shrinking_spark(vu0_q *, s32, u32, s32, s32, f32, f32, vu0_q *, s32, s32, s32, s32);

/* The distance of two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q weight, d;

    d = vu0_sub_xyz(*a, *b);
    weight = vu0_ones();
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(d), weight), saved));
}

/* Shakes the camera the more, the nearer it is. */
static __inline__ void set_shake(Camera *camera, f32 away) {
    if (away < 20.0f) {
        camera->shake = 0.4f - away * 0.02f;
    } else {
        camera->shake = 0.0f;
    }
}

/* Shakes the camera by its distance from an explosion and spawns the rings and glows around it. */
void explosion_spawn_rings_and_shake(Moby *moby) {
    vu0_q *ring;
    f32 away = distance(&mp_players_pal.eye, &moby->position);

    set_shake(&mp_players_pal, away);
    ring = (vu0_q *)D_L00_00222390;
    mp_players_pal.frames = 0x15;
    mp_players_pal.elapsed = 0;
    particle_spawn_flat_ring(&moby->position, 0x14, 0xBF804020, 2, 2, *ring, 17.5f, 0.1f, 0.0f, 1);
    particle_spawn_flat_ring(&moby->position, 0x14, 0xBF604020, 2, -2, *ring, 12.5f, 0.1f, 0.0f, 1);
    particle_spawn_flat_ring(&moby->position, 0x14, 0xC0FFFFFF, 2, 2, *ring, 8.75f, 0.1f, 0.0f, 1);
    particle_spawn_flat_ring(&moby->position, 0x14, 0xB0FFFFFF, 2, -2, *ring, 6.25f, 0.1f, 0.0f, 1);
    particle_spawn_shrinking_spark(&moby->position, 0x14, 0x46787878, 2, 2, 2.6999998f, 2.1f, ring, 0, 2, 6, 1);
    particle_spawn_shrinking_spark(&moby->position, 0x14, 0x46787878, 2, -1, 5.1000004f, 2.1f, ring, 1, 2, 6, 1);
    particle_spawn_shrinking_spark(&moby->position, 0x14, 0x2D787878, 2, 1, 6.0f, 4.5f, ring, 1, 2, 6, 1);
}
