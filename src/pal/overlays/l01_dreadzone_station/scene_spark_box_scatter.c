/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* A size times a factor. */
static __inline__ f32 times(f32 a, f32 b) {
    return a * b;
}

/* A number of frames, given in 60ths of a second, as PAL frames. */
static __inline__ s32 frames(s32 n, s32 full) {
    return (n * 5 + 2) / full;
}

/* Spawns 19 sparks: each at a random offset in the box of the given spread and height, around a
   position that drifts by another random step every time.  offset is read before it is set, as on
   the disc: only its w is left. */
void scene_spark_box_scatter(void *owner, vu0_q position, f32 step, f32 spread, f32 height, f32 rotation, f32 size, s32 color)
{
    vu0_q offset[1];
    s32 i;

    for (i = 0; i < 19; i++) {
        f32 r;
        f32 x;
        f32 y;
        f32 z;

        r = rand_range_pal(-spread, spread);
        offset[0] = vu0_set_x(offset[0], vu0_float_x(r));
        r = rand_range_pal(-spread, spread);
        offset[0] = vu0_set_y(offset[0], vu0_float_x(r));
        offset[0] = vu0_set_z(offset[0], vu0_float_x(height));
        x = rand_range_pal(step, -step);
        y = rand_range_pal(step, -step);
        z = rand_range_pal(step, -step);
        position = vu0_add_xyz(position, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        func_L00_0061AB40(&position, offset, frames(color + rand_int_pal(0, 0x14), 6), 0x20202020, 0, 0x30, 0, times(size, 210000.0f),
                          times(size, 210000.0f), rotation, 0xE);
    }
}
