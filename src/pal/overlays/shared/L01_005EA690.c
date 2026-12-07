#include "common.h"

typedef struct {
    u8 pad0[0x4];
    s32 x4;
    f32 x8;
    f32 xC;
    u8 pad10[0x24 - 0x10];
    s32 x24;
} Type1;

extern Type1 D_0032FC70;

extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32 a);
extern s32 func_00506000(s32 handle, s32 enabled);
extern s32 func_L00_0069D318(s32 handle, u32 value);
extern s32 func_L00_0069D6C0(s32 handle, u32 value);
extern s32 func_L00_0069D408(s32 handle, u32 value);
extern s32 func_L00_0069C7A8(s32 handle, u32 value);
extern s32 func_L00_006A0070(s32 handle, f32 a, f32 b);

/* Under context 4, if value is non-zero, enable handle 0xE0001, fill D_0032FC70 and set the handle's parameters; restore the context. */
void func_L01_005EA690(s32 value, s32 index, f32 scale) {
    s32 saved = func_00505B20();

    func_00505AD8(4);
    if (value != 0) {
        func_00506000(0xE0001, 1);
        D_0032FC70.x8 = 2.0f;
        D_0032FC70.x4 = index;
        D_0032FC70.x24 |= 1;
        D_0032FC70.xC = scale;
        func_L00_0069D318(0xE0001, value);
        func_L00_0069D6C0(0xE0001, 1);
        func_L00_0069D408(0xE0001, index);
        func_L00_0069C7A8(0xE0001, 0x40000000);
        func_L00_006A0070(0xE0001, scale, scale);
    }
    func_00505AD8(saved);
}
