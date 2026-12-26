#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

s32 screen_blur_history_buffer = 0;
s32 screen_blur_capture_buffer = 0;
s32 screen_blur_source_address = 0;
extern s32 D_0021DF98;
extern s32 D_001DFD74[];
extern s32 screen_effects_init_flags;
extern s32 vram_reserve(s32 *, s32);
extern void level_render_settings_apply(void);
extern void screen_effects_build_alpha_ramp(void);
extern void screen_blur_build_list(void);
extern void screen_effects_update_enabled(void);

// Carves three buffers out of the 0x37E000 arena, records them, runs the
// init steps and sets bit 2 of `screen_effects_init_flags`.
void screen_blur_init(void) {
    s32 cur;

    cur = 0x37E000;
    screen_blur_history_buffer = vram_reserve(&cur, 0x40000);
    screen_blur_capture_buffer = vram_reserve(&cur, 0x40000);
    D_0021DF98 = vram_reserve(&cur, 0x400);
    screen_blur_source_address = D_001DFD74[0];
    level_render_settings_apply();
    screen_effects_build_alpha_ramp();
    screen_blur_build_list();
    screen_effects_update_enabled();
    screen_effects_init_flags |= 4;
}
