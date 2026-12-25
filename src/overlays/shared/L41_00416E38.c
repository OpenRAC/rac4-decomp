/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Returns the new particle or NULL if allocation fails. */
extern u8 *func_004932F0(vu0_q *position, s32 type, f32 start, f32 end, u32 color,
                         s32 mode, s32 side, vu0_q direction, f32 rotation, s32 count);

extern s32 D_00223450;
extern f32 rand_range(f32 low, f32 high);
extern s32 rand_below(s32 limit);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern vu0_q func_L00_005EC1D0(f32, f32);

/* Spawn eight pairs at jittered positions, keeping the input W lane. */
void func_L41_00416E38(const vu0_q *origin, u32 color)
{
    s32 i;

    for (i = 7; i >= 0; i--) {
        f32 size = rand_range(1.0f, 6.0f);
        s32 side = rand_below(2);
        f32 speed, angleA, angleB;
        vu0_q direction, position, offset;
        u8 *particle;
        f32 zero = 0.0f;
        f32 jitter = 0.1f;
        f32 speedScale = 0.016666668f;

        /* Map the random bit to opposite signs for the pair. */
        if (side == 0) {
            side--;
        }

        speed = rand_range(0.5f, 6.0f) * speedScale;
        angleA = rand_angle();
        angleB = rand_angle();
        direction = vector_from_angles(&D_00223450, speed, angleA, angleB);

        position = *origin;
        offset = func_L00_005EC1D0(zero, jitter);
        position = vu0_add_xyz(position, offset);

        particle = func_004932F0(&position, 20, size * jitter, size,
                                 color | 0x7F000000, 0, side, direction, zero, 1);
        if (particle) {
            particle[0x09] = 0x74;
        }

        particle = func_004932F0(&position, 20, size * 0.04f, size * 0.4f,
                                 0x7F7F7F7F, 1, -side, direction, zero, 1);
        if (particle) {
            particle[0x09] = 0x74;
        }
    }
}
