#include "common.h"

extern s32 func_L00_006A0428(s32, s32, s32);
extern u32 func_L00_005E8CF8(u32, u32, s32, s32, s32, s32);
extern s32 func_L00_006A0AF8(s32, u8 *);
extern s32 func_L00_006A0BE8(s32, u32);
extern s32 func_L00_0069F6B8(s32, f32, f32);
extern s32 func_L00_006A1230(s32, f32, f32);
extern u32 D_00220D34;

void func_L00_00718A30(u8 *item) {
    u32 col;
    s32 mode;
    s32 v;
    s32 lo;
    s32 hi;
    f32 t;
    f32 w;
    f32 len;

    if (*(s32 *)(item + 4) == 0) {
        return;
    }
    if (*(s32 *)(item + 0x5C) == 0) {
        return;
    }
    col = 0x80D6CBBE;
    if (*(s32 *)(item + 0x14) != 0) {
        func_L00_006A0428(*(s32 *)(item + 0x14), 1, *(s32 *)(item + 4) != 1);
        mode = *(s32 *)(item + 4);
        if (mode == 3) {
            col = 0x80808080;
        } else if (mode == 5) {
            col = func_L00_005E8CF8(0x80D6CBBE, 0x66A6BEFA, 0x25, 1, 0, 1);
        } else if (mode == 6) {
            col = 0x66A6BEFA;
        }
        func_L00_006A0AF8(*(s32 *)(item + 0x14), item + 0x18);
        func_L00_006A0BE8(*(s32 *)(item + 0x14), col);
        func_L00_006A0428(*(s32 *)(item + 0x14), 1, 1);
    }
    v = *(s32 *)(item + 0x70);
    if (*(s32 *)(item + 0x78) < v) {
        v = *(s32 *)(item + 0x78);
    }
    if (v < *(s32 *)(item + 0x74)) {
        v = *(s32 *)(item + 0x74);
    }
    *(s32 *)(item + 0x70) = v;
    func_L00_006A0428(*(s32 *)(item + 0x5C), 1, *(s32 *)(item + 4) != 1);
    if (*(s32 *)(item + 4) == 1) {
        return;
    }
    hi = *(s32 *)(item + 0x78);
    lo = *(s32 *)(item + 0x74);
    t = 1.0f;
    if (lo < hi) {
        t = (f32)(*(s32 *)(item + 0x70) - lo) / (f32)(hi - lo);
    }
    w = *(f32 *)(item + 0x68);
    len = w * t;
    func_L00_0069F6B8(*(s32 *)(item + 0x5C), *(f32 *)(item + 0x60) - w * (1.0f - t) * 0.5f, *(f32 *)(item + 0x64));
    func_L00_006A1230(*(s32 *)(item + 0x5C), len, *(f32 *)(item + 0x6C));
    if (col == 0x80D6CBBE) {
        func_L00_006A0BE8(*(s32 *)(item + 0x5C), D_00220D34);
    } else {
        func_L00_006A0BE8(*(s32 *)(item + 0x5C), col);
    }
}
