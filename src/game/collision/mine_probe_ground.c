#include "common.h"
#include "names/game.h"

typedef int quad __attribute__((mode(TI)));
extern f32 collision_ground_height(quad position, f32 first, f32 second, s32 flags, s32 mode);

/* Calls collision_ground_height with 0.5 above, 32 below and mask 32, and returns the ground height. */
f32 mine_probe_ground(quad position)
{
    return collision_ground_height(position, 0.5f, 32.0f, 32, 0);
}
