#include "common.h"

extern s32 D_00381550[];
extern f32 D_00381580[];
extern s32 func_L00_0061E468(void);
extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32);
extern s32 func_L00_0069C340(s32, f32 *, f32 *);
extern s32 func_L00_0069BED8(s32, f32, f32);

void func_L41_0040E150(s32 arg0) {
    s32 idx = func_L00_0061E468();

    if (idx != 2) {
        f32 buf[2];
        s32 saved;
        idx = idx * 4;
        saved = func_00505B20();
        func_00505AD8(arg0);
        func_L00_0069C340(*(s32 *)((u8 *)D_00381550 + idx), &buf[0], &buf[1]);
        func_L00_0069BED8(*(s32 *)((u8 *)D_00381550 + idx), buf[0], 0.0f);
        func_L00_0069BED8(0xA0001, 0.15f, *(f32 *)((u8 *)D_00381580 + idx) + 0.055f);
        func_00505AD8(saved);
    }
}
