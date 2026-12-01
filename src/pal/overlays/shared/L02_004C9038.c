/* cflags: -ffast-math */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 D_00222270[];

typedef struct {
    u8 pad0[0xF4];
    f32 xF4;
} ObjA;

typedef struct {
    u8 pad0[0x1C4];
    f32 x1C4;
} ObjB;

extern s32 func_L02_004C8C70(ObjA *, ObjB *, f32 *);
extern void func_004763B0(f32 *, f32 *, f32, f32, f32, f32);

void func_L02_004C9038(ObjA *a, ObjB *b)
{
    f32 buf[4];
    f32 d;
    f32 v;
    s32 r;

    r = func_L02_004C8C70(a, b, buf);
    d = buf[0] - a->xF4;
    if (r) {
        b->x1C4 = MAX(-1.0053097f, MIN(1.0053097f, b->x1C4 * 0.821106195f + MAX(-0.125663713f, MIN(0.125663713f, d * 0.0347927622f))));
    } else {
        v = b->x1C4;
        if (d * v < D_00222270[0]) {
            if (v < 0.0f) {
                b->x1C4 = MIN(0.0f, v + 0.00349065871f);
            } else {
                b->x1C4 = MAX(0.0f, v - 0.00349065871f);
            }
        } else if (0.0f < a->xF4) {
            func_004763B0(&a->xF4, &b->x1C4, buf[0], 0.000558505359f, 0.000279252679f, 0.0104719764f);
        } else {
            func_004763B0(&a->xF4, &b->x1C4, buf[0], 0.000558505359f, 0.000279252679f, 0.00523598818f);
        }
    }
    a->xF4 = MAX(-0.785398185f, MIN(0.785398185f, a->xF4 + b->x1C4));
}
