/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q start;
    vu0_q speed;
    u8 pad30[0x20];
    vu0_q end;
    vu0_q direction;
} Shot;

extern s32 rand_below(s32);
extern s32 particle_spawn_flat_ring(vu0_q *, f32, s32, f32, u32, s32, s32, vu0_q, f32, s32);
s32 drone_beam_flash_color = 0xff2040ff;

/* Starts a shot between two points, with a flash at both ends. */
void drone_beam_start(void *unused, Shot *shot, vu0_q start, vu0_q end, vu0_q direction, f32 speed, f32 size) {
    vu0_q none = vu0_zero_held();

    shot->start = start;
    shot->end = end;
    particle_spawn_flat_ring(&start, size, 2, size, drone_beam_flash_color, 0, rand_below(5), none, 0.0f, 0);
    particle_spawn_flat_ring(&end, size, 2, size, drone_beam_flash_color, 0, rand_below(5), none, 0.0f, 0);
    shot->direction = shot->speed = vu0_scale_xyz(direction, vu0_float_x(speed));
}
