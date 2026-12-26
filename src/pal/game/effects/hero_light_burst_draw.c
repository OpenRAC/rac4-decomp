/* cflags: @divpad */
/* PAL version of func_00428D00: frame counts for 50 Hz. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    s16 unk152;
} Display;

extern Display display_settings;
extern f32 math_square(f32);
extern f32 math_ease_out_quad(f32);
extern void draw_screen_rect(s32, s32, s32, s32, unsigned long);
extern void hero_light_burst_draw_arcs_ntsc(u8 *);
extern void hero_light_burst_draw_motes(u8 *);

/* Draw callback of the light burst: fades a full-screen rectangle in while it charges or near
   the start of the next phase, then draws the rest of the effect. */
void hero_light_burst_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (*(s32 *)(vars + 0x18) == 0) {
        if (moby[0x20] == 2) {
            f32 t = math_square(1.0f - (f32)*(s32 *)(vars + 0x4) / 50.0f);
            s32 c = t * 128.0f;
            c = (c << 24) | 0xFFFFFF;
            draw_screen_rect(0, display_settings.unk152, 0, display_settings.unk150, c);
            hero_light_burst_draw_arcs_ntsc(moby);
        } else {
            s32 f = *(s32 *)(vars + 0x4);
            if (f >= 0x58) {
                f32 x = (f32)(f - 0x57) / 12.0f;
                f32 t = math_ease_out_quad(x);
                s32 c = t * 128.0f;
                c = (c << 24) | 0xFFFFFF;
                draw_screen_rect(0, display_settings.unk152, 0, display_settings.unk150, c);
            }
        }
    }
    hero_light_burst_draw_motes(moby);
}
