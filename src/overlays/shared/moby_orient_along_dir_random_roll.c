/* cflags: -mvu0-use-vf0-vf3 */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q basis[3];
} Moby;

extern void vector_random_speed(vu0_q *, f32, f32);

/* Turns an object along a direction, with a random roll. */
void moby_orient_along_dir_random_roll(Moby *moby, vu0_q dir) {
    vu0_q roll;
    vu0_q side;
    vu0_q *basis;

    vector_random_speed(&roll, 1.0f, 1.0f);
    basis = moby->basis;
    side = vu0_cross_xyz(roll, dir, roll);
    basis[0] = side;
    basis[1] = vu0_cross_xyz(dir, side, dir);
    basis[2] = dir;
}
