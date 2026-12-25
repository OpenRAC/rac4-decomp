#include "common.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[0x20C - 0x78];
    s32 x20C;
    u8 pad210[0x218 - 0x210];
    s32 x218;
} Arena;

extern Arena scripted_scene;
extern int draw_callbacks;

extern void func_L00_00597628(s32, s32, s32, s32);
extern void func_L01_0052F008(s32, s32);
extern void func_00449A28(void *, void (*)(), s32);
extern void func_L01_005310B0();

void func_L01_00531460(void) {
    Arena *a;
    s32 obj;
    s32 arg;

    func_L00_00597628(3, 0x7D, 0, 0);
    func_L00_00597628(4, 0x7D, 0, 0);
    a = &scripted_scene;
    obj = a->x218;
    arg = a->x20C;
    if (a->x74 >= 0xACB && a->x74 < 0xB15) {
        func_L01_0052F008(obj, 0);
        func_00449A28(&draw_callbacks, func_L01_005310B0, arg);
    }
    if (a->x74 >= 0xB12 && a->x74 < 0xB61) {
        func_00449A28(&draw_callbacks, func_L01_005310B0, arg);
        func_L01_0052F008(obj, 1);
    }
    if (a->x74 >= 0xB61 && a->x74 < 0xBA0) {
        func_L01_0052F008(obj, 2);
        func_00449A28(&draw_callbacks, func_L01_005310B0, arg);
    }
    if (a->x74 >= 0xBA0 && a->x74 < 0xBD8) {
        func_L01_0052F008(obj, 3);
        func_00449A28(&draw_callbacks, func_L01_005310B0, arg);
    }
    if (a->x74 >= 0xBFC && a->x74 < 0xC16) {
        func_L01_0052F008(obj, 5);
        func_00449A28(&draw_callbacks, func_L01_005310B0, arg);
    }
    if (a->x74 >= 0xC16 && a->x74 < 0xC2C) {
        func_L01_0052F008(obj, 6);
        func_00449A28(&draw_callbacks, func_L01_005310B0, arg);
    }
}
