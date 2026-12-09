#include "common.h"

#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
void func_L00_005EA368(void *, f32, void *, f32, f32, f32, s32);
f32 D_00222040 = 0;

// Takes the x and y differences of two vectors, derives an angle from a global, and passes the results to func_L00_005EA368.
void func_L01_004D07A0(void *arg0) {
    u8 *ext;
    vu0_q a;
    vu0_q b;
    f32 r;
    f32 k;
    s16 kind;

    ext = *(u8 **)((u8 *)arg0 + 0xAC);
    if (*(void **)(ext + 0x20C) != NULL) {
        a = *(vu0_q *)(*(u8 **)(ext + 0x20C) + 0x10);
        b = *(vu0_q *)((u8 *)arg0 + 0x10);
        r = func_L00_005BCEC8(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
        kind = *(s16 *)((u8 *)arg0 + 0xBC);
        if (kind == 0x20C7 || kind == 0x2107) {
            k = D_00222040 * 0.017453292f;
        } else {
            k = 0.0f;
        }
        r = func_L00_005BCFE8(r, k);
        func_L00_005EA368((u8 *)arg0 + 0xF8, r, ext + 0x22C, 0.0034906587f, 0.0034906587f, 0.20943953f, 0);
    }
}
