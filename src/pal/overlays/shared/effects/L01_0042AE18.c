/* cflags: -mvu0-use-vf0-vf2 */
#include "pal/particle_pool.h"
#include "names/pal/game.h"

extern s32 D_00223220;
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern u8 *func_00493A18(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_L00_005EEBD0(f32, f32);

typedef struct {
    u8 pad00[0x2CD0];
    vu0_q position;
} Target;

/* Throws 15 particles from the origin, spread around the heading toward the position at +0x2CD0
   of the target. */
void func_L01_0042AE18(const vu0_q *origin, const Target *target)
{
    vu0_q pos, velocity;
    vu0_q delta = vu0_sub_xyz(target->position, *origin);
    f32 heading = func_00454208(vec_x(delta), vec_y(delta));
    s32 i;

    for (i = 0; i < 15; i++) {
        f32 speed = rand_range(0.5f, 1.0f);
        s32 spin = (s32)rand_range_signed(1.0f, 2.0f);
        f32 pitch, yaw, size;
        vu0_q offset;

        /* Keep both size draws. Only the second size is passed to the emitter. */
        size = rand_range(0.05f, 0.2f) * 210000.0f;
        pitch = rand_range(0.0f, 1.39626336f);
        yaw = func_00454328(heading, rand_range_signed(0.0f, 1.39626336f));
        velocity = func_004FF8C0(&D_00223220, speed * 0.0200000014f, yaw, pitch);

        offset = func_L00_005EEBD0(0.0f, 0.1f);
        pos = vu0_add_xyz(*origin, offset);
        size = rand_range(0.05f, 0.2f) * 210000.0f;
        func_00493A18(&pos, &velocity, 25, 127, 0x7F7F7F, spin, size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
