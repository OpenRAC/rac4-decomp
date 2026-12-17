/* cflags: -ffast-math */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 D_002221C0[];

typedef struct {
    u8 pad0[0xF4];
    f32 xF4;
} ObjA;

typedef struct {
    u8 pad0[0x1C4];
    f32 x1C4;
} ObjB;

extern s32 func_L02_004C70A8(ObjA *, ObjB *, f32 *);
extern void func_L02_00547468(f32 *, f32 *, f32, f32, f32, f32);

void func_L02_004C7470(ObjA *a, ObjB *b)
{
    f32 buf[4];
    f32 d;
    f32 v;
    s32 r;

    r = func_L02_004C70A8(a, b, buf);
    d = buf[0] - a->xF4;
    if (r) {
        b->x1C4 = MAX(-0.837758124f, MIN(0.837758124f, b->x1C4 * 0.85f + MAX(-0.104719765f, MIN(0.104719765f, d * 0.05f))));
    } else {
        v = b->x1C4;
        if (d * v < D_002221C0[0]) {
            if (v < 0.0f) {
                b->x1C4 = MIN(0.0f, v + 0.00242406852f);
            } else {
                b->x1C4 = MAX(0.0f, v - 0.00242406852f);
            }
        } else if (0.0f < a->xF4) {
            func_L02_00547468(&a->xF4, &b->x1C4, buf[0], 0.000387850945f, 0.000193925473f, 0.00872664712f);
        } else {
            func_L02_00547468(&a->xF4, &b->x1C4, buf[0], 0.000387850945f, 0.000193925473f, 0.00436332356f);
        }
    }
    a->xF4 = MAX(-0.785398185f, MIN(0.785398185f, a->xF4 + b->x1C4));
}
