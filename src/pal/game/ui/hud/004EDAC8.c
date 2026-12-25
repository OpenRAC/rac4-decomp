/* cflags: @divpad */
#include "common.h"

/* Same registers as the (f32, f32, f32, unsigned long, s32, s32, f32, ...) order used elsewhere: the EE ABI
   numbers float and integer arguments apart. This order is the one the retail argument moves follow. */
extern void func_00455288__pal(f32, f32, unsigned long, s32, s32, f32, f32, s32, s32, unsigned long, f32, f32);

extern s32 D_003DB6E8[];
extern u8 *D_003DB700[];
extern s32 D_003DB718[];

/* Draws one rolling digit column at x, y and advances its animation. It counts up until it has
   stepped count times and shows the wanted character, then pops in large and settles. */
s32 func_004EDAC8(s32 digit, s32 x, s32 y, u8 target_char, s32 min_steps) {
    u8 second_next_char;
    u8 next_char;
    u8 *second_next_text;
    u8 *next_text;
    u8 *text;
    s32 r;
    s32 g;
    s32 b;

    r = 0x78;
    g = 0x78;
    b = 0x78;
    if (D_003DB718[digit] >= 0) {
        f32 fraction;
        f32 fx;
        f32 fy;
        f32 dy;
        f32 u;

        text = D_003DB700[digit];
        second_next_text = &second_next_char;
        next_text = &next_char;
        second_next_char = '3';
        next_char = '2';
        if (text[0] == '8') {
            next_char = text[0] + 1;
            second_next_char = '0';
        } else if (text[0] == '9') {
            second_next_char = '1';
            next_char = '0';
        } else {
            second_next_char = text[0] + 2;
            next_char = text[0] + 1;
        }
        fraction = D_003DB6E8[digit];
        fraction /= 6.0f;
        fx = (f32)x;
        fy = (f32)y;
        func_00455288__pal(fx, fy, ((s32)(fraction * 180.0f) << 24) | (b << 16) | (g << 8) | r,
                      (s32)second_next_text, 1, 2.0f, fraction + fraction, 0, 0, 0x80000000, 0.0f, 0.0f);
        dy = fraction * 20.0f;
        func_00455288__pal(fx, fy + dy, (s32)0xB4000000 | (b << 16) | (g << 8) | r,
                      (s32)next_text, 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
        u = 1.0f - fraction;
        func_00455288__pal(fx, (f32)(y + 20) + dy, ((s32)(u * 180.0f) << 24) | (b << 16) | (g << 8) | r,
                      (s32)D_003DB700[digit], 1, 2.0f, u + u, 0, 0, 0x80000000, 0.0f, 0.0f);
        if (D_003DB6E8[digit] == 6) {
            D_003DB6E8[digit] = 0;
            if (D_003DB700[digit][0] == '9') {
                D_003DB700[digit][0] = '0';
                D_003DB718[digit]++;
            } else {
                D_003DB700[digit][0]++;
            }
        } else {
            D_003DB6E8[digit] += 2;
        }
        if (D_003DB718[digit] == min_steps && *D_003DB700[digit] == target_char && D_003DB6E8[digit] == 2) {
            D_003DB6E8[digit] = 0;
            D_003DB718[digit] = -1;
        }
    } else if (D_003DB718[digit] == -1) {
        f32 fraction;
        f32 fx;
        f32 fy;
        f32 u;

        func_00455288__pal((f32)x, (f32)(y + 10), (s32)0xB4787878,
                      (s32)D_003DB700[digit], 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
        fraction = D_003DB6E8[digit];
        fraction /= 6.0f;
        fx = (f32)(x + 10);
        fy = (f32)(y + 20);
        func_00455288__pal(fx, fy, ((s32)(fraction * 120.0f + 120.0f) << 24) | 0x782D1E,
                      (s32)D_003DB700[digit], 1, 2.0f - fraction + 2.0f, 2.0f - fraction + 2.0f, 4, 0, 0x80000000, 0.0f, 0.0f);
        u = fraction * 3.0f + 2.0f;
        func_00455288__pal(fx, fy, ((s32)(fraction * 120.0f + 120.0f) << 24) | 0x787878,
                      (s32)D_003DB700[digit], 1, u, u, 4, 0, 0x80000000, 0.0f, 0.0f);
        if (D_003DB6E8[digit] == 6) {
            D_003DB718[digit] = -2;
        }
        D_003DB6E8[digit]++;
    } else if (D_003DB718[digit] == -3) {
        func_00455288__pal((f32)x, (f32)(y + 10), (s32)0xB4787878,
                      (s32)D_003DB700[digit], 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
        if (D_003DB6E8[digit] == 6) {
            D_003DB718[digit] = 0;
        }
        D_003DB6E8[digit]++;
    } else {
        func_00455288__pal((f32)x, (f32)(y + 10), (s32)0xB4787878,
                      (s32)D_003DB700[digit], 1, 2.0f, 2.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
    }
    return 0;
}
