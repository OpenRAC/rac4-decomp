/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Point;

extern f32 charge_projectile_path_lengths[];
extern Point D_003A9D08[];
f32 charge_projectile_path_length_divisor = 5.0f;

extern float sqrtf(float);

/* Fills `charge_projectile_path_lengths` with the running length of the 23-point path D_003A9D08 (xy distance, divided by `charge_projectile_path_length_divisor`) */
void charge_projectile_compute_path_lengths(void *object)
{
    s32 i;
    f32 dx;
    f32 dy;
    f32 sq;
    f32 len;
    f32 step;

    charge_projectile_path_lengths[0] = 0.0f;
    for (i = 1; i < 23; i++) {
        dx = D_003A9D08[i].x - D_003A9D08[i - 1].x;
        dy = D_003A9D08[i].y - D_003A9D08[i - 1].y;
        sq = dx * dx + dy * dy;
        len = sqrtf(sq);
        step = len / charge_projectile_path_length_divisor;
        charge_projectile_path_lengths[i] = charge_projectile_path_lengths[i - 1] + step;
    }
}
