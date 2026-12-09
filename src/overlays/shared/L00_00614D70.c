/* cflags: @divpad */
#include "common.h"

#include "vu0.h"
extern s32 func_L00_005BC9B8(void *);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);
extern void func_L00_00607960(void *);

/* Release the entry when its position leaves 2..1021 or its timer expires; else fade it. */
void func_L00_00614D70(u8 *e) {
    s32 *p = (s32 *)(e + 0x20);
    s32 bad = 0;
    vu0_q v = *(vu0_q *)(e + 0x10);
    f32 f;
    s32 n;

    f = vec_x(v);
    if (f < 2.0f || f > 1021.0f) {
        bad = 1;
    } else {
        f = vec_y(v);
        if (f < 2.0f || f > 1021.0f) {
            bad = 1;
        } else {
            f = vec_z(v);
            if (f < 2.0f || f > 1021.0f) {
                bad = 1;
            }
        }
    }
    if ((u8)bad || func_L00_005BC9B8(e + 0xA) != 0) {
        func_L00_00607960(e);
    } else if (*p != 0) {
        n = *(s16 *)(e + 0xA);
        *(f32 *)(e + 0xC) *= 0.99f;
        *(u32 *)(e + 4) = func_L00_005BD140(0x30FFFFFF, *(u32 *)(e + 4),
            (f32)(n - 1) / (f32)n);
    } else {
        n = *(s16 *)(e + 0xA);
        *(f32 *)(e + 0xC) *= 0.95f;
        *(u32 *)(e + 4) = func_L00_005BD140(0x603F1008, *(u32 *)(e + 4),
            (f32)(n - 1) / (f32)n);
    }
}
