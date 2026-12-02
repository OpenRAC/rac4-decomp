/* PAL SCES_532.85 near miss.
 * SIZE 448/436. Scalar velocity stores replace the retail GPR packing and quadword store. Some saved floating-point registers are exchanged.
 * Reproduce: python3 tools/check_func.py --version pal func_L08_004D2240 nonmatching/pal/l08_mining_facility/func_L08_004D2240.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_0046D258(void *, int, u128 *);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_00495C00(u128 *, u128 *, s32, s32, f32, f32, f32, s32, s32, s32);
extern s32 D_0029559C[];

/* Spawn one effect at bone 1 and stamp two bytes on the result. */
void func_L08_004D2240(u8 *object) {
    u128 position;
    u128 velocity;
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
    u8 *spawn;

    scale = 1.0f;
    if (object[0x20] == 2) {
        scale = 2.0f;
    }
    func_0046D258(object, 1, &position);
    x = func_00472EB8(0.0f, 0.1f) * 0.020000001f;
    y = func_00472EB8(0.0f, 0.1f) * 0.020000001f;
    z = func_00472EB8(-1.0f, -5.0f) * 0.020000001f;
    ((f32 *)&velocity)[0] = x;
    ((f32 *)&velocity)[1] = y;
    ((f32 *)&velocity)[2] = z;
    ((f32 *)&velocity)[3] = 0.0f;
    spawn = func_00495C00(&position, &velocity,
        (s32)((scale * 10.0f * 5.0f + 2.0f) / 6.0f), func_00472E70(-2, 2),
        scale * 0.75f * 210000.0f, 52500.0f, -0.00392f, 0x7F407FFF, 0x00407FFF, 0);
    if (spawn != 0) {
        spawn[9] = 0xF2;
        spawn[2] = ((u8 *)D_0029559C[0])[3];
    }
}
