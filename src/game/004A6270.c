/* cflags: -O2 -G8 */
#include "common.h"

#include "pal/menu_context.h"
#include "ui_object.h"

typedef struct {
    u8 pad0[0x14];
    f32 value;
    u8 pad18[0x18];
    char label[0x14];
    s32 dirty;
    s32 timer;
    u8 pad4C[4];
} Bar;

extern Bar D_00307F68[];
extern s32 D_00221628;
extern s32 D_00221630;
extern s32 D_0021EDD4;

extern s32 func_00497810(u32);
extern void func_00501638(s32 *, s32, s32);
extern s32 func_00505238(s32, u32);
extern s32 func_00506508(u32, s32, s32);
extern u32 func_004989C0(s32, s32);
extern s32 func_005056C8(s32, s32, s32, s32, s32);
extern s32 func_00505118(u32, f32 *, f32 *, f32 *, f32 *);
extern s32 func_00504840(u32, f32, f32, f32, f32);
extern void func_00497AE0(u32, u32, u32, f32, f32);
extern s32 func_00505DD0(u32, s32);
extern s32 func_00505B70(s32, s32);

void func_004A6270(void)
{
    s32 ctx = func_00505B20();
    Bar *bar = &D_00307F68[ctx];
    u32 top, bottom;
    f32 left, y, right, base;

    switch (func_00497810(ctx)) {
    case 0:
        func_00501638(&D_00221628, 7, -1);
        func_00501638(&D_00221630, 10, -1);
        func_00505238(func_004A1A60(&D_00221628, 14), (u32)bar->label);
        break;
    case 1:
        func_00501638(&D_00221628, 7, -1);
        func_00501638(&D_00221630, 11, -1);
        func_00505238(func_004A1A60(&D_00221628, 14), (u32)bar->label);
        break;
    case 2:
        func_00501638(&D_00221628, 8, -1);
        func_00501638(&D_00221630, 10, -1);
        break;
    case 3:
        func_00501638(&D_00221628, 8, -1);
        func_00501638(&D_00221630, 11, -1);
        break;
    case 4:
        func_00501638(&D_00221628, 9, -1);
        func_00501638(&D_00221630, 12, -1);
        break;
    }
    func_00506508(func_004A1A60(&D_00221628, 2), 8, 1);
    func_00506508(func_004A1A60(&D_00221628, 3), 2, 1);
    func_00506508(func_004A1A60(&D_00221630, 2), 8, 1);
    func_00506508(func_004A1A60(&D_00221630, 3), 2, 1);
    if (D_0021EDD4 != 1) {
        bottom = func_004989C0(ctx, 0);
        top = func_004989C0(ctx, 2);
        func_005056C8(func_004A1A60(&D_00221628, 10), top, bottom, top, bottom);
        if (bar->value >= 100.0f) {
            func_00505118(func_004A1A60(&D_00221628, 6), &left, &y, &right, &base);
            func_00504840(func_004A1A60(&D_00221628, 6), left, y, right - 0.03f, base);
        }
    }
    func_00497AE0(func_004A1A60(&D_00221628, 6), func_004A1A60(&D_00221628, 8), 0, 1.0f, 0.0f);
    func_00497AE0(func_004A1A60(&D_00221628, 6), func_004A1A60(&D_00221628, 7), 0, 1.0f, 0.0f);
    func_00497AE0(func_004A1A60(&D_00221630, 6), func_004A1A60(&D_00221630, 8), 0, 1.0f, 0.0f);
    func_00497AE0(func_004A1A60(&D_00221630, 6), func_004A1A60(&D_00221630, 7), 0, 1.0f, 0.0f);
    func_00506B70(func_004A1A60(&D_00221628, -1));
    func_00505DD0(func_004A1A60(&D_00221628, -1), D_00221628);
    func_00505DD0(func_004A1A60(&D_00221628, -1), D_00221630);
    func_00505B70(8, func_004A1A60(&D_00221628, -1));
}
