/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 464 / disc 436.
 *
 * Best defined candidate p7.c: SIZE 464/436. The unguarded p5.c reaches BYTES 62/436, but the
 * formatter has no capacity parameter and there is no verified caller bound for the name. The
 * guarded version uses PAL format evidence (11 characters for a signed decimal int, 15 fixed
 * characters, 37 name characters and a terminator). The unguarded candidate differs in float
 * register assignment, indirect call register selection and argument scheduling. The @eeas
 * profile is unavailable because its verified ee-as binary is missing.
 *
 * PAL core.data slot 0x0016FE28 holds this method. Its three native string operands are
 * separate addresses at 0x0019C050, 0x0019C070 and 0x0019C078. Scratch external names remain
 * provisional without independently established US ownership. A safe exact match needs the
 * name-length and callback lifetime invariants plus verified literal identity.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EED0B8 nonmatching/pal/net/func_01EED0B8.c --diff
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
extern const char D_0019BFD0[];
extern const char D_0019BFF0[];
extern s8 D_0019BFF8[];
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011D920(s8 *, s8 *, ...);

// Draws a panel with its index and name centered in it.
void func_01EED0B8(NetDraw *draw, void *target, const char *name, s32 index,
                  s32 x, s32 y, s32 w, s32 h)
{
    f32 width = w;
    f32 left = x;
    f32 top = y;
    f32 height = h;
    f32 depth = 100000.0f;
    char message[64];
    u32 length;

    draw->ops->f44(draw, target, -0x100, -0x1000000, 1, 0, 0, 0,
                   left, top, width, height, depth);
    draw->ops->fC(draw, target, -0x100, D_0019BFD0,
                  left, top, left + width, top + height, depth, 2.0f);
    func_0011A518(message, 0, sizeof(message));
    if (name == NULL || func_0011AB04(name) > 37) {
        return;
    }
    func_0011D920((s8 *)message, D_0019BFF8, index, name);
    length = func_0011AB04(message);
    draw->ops->f10(draw, target, -1, message, length, 12, 1, D_0019BFF0,
                   left + (f32)(w / 2), top + (f32)(h / 2));
}
