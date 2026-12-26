/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q goal;
    u8 padF0[0xC];
    f32 speed;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
} Moby;

extern f32 math_approach(f32 *, f32, f32);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved);
    return vu0_read_x(root);
}

/* Moves the object towards its goal; the speed follows the root of the distance and never passes it. */
void moby_approach_goal(Moby *moby) {
    Vars *pvars = moby->pvars;
    vu0_q step;
    f32 target_speed = sqrt_asm(distance(moby->position, pvars->goal) * 80.0f) * 0.020000001f;

    math_approach(&pvars->speed, target_speed, 0.016f);
    pvars->speed = target_speed < pvars->speed ? target_speed : pvars->speed;
    step = vu0_resize_copy(vu0_sub_xyz(pvars->goal, moby->position), pvars->speed);
    moby->position = vu0_add_xyz(moby->position, step);
}
