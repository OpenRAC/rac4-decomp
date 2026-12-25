/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

extern u8 *func_004932F0(vu0_q *position, s32 type, f32 start, f32 end, u32 color,
                         s32 mode, s32 side, vu0_q direction, f32 rotation, s32 count);

extern s32 D_002239D0;
extern f32 rand_range(f32 low, f32 high);
extern s32 rand_below(s32 a0);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern vu0_q func_L00_005EC1D0(f32, f32);

/* Spawns count pairs of func_004932F0 effects from a randomly jittered position. */
void func_L01_0045FF78(vu0_q *pos, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        f32 size = rand_range(0.1f, 2.0f);
        s32 side = rand_below(2);
        f32 b;
        f32 c;
        vu0_q dir;
        vu0_q offset;

        if (side == 0) {
            side--;
        }
        b = rand_angle();
        c = rand_range(0.34906584f, 1.5358897f);
        dir = vector_from_angles(&D_002239D0, rand_range(0.05f, 0.1f), b, c);
        offset = func_L00_005EC1D0(0.0f, 0.15f);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(*pos) : "0"(*pos), "j"(offset));
        func_004932F0(pos, 0x1E, size * 0.1f, size, 0x7F204080, 0, side, dir, 0.003f, 0);
        func_004932F0(pos, 0x1E, size * 0.07f, size * 0.7f, 0x7F304080, 1, -side, dir, 0.003f, 0);
    }
}
