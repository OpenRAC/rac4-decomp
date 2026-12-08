/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 588 / disc 576.
 *
 * Best p5.c: SIZE 588/576. Sony GCC 2.96 with -Wa,-G0 reproduces the literal immediates and
 * frame; the SN assembler leaves empty slots between c.lt.s and branch-likely at candidate
 * 0x184 and 0x1A4 where retail has adjacent instructions. The remaining layout differs in
 * argument scheduling and reuse of the depth constant across the final two calls. Disabling
 * the first scheduler expanded the body to 628 bytes. The @eeas profile is unavailable because
 * its verified ee-as binary is missing.
 *
 * PAL core.data slot 0x0016FDEC holds this method. There are no direct call relocations or
 * global operands in retail. A verified supported assembler route with retail COP1 spacing and
 * evidence for the shared draw callback contracts would unblock further matching.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EED26C nonmatching/pal/net/func_01EED26C.c --diff
 */
#ifndef RAC4_NET_DRAW_H
#define RAC4_NET_DRAW_H

#include "common.h"

typedef struct NetDraw NetDraw;
typedef struct NetDrawOps {
    char pad0[0xC];
    void (*fC)(NetDraw *, void *, s32, const char *, f32, f32, f32, f32, f32, f32);
    void (*f10)(NetDraw *, void *, u32, const char *, u32, s32, s32, const char *, f32, f32);
    char pad14[0x30];
    void (*f44)(NetDraw *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
} NetDrawOps;
struct NetDraw { NetDrawOps *ops; };

#endif

// Draws a panel and colors the scrollbar endpoints from the visible range.
void func_01EED26C(NetDraw *draw, void *target, u32 color, u32 fill, s32 unused,
                  const char *label, f32 x, f32 y, f32 unused_f, f32 w, f32 h,
                  f32 start, f32 visible)
{
    f32 right = x + w;
    f32 bottom = y + h;
    f32 depth = 100000.0f;
    f32 button = 15.0f;
    u32 upper = 0xFF7F7F7F;
    u32 lower = upper;

    draw->ops->f44(draw, 0, color, fill, 2, 0, 0, 0, x, y, w, h, depth);
    draw->ops->fC(draw, 0, color, label, x, y, right, bottom, 10000.0f, 2.0f);
    draw->ops->f44(draw, 0, color, fill, 2, 0, 0, 0, right, y, button, h, depth);
    if (visible < 1.0f) {
        if (start > 0.0f) {
            upper = 0xFFFF0000;
        }
        if (start + visible < 0.99f) {
            lower = 0xFFFF0000;
        }
    }
    draw->ops->f44(draw, target, -1, upper, 1, 0, 0, 0,
                   right, y, button, button, depth);
    draw->ops->f44(draw, target, -1, lower, 1, 0, 0, 0,
                   right, bottom - button, button, button, depth);
}
