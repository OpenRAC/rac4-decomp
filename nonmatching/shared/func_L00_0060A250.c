/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
/*
 * SIZE ours 244 / disc 256. The position step, lifetime branch and integer division schedule differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0060A250 nonmatching/shared/func_L00_0060A250.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u32 color;
    u16 f8;
    s16 life;
    f32 fC;
    vu0_q position;
    vu0_q velocity;
    u32 startColor, endColor;
    s32 duration;
    f32 f3C;
} Type1;

extern s32 func_00453508(s16 *);
extern void func_00490AC8(void *);
extern u32 func_00453C68(u32, u32, f32);
extern u8 *D_00276738;

/* Advance the particle and update its lifetime-dependent colors. */
void func_L00_0060A250(Type1 *particle) {
    vu0_q position;
    u32 color;
    s32 life;
    s32 duration;
    __asm__("vadd.xyz %0, %1, %2"
        : "=j"(position) : "0"(particle->position), "j"(particle->velocity));
    particle->position = position;
    if (func_00453508(&particle->life)) {
        func_00490AC8(particle);
        return;
    }
    particle->fC += particle->f3C;
    color = func_00453C68(particle->endColor, particle->startColor,
                         (f32)particle->life / (f32)particle->duration);
    particle->color = color;
    life = particle->life;
    if (life < 6) {
        s32 alpha = color >> 24;
        particle->color = (color & 0xFFFFFF) | ((u32)(alpha * life / 6) << 24);
    }
    duration = particle->duration;
    particle->f2 = D_00276738[10 * (duration - particle->life) / duration];
}

