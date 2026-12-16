#include "common.h"

extern s32 D_00221728;
extern s32 D_003D92D0[];
extern s32 D_00309650[];

extern s32 func_004A1A60(s32 *group, s32 item);
extern s32 func_00504238(s32 handle, f32 x, f32 y);
extern s32 func_00504550(s32 handle, f32 *x, f32 *y);
extern s32 func_00504648(s32 handle, f32 *x, f32 *y);
extern s32 func_00505118(u32 handle, s32 x1, s32 y1, s32 x2, s32 y2);
extern s32 func_00504F68(s32 handle, s32 enabled);
extern s32 func_00504840(u32 handle, f32 x1, f32 y1, f32 x2, f32 y2);
extern void func_00497AE0(u32 first, u32 second, u32 third, f32 t, f32 m);

/* Lay out the player panels for the current player count. */
void func_004B1850(void)
{
    f32 size[4];
    f32 x1, y1, x2, y2;
    f32 x, y;
    f32 width;

    func_00504648(func_004A1A60(&D_00221728, 3), &size[0], &size[1]);
    func_00504648(func_004A1A60(&D_00221728, 0x1F), &size[2], &size[1]);
    width = size[0] + size[0] + size[2];
    func_00504648(func_004A1A60(&D_00221728, D_003D92D0[1]), &size[1], &size[3]);
    func_00505118(func_004A1A60(&D_00221728, 1), (s32)&x1, (s32)&y1, (s32)&x2, (s32)&y2);
    if (D_00309650[1] > 0) {
        x1 -= width;
        func_00504550(func_004A1A60(&D_00221728, 0x1A), &x, &y);
        func_00504238(func_004A1A60(&D_00221728, 0x1A), x - width, y);
    }
    if (D_00309650[1] >= 2) {
        x2 += width;
        func_00504550(func_004A1A60(&D_00221728, 0x1B), &x, &y);
        func_00504238(func_004A1A60(&D_00221728, 0x1B), x + width, y);
    }
    func_00504840(func_004A1A60(&D_00221728, 1), x1, y1, x2, y2);
    func_00504F68(func_004A1A60(&D_00221728, 0x1D), D_00309650[1] >= 3);
    func_00504F68(func_004A1A60(&D_00221728, 0x1C), D_00309650[1] >= 4);
    switch (D_00309650[1]) {
    case 1:
        func_00505118(func_004A1A60(&D_00221728, 3), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        func_00505118(func_004A1A60(&D_00221728, 0x21), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        func_00504840(func_004A1A60(&D_00221728, D_003D92D0[1]), x1, y1, x2, y2);
        func_00504550(func_004A1A60(&D_00221728, D_003D92D0[4]), &size[1], &y);
        func_00504550(func_004A1A60(&D_00221728, 0x1F), &x, &size[1]);
        func_00504238(func_004A1A60(&D_00221728, D_003D92D0[4]), x, y);
        break;
    case 2:
        func_00505118(func_004A1A60(&D_00221728, 3), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        func_00505118(func_004A1A60(&D_00221728, 0x21), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        func_00504840(func_004A1A60(&D_00221728, D_003D92D0[1]), x1, y1, x2, y2);
        func_00504550(func_004A1A60(&D_00221728, D_003D92D0[4]), &size[1], &y);
        func_00504550(func_004A1A60(&D_00221728, 0x1F), &x, &size[1]);
        func_00504238(func_004A1A60(&D_00221728, D_003D92D0[4]), x, y);
        func_00505118(func_004A1A60(&D_00221728, 0x22), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        func_00505118(func_004A1A60(&D_00221728, 0x23), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        func_00504840(func_004A1A60(&D_00221728, D_003D92D0[6]), x1, y1, x2, y2);
        func_00504550(func_004A1A60(&D_00221728, D_003D92D0[9]), &size[1], &y);
        func_00504550(func_004A1A60(&D_00221728, 0x20), &x, &size[1]);
        func_00504238(func_004A1A60(&D_00221728, D_003D92D0[9]), x, y);
        break;
    case 3:
        func_00505118(func_004A1A60(&D_00221728, 3), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        func_00505118(func_004A1A60(&D_00221728, 0x21), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        func_00504840(func_004A1A60(&D_00221728, D_003D92D0[1]), x1, y1, x2, y2);
        func_00504550(func_004A1A60(&D_00221728, D_003D92D0[4]), &size[1], &y);
        func_00504550(func_004A1A60(&D_00221728, 0x1F), &x, &size[1]);
        func_00504238(func_004A1A60(&D_00221728, D_003D92D0[4]), x, y);
        func_00497AE0(func_004A1A60(&D_00221728, 0x22), func_004A1A60(&D_00221728, D_003D92D0[6]), 0,
                      1.0f, 0.0f);
        func_00504550(func_004A1A60(&D_00221728, D_003D92D0[14]), &x, &y);
        func_00504238(func_004A1A60(&D_00221728, D_003D92D0[9]), x, y);
        func_00497AE0(func_004A1A60(&D_00221728, 0x23), func_004A1A60(&D_00221728, D_003D92D0[11]), 0,
                      1.0f, 0.0f);
        func_00504550(func_004A1A60(&D_00221728, D_003D92D0[19]), &x, &y);
        func_00504238(func_004A1A60(&D_00221728, D_003D92D0[14]), x, y);
        break;
    }
}
