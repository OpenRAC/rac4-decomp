/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "pal/effect_00493E80.h"

extern s32 D_00223220;
extern f32 func_00472EB8(f32 low, f32 high);
extern s32 func_00472E40(s32 limit);
extern f32 func_00472F70(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern vu0_q func_L00_005EEBD0(f32, f32);

/* Spawn eight pairs at jittered positions, keeping the input W lane. */
void func_L41_004179E0(const vu0_q *origin, u32 color)
{
    s32 i;

    for (i = 7; i >= 0; i--) {
        f32 size = func_00472EB8(1.0f, 6.0f);
        s32 side = func_00472E40(2);
        f32 speed, angleA, angleB;
        vu0_q direction, position, offset;
        u8 *particle;
        f32 zero = 0.0f;
        f32 jitter = 0.1f;
        f32 speedScale = 0.0200000014f;

        /* Map the random bit to opposite signs for the pair. */
        if (side == 0) {
            side--;
        }

        speed = func_00472EB8(0.5f, 6.0f) * speedScale;
        angleA = func_00472F70();
        angleB = func_00472F70();
        direction = func_004FF8C0(&D_00223220, speed, angleA, angleB);

        position = *origin;
        offset = func_L00_005EEBD0(zero, jitter);
        position = vu0_add_xyz(position, offset);

        particle = func_00493E80(&position, 17, size * jitter, size,
                                 color | 0x7F000000, 0, side, direction, zero, 1);
        if (particle) {
            particle[0x09] = 0x74;
        }

        particle = func_00493E80(&position, 17, size * 0.04f, size * 0.4f,
                                 0x7F7F7F7F, 1, -side, direction, zero, 1);
        if (particle) {
            particle[0x09] = 0x74;
        }
    }
}
