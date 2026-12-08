/* cflags: @divpad */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with a seven-argument prototype for PAL 0x714A40.
 * Retail passes seven arguments (s32, two f32 pointers, four f32) to PAL 0x714A40, but its src
 * definition func_L00_00710C20 (src/overlays/shared/L00_00710C20.c) takes none, so it stays out of src/.
 * Reproduce: python3 tools/check_func.py --version pal func_00511968 nonmatching/pal/game/func_00511968.c --diff
 */
#include "common.h"

typedef struct Type1 {
    u8 _p0[0x14];
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 _p24[0x40 - 0x24];
    f32 f40;
    f32 f44;
    u8 _p48[0x4C - 0x48];
    s32 f4C;
} Type1;

extern f32 D_002204F4;
extern f32 D_002204F8;

extern void func_L00_00714A40(s32, f32 *, f32 *, f32, f32, f32, f32);

/* Writes to out a box centred on a point of rect, sized by PAL 0x714A40. */
void func_00511968(Type1 *p, f32 *rect, f32 *out)
{
    f32 size[2];
    f32 x = (rect[2] - rect[0]) * p->f14 + rect[0];
    f32 y = (rect[3] - rect[1]) * p->f18 + rect[1];

    size[0] = 1.0f;
    size[1] = 1.0f;
    func_L00_00714A40(p->f4C, &size[0], &size[1], p->f1C, p->f20, p->f40, p->f44);
    size[0] = size[0] / D_002204F4;
    size[1] = size[1] / D_002204F8;
    out[0] = x - size[0] * 0.5f;
    out[1] = y - size[1] * 0.5f;
    out[2] = x + size[0] * 0.5f;
    out[3] = y + size[1] * 0.5f;
}
