#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005AF8B8(s32);
extern void func_L00_005AF9E8(void);
extern s32 func_L00_005CAA20(s32);
extern s32 func_L00_005CAB40(s32);
extern void screen_texture_draw(s32, s32, s32, s32, s32, s32);
extern void func_L00_005CAF90(f32, f32, f32, f32, s32, s32, s32, f32);
extern void func_L00_00679210(s32, u64, s32);
extern s32 level_frame_count;
extern s32 D_0023EAA0[];
extern u8 language_setting[];

// In mode 2, draw an icon and a spinning sprite below it.
void screen_spinner_draw(void) {
    s32 y;
    f32 size;
    f32 top;
    f32 angle;

    func_L00_005AF8B8(0);
    func_L00_00679210(0x42, ((u64)0x8000 << 24) | 0x44, 0);
    func_L00_00679210(0x47, 0x5360B, 0);
    if (D_0023EAA0[0] == 2) {
        y = 0xAC;
        if (language_setting[0] == 4) {
            y = 0xB2;
        }
        size = 272.0f;
        func_L00_00679210(0x47, 0x2004B, 0);
        screen_texture_draw(func_L00_005CAA20(0x7531), 0xDF, y, 0x40, 0x40, 0x80);
        top = (f32)((y + 0x20) * 16);
        angle = (f32)(level_frame_count % 55) * -6.2831855f / 55.0f;
        func_L00_005CAF90(4080.0f, top, size, size, 0x40, 0x40,
                          func_L00_005CAB40(func_L00_005CAA20(0x7532)), angle);
    }
    func_L00_005AF9E8();
}
