#include "common.h"

typedef struct {
    s32 flags;
    u8 pad4[0xE0];
    s32 duration;
    s32 active;
} Entry;

extern Entry D_0032FC98[];
extern f32 D_003ADDC0[];
extern s32 D_0021E8A4, D_0021E8A8;
extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32);
extern s32 func_L01_005DBD68(s32);
extern s32 func_L00_0069D318(s32, u32);
extern s32 func_L00_0069C530(s32, f32 *, f32 *);
extern s32 func_L00_0069BFD8(s32, f32);
extern s32 func_L00_0069C090(s32, f32);
extern s32 func_L00_006A0070(s32, f32, f32);
extern void func_L00_00625838(s32, s32, s32);

/* Set the display duration and fit the indicator to the current viewport. */
void func_L01_005EB1E0(s32 index, u32 value, s32 duration)
{
    s32 saved, mode;
    f32 x, y;

    if (D_0021E8A4 != 1) return;
    saved = func_00505B20();
    func_00505AD8(index);
    mode = func_L01_005DBD68(index);
    if (duration < 0) duration = 300;
    D_0032FC98[index].duration = duration;
    D_0032FC98[index].flags |= 0x10;
    func_L00_0069D318(0xE000C, 0);
    func_L00_0069D318(0xE000C, value);
    x = 0.0f;
    y = 0.0f;
    func_L00_0069C530(0xE000C, &x, &y);
    if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
        func_L00_0069C090(0xE000C, 0.5f);
    } else if (D_0021E8A4 == 1) {
        f32 left = 0.5f;
        f32 top = 0.5f;

        switch (mode) {
        case 2:
            top = 0.95f - y * 0.5f;
            break;
        case 3:
            top = 0.45f - y * 0.5f;
            break;
        case 4:
            left = 0.25f;
            top = 0.45f - y * 0.5f;
            break;
        }
        func_L00_0069BFD8(0xE000C, left);
        func_L00_0069C090(0xE000C, top);
    } else {
        func_L00_0069C090(0xE000C, 0.95f - y * 0.5f);
    }
    func_L00_006A0070(0xE000C, D_003ADDC0[mode], y);
    if (D_0032FC98[index].active) {
        func_L00_00625838(index, 0, 0xE000C);
    }
    func_00505AD8(saved);
}
