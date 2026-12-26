#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 screen_effects_init_flags;
extern s32 D_0021DF10;
extern s32 vram_frame_buffer_address_short[];
extern s32 screen_blur_history_buffer;
extern s32 screen_blur_capture_buffer;
extern s32 screen_blur_source_address;
extern s32 vram_reserve(s32 *p, s32 n);
extern void screen_effects_build_alpha_ramp(void);
extern void screen_blur_build_list(void);
extern void screen_effects_update_enabled(void);
extern void level_render_settings_apply(void);

// Fills a 16-byte record with 0x37E000, stores three queries into globals, runs four setup calls and sets bit 2 of `screen_effects_init_flags`.
void screen_blur_init(void) {
    s32 buf[4];

    buf[0] = 0x37E000;
    screen_blur_history_buffer = vram_reserve(buf, 0x40000);
    screen_blur_capture_buffer = vram_reserve(buf, 0x40000);
    D_0021DF10 = vram_reserve(buf, 0x400);
    screen_blur_source_address = vram_frame_buffer_address_short[0];
    level_render_settings_apply();
    screen_effects_build_alpha_ramp();
    screen_blur_build_list();
    screen_effects_update_enabled();
    screen_effects_init_flags |= 4;
}
