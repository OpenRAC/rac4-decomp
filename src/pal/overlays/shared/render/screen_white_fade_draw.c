/* cflags: @divpad */
/* PAL version of func_L01_0046CF50: frame counts for 50 Hz. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    s16 unk152;
} Display;

extern Display display_settings;
extern f32 math_ease_out_quad_pal(f32);
extern void draw_screen_rect_pal(s32, s32, s32, s32, unsigned long);
extern void area_fx_glows_draw(u8 *);

/* While the linked moby is gone or a flag is clear, draws a white full-screen rectangle that
   fades in from frame 87 over 12 frames, then runs the normal update. */
void screen_white_fade_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *linked = *(u8 **)(vars + 0x18);

    if (linked == NULL || linked[0x20] == 0xFE || linked[0x20] == 0xFD || *(s32 *)(vars + 0x1C) == 0) {
        s32 frames = *(s32 *)(vars + 0x4);
        if (frames >= 0x58) {
            f32 progress = (f32)(frames - 0x57)
/ 12.0f;
            f32 eased = math_ease_out_quad_pal(progress);
            s32 color = eased * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            draw_screen_rect_pal(0, display_settings.unk152, 0, display_settings.unk150, color);
        }
    }
    area_fx_glows_draw(moby);
}
