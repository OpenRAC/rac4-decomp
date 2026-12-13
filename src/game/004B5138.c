/* cflags: -ffast-math */
#include "common.h"
extern s32 D_00221758;
typedef struct {
    s32 unknown00;
    s32 phase;
    f32 current;
    f32 target;
    s32 f10;
    s32 color;
    u8 pad18[8];
    f32 progress;
    u8 unknown24;
    u8 flag25;
    u8 pad26[2];
    s32 f28;
    u8 update;
    u8 pad2D[3];
    f32 accumulator;
    s32 f34;
} D_00309840_t;
extern D_00309840_t D_00309840[];

/* PAL reconstruction adapted from the retained 004B5138 attempt. */
extern s32 func_00453C68(s32 color, s32 target, f32 blend);
extern f32 func_00475710(f32 value, f32 lower, f32 upper);
extern void func_00497AE0(s32 first, s32 second, s32 third, f32 value, f32 bias);
extern s32 func_00505328(s32 handle, u32 value);

void func_004B5138(void)
{
    s32 color;
    color = func_00453C68(D_00309840[0].color, 0x80FFFFFF, func_00475710((f32)D_00309840[0].f28, 15.0f, 30.0f));
    func_00505328(func_004A1A60(&D_00221758, 4), color);
    func_00497AE0(func_004A1A60(&D_00221758, 3), func_004A1A60(&D_00221758, 5), D_00309840[0].f34,
                  D_00309840[0].target < D_00309840[0].current ? D_00309840[0].target : D_00309840[0].current, 0.0f);
    func_00497AE0(func_004A1A60(&D_00221758, 3), func_004A1A60(&D_00221758, 4), D_00309840[0].f34,
                  D_00309840[0].target > D_00309840[0].current ? D_00309840[0].target : D_00309840[0].current, 0.0f);
}
