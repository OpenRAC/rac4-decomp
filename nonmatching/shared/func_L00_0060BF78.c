/* cflags: -mvu0-use-vf0-vf2 */
/*
 * SIZE ours 164 / disc 136. The compiler adds vector-register moves and schedules lifetime color conversion differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0060BF78 nonmatching/shared/func_L00_0060BF78.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    vu0_q first, second;
    union {
        vu0_q vector;
        f32 component[4];
    } step;
} Type1;

extern void func_004EDD90(vu0_q *, const vu0_q *, s32);
extern void func_00490AC8(void *);

/* Advance both endpoints and remove the effect when its color expires. */
void func_L00_0060BF78(Type1 *effect) {
    vu0_q first, second;
    vu0_q step = effect->step.vector;
    s32 color;
    __asm__("vadd.xyz %0, %1, %2"
        : "=j"(first) : "0"(effect->first), "j"(step));
    __asm__("vadd.xyz %0, %1, %2"
        : "=j"(second) : "0"(effect->second), "j"(step));
    effect->first = first;
    effect->second = second;
    func_004EDD90(&effect->first, &effect->first, 0);
    func_004EDD90(&effect->second, &effect->second, 0);
    color = effect->f4 - ((u32)(s32)effect->step.component[3] << 24);
    effect->f4 = color;
    effect->fC = color;
    if (color < 0) {
        func_00490AC8(effect);
    }
}
