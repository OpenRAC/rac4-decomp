/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 rand_range(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern void func_00423218(void *moby, vu0_q *position, s32 life, s32 count, s32 colour, vu0_q *direction,
                          f32 speed, f32 start_size, f32 end_size, f32 gravity, f32 speed_spread);

/* Jitters a start position around a point (upward, or along the direction in the other gravity
   mode) and spawns explosion sprites there. */
void func_004234F8(u8 *moby, vu0_q *centre, s32 life, s32 count, s32 colour, vu0_q *direction, f32 speed,
                   f32 start_size, f32 end_size, f32 jitter, f32 height, f32 gravity, f32 speed_spread) {
    vu0_q position;
    u8 *vars;
    position = 0;
    vars = *(u8 **)(moby + 0xAC);
    if (vars[0xBE] == 0) {
        f32 x = rand_range(-jitter, jitter);
        f32 y = rand_range(-jitter, jitter);
        f32 z = rand_range(0.0f, height);
        position = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        if (*(u32 *)(vars + 0xB4) & 0x80) {
            vu0_q k = vu0_const_x(0x3E866666);
            __asm__("vmulx.y %0, %0, %1x" : "+j"(position) : "j"(k));
        }
    } else {
        f32 distance;
        vu0_q offset;
        func_00472798(&position, -jitter, jitter);
        distance = rand_range(0.0f, height);
        offset = *direction;
        position = vu0_add_xyz(vu0_scale_xyz(offset, vu0_float_x(distance)), position);
    }
    position = vu0_add_xyz(position, *centre);
    func_00423218(moby, &position, life, count, colour, direction, speed, start_size, end_size, gravity, speed_spread);
}
