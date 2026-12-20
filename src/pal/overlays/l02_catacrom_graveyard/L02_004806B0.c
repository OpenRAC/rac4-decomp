/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "pal/particle_table.h"

extern s32 D_00223220;
extern vu0_q func_004784B8(f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* The smaller white particle follows the phase of the orange particle. */
void func_L02_004806B0(const vu0_q *origin)
{
    vu0_q position, velocity;
    s32 count = func_00472590(1, 3);
    s32 i;

    for (i = 0; i < count; i++) {
        f32 speed, angle, pitch, size;
        s32 spin, life;
        u8 phase = 0;
        u8 *particle;
        vu0_q offset;

        position = *origin;
        offset = func_004784B8(0.3f);
        position = vu0_add_xyz(position, offset);
        speed = func_004725D8(3.0f, 5.5f) * 0.0200000014f;
        angle = func_00472690();
        pitch = func_004725D8(1.04719758f, 3.1415927410125732421875f);
        velocity = func_004FF8C0(&D_00223220, speed, angle, pitch);

        spin = func_00472560(2) == 0 ? 3 : 0xFD;
        life = (func_00472590(20, 40) * 5 + 2) / 6;
        size = func_004725D8(0.25f, 0.75f) * 210000.0f;
        particle = func_00494418(&position, &velocity, life, 0xFF8020, spin, 127, 0,
                                 size, size, 0.00392f, 0);
        if (particle) {
            particle[2] = *D_00298A58.sprite;
            phase = particle[8] + 32;
        }

        size *= 0.3f;
        particle = func_00494418(&position, &velocity, life, 0xFFFFFF, spin, 127, 64,
                                 size, size, 0.00392f, 0);
        if (particle) {
            particle[8] = phase;
            particle[2] = *D_00298A58.sprite;
        }
    }
}
