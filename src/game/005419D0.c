#include "common.h"

extern s32 D_0023F450[];
extern s32 *D_0021DDA4;
extern s32 D_0021DEC4;
extern s32 D_00222060;
extern char D_00354C98[][0x30];
extern void func_00454350(s32);
extern s32 func_0011AB04(const char *);
extern void func_00457648(u64 color, const char *first, s32 second, f32 x, f32 y, f32 depth);

/* Draws the D_00222060 lines of D_00354C98, with start, step and scale picked from *D_0021DDA4 */
s32 func_005419D0(void) {
    s32 y;
    s32 step;
    f32 scale;
    s32 old;
    s32 i;

    if (D_0023F450[0] != 0) {
        return 0;
    }
    y = 0x186;
    scale = 1.0f;
    step = 15;
    switch (*D_0021DDA4) {
    case 1:
        y = 0x168;
        break;
    case 2:
        y = 0x9C;
        step = 12;
        scale = 0.95f;
        break;
    case 3:
    case 4:
        y = 0xA8;
        scale = 0.8f;
        step = 12;
        break;
    }
    old = D_0021DEC4;
    if (*D_0021DDA4 >= 2) {
        func_00454350(0);
    }
    for (i = 0; i < D_00222060; i++) {
        f32 fy = y;
        func_00457648((s32)0x90FFFFFF, D_00354C98[i], func_0011AB04(D_00354C98[i]), 13.0f, fy, scale);
        y += step;
    }
    func_00454350(old);
    return 0;
}
