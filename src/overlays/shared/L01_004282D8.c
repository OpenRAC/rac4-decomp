/* cflags: -fmove-all-movables */
#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s32 visible;
    s32 highlighted;
    u8 pad14[0x1C];
    f32 duration;
} Display;

typedef struct {
    u8 pad0[0xAC];
    Display *display;
} Object;

typedef struct {
    u8 pad0[0x32];
    u8 disabled;
} Options;

extern Options *D_0021DFF0;
extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32);
extern s32 func_00506BA8(u32);
extern s32 func_L00_0061E740(s32);
extern s32 func_L00_0069BED8(s32, f32, f32);
extern void *func_00548D28(s32, s32);
extern s32 func_L00_0069D5D8(s32, u32);
extern s32 func_L00_0069D408(s32, u32);
extern s32 func_00505040(u32, s32);
extern s32 func_00504F68(s32, s32);
extern s32 func_L00_0069D4F0(u32, f32);

/* Center the active display icons in rows and hide the unused entries. */
void func_L01_004282D8(Object *obj, s32 index)
{
    Display *d = obj->display;
    s32 count = 0;
    s32 used = 0;
    s32 saved = func_00505B20();
    s32 i, mode, width, columns;
    f32 centerX, centerY, left, x, y;

    func_00505AD8(index);
    if (!func_00506BA8(0x1D0000)) {
        func_00505AD8(saved);
        return;
    }
    {
        for (i = 2; i < 20; i++) {
            if (i == 13 || i == 14 || i == 18 || i == 19) continue;
            count += (d->visible >> i) & 1;
        }
    }
    if (!count) {
        func_00505AD8(saved);
        return;
    }
    d->duration = 6.0f;
    mode = func_L00_0061E740(index);
    width = mode == 4 ? 4 : 8;
    columns = count;
    if (columns > width) columns = width;
    centerX = 0.5f;
    centerY = 0.4f;
    if (mode == 4) centerX = 0.25f;
    if (mode == 3 || mode == 4) centerY = 0.3f;
    y = centerY;
    left = centerX - ((columns - 1) * 0.05f + (columns - 1) * 0.005f) * 0.5f;
    x = left;
    for (i = 2; i < 20; i++) {
        if (i == 13 || i == 14 || i == 18 || i == 19) continue;
        if ((d->visible >> i) & 1) {
            func_L00_0069BED8(0x1D0001 + used, x, y);
            func_L00_0069D5D8(0x1D0001 + used, *(u16 *)((u8 *)func_00548D28(i, 0) + 0x36));
            if (((d->highlighted >> i) & 1) && !D_0021DFF0->disabled)
                func_L00_0069D408(0x1D0001 + used, 0x80734C00);
            else
                func_L00_0069D408(0x1D0001 + used, 0x80D0D0D0);
            func_00505040(0x1D0001 + used, 1);
            func_00504F68(0x1D0001 + used, 1);
            func_L00_0069D4F0(0x1D0001 + used, 1.0f);
            used++;
            if (used % width == 0) {
                x = left;
                y += 0.07166651f;
            } else {
                x += 0.055f;
            }
        }
    }
    while (used < 20) {
        func_00504F68(0x1D0001 + used, 0);
        used++;
    }
    func_00505AD8(saved);
}
