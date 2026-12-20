/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "pal/particle_table.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Type2;

extern s32 D_00223220;
extern vu0_q func_004784B8(f32 range);
extern s32 func_00472590(s32 a0, s32 a1);
extern s32 func_00472560(s32 a0);
extern f32 func_004725D8(f32 a0, f32 a1);
extern f32 func_00472690(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 func_00454480(s32, s32, f32);

/* Spawns 60 particles around self->f10 with a random direction, color, size, growth and fade. */
void func_L01_00490F08(Type2 *self)
{
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 59; i >= 0; i--) {
        vu0_q offset = func_004784B8(0.5f);
        vu0_q direction;
        vu0_q drift;
        f32 a;
        f32 b;
        f32 c;
        s32 life;
        s32 color;
        f32 size;
        f32 grow;
        f32 fade;
        u8 *particle;

        position = vu0_add_xyz(self->f10, offset);
        a = func_004725D8(0.160000011f, 0.24000001f);
        b = func_00472690();
        c = func_004725D8(0.0f, 0.785398f);
        direction = func_004FF8C0(&D_00223220, a, b, c);
        drift = func_004784B8(0.0200000014f);
        velocity = vu0_add_xyz(direction, drift);
        life = func_00472590(40, 80);
        color = func_00454480(0x808080, 0xFFFFFF, func_004725D8(0.0f, 1.0f));
        size = func_004725D8(210000.0f, 262500.0f);
        grow = func_004725D8(525000.0f, 840000.0f);
        fade = func_004725D8(0.002f, 0.004f);
        particle = func_00494418(&position, &velocity, life, color, func_00472560(2) ? 1 : -1, 0x60, 0,
                                 size, grow, fade, 0);
        if (particle != NULL) {
            particle[2] = D_00298A58.x1F0[1];
            particle[3] = 0x44;
        }
    }
}
