/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "vu0.h"

typedef struct {
    u8 pad0[0x1F0];
    u8 *f1F0;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Type2;

extern Type1 D_00298A58;
extern s32 D_00223AD0;
extern vu0_q func_004784B8(f32 range);
extern s32 func_00472590(s32 a0, s32 a1);
extern s32 func_00472560(s32 a0);
extern f32 func_004725D8(f32 a0, f32 a1);
extern f32 func_00472690(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern u8 *func_00494418(vu0_q *, vu0_q *, s32, s32, f32, f32, f32, s32, s32, s32, s32);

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

        __asm__("vadd.xyz %0, %1, %2" : "=j"(position) : "0"(self->f10), "j"(offset));
        a = func_004725D8(0.160000011f, 0.24000001f);
        b = func_00472690();
        c = func_004725D8(0.0f, 0.785398f);
        direction = func_004FF8C0(&D_00223AD0, a, b, c);
        drift = func_004784B8(0.0200000014f);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(velocity) : "0"(direction), "j"(drift));
        life = func_00472590(40, 80);
        color = func_00454480(0x808080, 0xFFFFFF, func_004725D8(0.0f, 1.0f));
        size = func_004725D8(210000.0f, 262500.0f);
        grow = func_004725D8(525000.0f, 840000.0f);
        fade = func_004725D8(0.002f, 0.004f);
        particle = func_00494418(&position, &velocity, life, color, size, grow, fade,
                                 func_00472560(2) ? 1 : -1, 0x60, 0, 0);
        if (particle != NULL) {
            particle[2] = D_00298A58.f1F0[1];
            particle[3] = 0x44;
        }
    }
}
