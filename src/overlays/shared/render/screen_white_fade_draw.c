/* cflags: @divpad */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x150];
    s16 width;
    s16 height;
} DisplaySettings;

extern DisplaySettings display_settings;

extern f32 func_00591C90(f32);
extern void func_0054B628(s32, s32, s32, s32, unsigned long);
extern void func_0046CE80(u8 *);

/* While the linked moby is gone or a flag is clear, draws a white full-screen rectangle that
   fades in from frame 105 over 15 frames, then runs the normal update. */
void screen_white_fade_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *linked = *(u8 **)(vars + 0x18);

    if (linked == NULL || linked[0x20] == 0xFE || linked[0x20] == 0xFD || *(s32 *)(vars + 0x1C) == 0) {
        s32 frames = *(s32 *)(vars + 0x4);
        if (frames >= 0x6A) {
            f32 progress = (f32)(frames - 0x69)
/ 15.0f;
            f32 eased = func_00591C90(progress);
            s32 color = eased * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            func_0054B628(0, display_settings.height, 0, display_settings.width, color);
        }
    }
    func_0046CE80(moby);
}
