/* cflags: @divpad */
#include "common.h"

/* Same registers as the (f32, f32, f32, unsigned long, s32, s32, f32, ...) order used elsewhere: the EE ABI
   numbers float and integer arguments apart. This order is the one the retail argument moves follow. */
extern void func_00455288__pal(f32, f32, unsigned long, s32, s32, f32, f32, s32, s32, unsigned long, f32, f32);

extern s32 D_003DB6E8[];
extern u8 *D_003DB700[];
extern s32 D_003DB718[];

s32 func_004EDAC8(s32 idx, s32 x, s32 y, u8 ch, s32 count) {
    u8 hi;
    u8 lo;
    u8 *next0;
    u8 *next1;
    u8 *s;
    s32 r;
    s32 g;
    s32 b;

    r = 0x78;
    g = 0x78;
    b = 0x78;
    if (D_003DB718[idx] >= 0) {
        f32 t;
        f32 fx;
        f32 fy;
        f32 dy;
        f32 u;

        s = D_003DB700[idx];
        next0 = &hi;
        next1 = &lo;
        hi = '3';
        lo = '2';
        if (s[0] == '8') {
            lo = s[0] + 1;
            hi = '0';
        } else if (s[0] == '9') {
            hi = '1';
            lo = '0';
        } else {
            hi = s[0] + 2;
            lo = s[0] + 1;
        }
        t = D_003DB6E8[idx];
        t /= 6.0f;
        fx = (f32)x;
        fy = (f32)y;
        func_00455288__pal(fx, fy, ((s32)(t * 180.0f) << 24) | (b << 16) | (g << 8) | r,
                      (s32)next0, 1, 2.0f, t + t, 0, 0, 0x80000000, 0.0f, 0.0f);
        dy = t * 20.0f;
        func_00455288__pal(fx, fy + dy, (s32)0xB4000000 | (b << 16) | (g << 8) | r,
                      (s32)next1, 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
        u = 1.0f - t;
        func_00455288__pal(fx, (f32)(y + 20) + dy, ((s32)(u * 180.0f) << 24) | (b << 16) | (g << 8) | r,
                      (s32)D_003DB700[idx], 1, 2.0f, u + u, 0, 0, 0x80000000, 0.0f, 0.0f);
        if (D_003DB6E8[idx] == 6) {
            D_003DB6E8[idx] = 0;
            if (D_003DB700[idx][0] == '9') {
                D_003DB700[idx][0] = '0';
                D_003DB718[idx]++;
            } else {
                D_003DB700[idx][0]++;
            }
        } else {
            D_003DB6E8[idx] += 2;
        }
        if (D_003DB718[idx] == count && *D_003DB700[idx] == ch && D_003DB6E8[idx] == 2) {
            D_003DB6E8[idx] = 0;
            D_003DB718[idx] = -1;
        }
    } else if (D_003DB718[idx] == -1) {
        f32 t;
        f32 fx;
        f32 fy;
        f32 u;

        func_00455288__pal((f32)x, (f32)(y + 10), (s32)0xB4787878,
                      (s32)D_003DB700[idx], 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
        t = D_003DB6E8[idx];
        t /= 6.0f;
        fx = (f32)(x + 10);
        fy = (f32)(y + 20);
        func_00455288__pal(fx, fy, ((s32)(t * 120.0f + 120.0f) << 24) | 0x782D1E,
                      (s32)D_003DB700[idx], 1, 2.0f - t + 2.0f, 2.0f - t + 2.0f, 4, 0, 0x80000000, 0.0f, 0.0f);
        u = t * 3.0f + 2.0f;
        func_00455288__pal(fx, fy, ((s32)(t * 120.0f + 120.0f) << 24) | 0x787878,
                      (s32)D_003DB700[idx], 1, u, u, 4, 0, 0x80000000, 0.0f, 0.0f);
        if (D_003DB6E8[idx] == 6) {
            D_003DB718[idx] = -2;
        }
        D_003DB6E8[idx]++;
    } else if (D_003DB718[idx] == -3) {
        func_00455288__pal((f32)x, (f32)(y + 10), (s32)0xB4787878,
                      (s32)D_003DB700[idx], 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
        if (D_003DB6E8[idx] == 6) {
            D_003DB718[idx] = 0;
        }
        D_003DB6E8[idx]++;
    } else {
        func_00455288__pal((f32)x, (f32)(y + 10), (s32)0xB4787878,
                      (s32)D_003DB700[idx], 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
    }
    return 0;
}
