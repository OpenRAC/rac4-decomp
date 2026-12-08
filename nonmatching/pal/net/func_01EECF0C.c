/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 77/428 (42 words differ).
 *
 * Best p5.c: BYTES 77/428. Sony GCC 2.96 with the stock SN assembler and -Wa,-G0 reproduced
 * the frame, conversion count, 24-byte unaligned aggregate copy and call sequence. The float
 * register assignment differs across 0x48?0xB0, the first two method calls load the callback
 * into v1 instead of v0, and the aggregate-copy temporaries and final argument setup are
 * scheduled differently. Reordering the initial conversions tied. The @eeas profile is
 * unavailable because its verified ee-as binary is missing.
 *
 * PAL core.data slot 0x0016FE24 holds this method. Its native string references at 0x0019C050,
 * 0x0019C058 and 0x0019C070 are separate operands. The names in the candidate remain
 * provisional because no independent US owner or binding was available. A match also needs
 * provider evidence for the callback parameter types and retention of the stack message. The
 * three draw candidates share the scratch method declarations in
 * integration/net_draw_signed.h. The candidate contains a scratch expansion of that header
 * because ee296 stages source to native WSL storage.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EECF0C nonmatching/pal/net/func_01EECF0C.c --diff
 */
#include "core_string.h"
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
typedef struct { char text[24]; } Text24;
extern const char D_0019BFD0[];
extern const Text24 D_0019BFD8;
extern const char D_0019BFF0[];

// Draws a fallback panel with a fixed message centered in it.
void func_01EECF0C(NetDraw *draw, void *target, s32 unused, s32 x, s32 y, s32 w, s32 h)
{
    f32 left = x;
    f32 top = y;
    f32 width = w;
    f32 height = h;
    f32 depth = 100000.0f;
    Text24 message;
    u32 length;

    draw->ops->f44(draw, target, -0x100, -0x1000000, 1, 0, 0, 0,
                   left, top, width, height, depth);
    draw->ops->fC(draw, target, -0x100, D_0019BFD0,
                  left, top, left + width, top + height, depth, 2.0f);
    message = D_0019BFD8;
    length = func_0011AB04(message.text);
    draw->ops->f10(draw, target, -1, message.text, length, 12, 1,
                   D_0019BFF0, left + (f32)(w / 2), top + (f32)(h / 2));
}
