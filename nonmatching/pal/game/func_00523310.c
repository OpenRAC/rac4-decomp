/* Not matched: PAL SCES_532.85.
 * Exact, but only with a one-off struct cast for one store.
 * Matches only through a one-off struct view for a single store (`((PlayerState *)p)->f25D0 = 1`) that breaks the
 * alias with D_00220C64; with the plain `*(s32 *)(p + 0x25D0)` store BYTES 22/616 (7 words differ).
 * Reproduce: python3 tools/check_func.py --version pal func_00523310 nonmatching/pal/game/func_00523310.c --diff
 */
#include "common.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x3C];
    s32 (*f3C)(void *, s32, s32, s32, s32);
};

/* Player record view: the word at +0x25D0. */
typedef struct {
    u8 pad0[0x25D0];
    s32 f25D0;
} PlayerState;

extern u128 func_004FF0F0(u128, f32);
extern s32 func_00513728(void *, s32);
extern void func_0051C2E8(void *, s32, f32);
extern void func_00524030(void *, s32, s32, s32, f32);
extern f32 D_0021DE7C;
extern s32 D_00220C64;

/* Clears +0x2DDC and calls func_0051C2E8; then, depending on the f32s at +0x2E08 and +0x1B8, calls the f3C method of
 * *(p + 0x14) with 2, 3 or 0 and on success calls func_00524030 with id 7 (and 0x56), 9, or func_00513728(p, 0). */
void func_00523310(u8 *p)
{
    s32 n;

    *(s32 *)(p + 0x2DDC) = 0;
    func_0051C2E8(p, 0, 1.0f);
    if (*(f32 *)(p + 0x2E08) > 0.3f && *(s16 *)(p + 0x3BA) == 0) {
        if (p[0x432] != 0 || p[0x2661] != 0) {
            (*(Type2 **)(p + 0x14))->f3C(p, 2, 1, 0, 1);
            return;
        }
        if ((*(Type2 **)(p + 0x14))->f3C(p, 2, 0, 0, 1) != 0) {
            ((PlayerState *)p)->f25D0 = 1;
            n = 7;
            if (p[0x1D0C] >= 5) {
                n = 12;
            }
            func_00524030(p, 7, D_00220C64, 0, n);
            if (*(s32 *)(p + 0x2318) == 2) {
                func_00524030(p, 0x56, D_00220C64, 0, n);
            }
            p[0x1C8E] = 1;
        }
        return;
    }
    if ((D_0021DE7C * 3.0f * *(f32 *)(p + 0x25C4) < *(f32 *)(p + 0x1B8) && p[0x1D0C] >= 3) || *(s32 *)(p + 0x25CC) == 0x10) {
        if ((*(Type2 **)(p + 0x14))->f3C(p, 3, 0, 0, 1) != 0) {
            func_00524030(p, 9, 0, 0, -1.0f);
            *(u128 *)(p + 0x1A0) = func_004FF0F0(*(u128 *)(p + 0x1A0), D_0021DE7C * 5.0f * *(f32 *)(p + 0x25C4));
        }
    } else if (p[0x1D0C] >= 11 || (*(s32 *)(p + 0x648) & 2)) {
        *(s32 *)(p + 0x1B04) = 0;
        if ((*(Type2 **)(p + 0x14))->f3C(p, 0, 0, 0, 1) != 0) {
            func_00524030(p, func_00513728(p, 0), 0, 0, -2.0f);
        }
    }
}
