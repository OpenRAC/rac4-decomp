/* cflags: -ffast-math */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_00483D08 declared s32 (u8 *) and passed the moby.
 * Its US twin func_00483340 is defined with no parameter in src/game/00483340.c, so the call
 * disagrees with that definition (the -ffast-math cflags are needed for min.s).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00457E98 nonmatching/pal/l01_dreadzone_station/func_L01_00457E98.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_0046FB90(void *, void *, s32, f32, s32);
extern s32 func_00472590(s32 a0, s32 a1);
extern s32 func_00483D08(u8 *);

/* Moves the child moby to the moby, restarts its animation and grows the shared scale at vars +0x294. */
void func_L01_00457E98(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *child;
    s32 n;

    if (*(u8 **)(vars + 0x290) == NULL)
        return;
    *(u128 *)(*(u8 **)(vars + 0x290) + 0x10) = *(u128 *)(moby + 0x10);
    *(u128 *)(*(u8 **)(vars + 0x290) + 0xF0) = *(u128 *)(moby + 0xF0);
    child = *(u8 **)(vars + 0x290);
    func_0046FB90(child, *(void **)(*(u8 **)(child + 0x24) + (moby[0x54] << 2) + 0x48), moby[0x54],
                  *(f32 *)(moby + 0x44), 0);
    n = (s32)(moby[0x23] * 0.3f) + func_00472590(-9, 9);
    if (n > 0xFF)
        n = 0xFF;
    if (n < 0)
        n = 0;
    (*(u8 **)(vars + 0x290))[0x23] = n;
    *(f32 *)(vars + 0x294) += 0.02f;
    if (func_00483D08(moby) != 1 && moby[0x20] != 4) {
        *(f32 *)(vars + 0x294) = *(f32 *)(vars + 0x294) < 1.03f ? *(f32 *)(vars + 0x294) : 1.03f;
    }
    *(f32 *)(*(u8 **)(vars + 0x290) + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * *(f32 *)(vars + 0x294);
    *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * *(f32 *)(vars + 0x294);
}
