/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

extern u8 *D_00222140;
extern s32 func_L00_0059FC78(vu0_q, u8 *, f32);

/* Tells whether a length is below a limit. */
static inline s32 closer(f32 length, f32 limit)
{
    return length < limit;
}

/* The length on the ground. */
static __inline__ f32 length(vu0_q v)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Returns the camera collision volume that holds the point, or 0 when none does. */
u8 *func_L00_0059FB08(vu0_q point, f32 radius)
{
    vu0_q offset;
    f32 volume_radius;
    s32 cell_x;
    s32 cell_y;
    u8 *grid;
    u8 *cell;
    u8 *volume;
    s32 i;
    u8 hit;

    cell_x = (s32)(vec_x(point) * 0.0625f);
    cell_y = (s32)(vec_y(point) * 0.0625f);
    if (cell_x >= 0 && cell_y >= 0 && cell_x <= 64 && cell_y <= 64) {
        grid = D_00222140;
        cell = (u8 *)*(s32 *)(grid + (cell_y * 64 + cell_x) * 4);
        if (cell == 0) {
            return 0;
        }
        cell += (s32)grid;
        for (i = 0; i < *(s32 *)cell; i++) {
            volume = cell + 0x10 + i * 0x30;
            offset = *(vu0_q *)volume;
            volume_radius = vec_w(offset);
            offset = vu0_sub_xyz(offset, point);
            offset = vu0_set_w(offset, vu0_unit_r());
            hit = closer(length(offset), volume_radius + radius);
            if (hit) {
                if (func_L00_0059FC78(point, volume, radius) != 0) {
                    return volume;
                }
            }
        }
    }
    return 0;
}
