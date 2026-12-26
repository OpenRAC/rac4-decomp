/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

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

        r = rand_range(-spread, spread);
        offset[0] = vu0_set_x(offset[0], vu0_float_x(r));
        r = rand_range(-spread, spread);
        offset[0] = vu0_set_y(offset[0], vu0_float_x(r));
        offset[0] = vu0_set_z(offset[0], vu0_float_x(height));
        x = rand_range(step, -step);
        y = rand_range(step, -step);
        z = rand_range(step, -step);
        position = vu0_add_xyz(position, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        particle_type_61_spawn(&position, offset, color + rand_int(0, 0x14), 0x20202020, 0, 0x30, 0, size * 210000.0f,
                          size * 210000.0f, rotation, 0xE);
    }
}
