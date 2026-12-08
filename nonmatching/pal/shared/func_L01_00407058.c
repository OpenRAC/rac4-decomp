/* Not matched: PAL SCES_532.85.
 * BYTES 6/272 (3 words differ).
 * Registers and every store match; only the order of three addiu differs: the constant 10 (for f44) is
 * loaded before 4 and 6, where retail loads it after them.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00407058 nonmatching/pal/shared/func_L01_00407058.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 pad54[0x1C];
    s16 f70;
    u8 pad72[2];
    f32 f74;
    u8 pad78[8];
} Type1;

extern Type1 D_003A6320;
extern f32 func_004725D8(f32 a0, f32 a1);
extern void func_00432E90(Type1 *arg0, s32 arg1);

/* Copies the effect template, sets position, direction and constant fields, then spawns it. */
void func_L01_00407058(vu0_q pos, s32 arg1, vu0_q dir)
{
    Type1 fx;

    fx = D_003A6320;
    fx.f38 = func_004725D8(0.1f, 0.25f);
    fx.f34 = 0.4f;
    fx.f20 = dir;
    fx.f74 = 1.4f;
    fx.f0 = pos;
    fx.f30 = 10.0f;
    fx.f70 = 2;
    fx.f4C = 5.0f;
    fx.f46 = 5;
    fx.f44 = 10;
    fx.f42 = 15;
    fx.f40 = 25;
    fx.f4A = 15;
    fx.f48 = 25;
    fx.f3E = 4;
    fx.f3C = 6;
    fx.f50 = 1.0f;
    func_00432E90(&fx, 2);
}
