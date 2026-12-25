#include "common.h"
typedef struct {
    char pad[0x14];
    f32 x, y, w, h;
    u8 active;
    char gap[7];
    s32 choice;
    char rest[0x1D0];
} State;
extern State D_00307354[];
extern void func_004A0928(s32), func_004A0490(s32, f32 *, f32 *, f32 *, f32 *), func_004A0560(s32, s32, f32 *, f32 *, f32 *, f32 *), func_0049DD20(s32, s32, f32, f32, f32, f32), func_0049CCF8(s32, s32, s32, f32, f32, f32, f32);
/* Stores a list's center, width and row height and, if its header image is on, lays it out
   again. */
void func_004A0398(s32 context, f32 x, f32 y, f32 width, f32 row_height)
{
    f32 c, d;
    State *list = D_00307354 + context;
    list->x = x;
    list->y = y;
    list->w = width;
    list->h = row_height;
    if (list->active) {
        func_004A0928(context);
        func_004A0490(context, &x, &y, &c, &d);
        func_0049DD20(context, 0, x, y, c, d);
        func_004A0560(context, list->choice, &x, &y, &c, &d);
        func_0049CCF8(context, 0, 0, x, y, c, d);
    }
}
