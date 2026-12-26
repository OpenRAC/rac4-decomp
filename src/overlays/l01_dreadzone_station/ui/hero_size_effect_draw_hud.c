/* cflags: -fno-sched-interblock */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *hero_pointers[];
extern s32 game_frame_count;
extern s32 hero_size_effect_percent_text;
extern char hero_size_effect_percent_format[];
extern char hero_size_effect_time_text[];
extern char hero_size_effect_time_format[];
extern s32 gui_context_select(s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text_level(s32, u32);
extern void hud_popup_show_time_default(s32, s32, s32);
extern s32 libc_sprintf(char *destination, const char *format, ...);

/* Draws the size effect's HUD for every hero, alternating every two seconds of a four second
   cycle between the percentage filled and a time shown as minutes, seconds and hundredths (60
   frames a second). */
void hero_size_effect_draw_hud(u8 *moby) {
    f32 *vars = *(f32 **)(moby + 0xAC);
    s32 i;
    s32 total_seconds;
    f32 cycle_frames = 240.0f;
    f32 half = 0.5f;
    f32 percent_scale = 100.0f;

    u8 **hero_slot = hero_pointers;
    u8 *hero = *hero_slot;

    for (i = 0; i < 10; hero_slot++, i++, hero = *hero_slot) {
        if (hero != 0) {
            gui_context_select(i);
            if ((f32)(game_frame_count % 240) / cycle_frames < half) {
                gui_element_set_text_level(0xE0007, text_get(0x3510));
                libc_sprintf((char *)&hero_size_effect_percent_text, hero_size_effect_percent_format, (s32)(vars[0] * percent_scale));
                gui_element_set_text_level(0xE0008, (s32)&hero_size_effect_percent_text);
            } else {
                s32 frames = *(s32 *)(*(u8 **)(*(u8 **)((u8 *)vars + 0xC) + 0xAC) + 0xAC);
                hud_popup_show_time_default(0, text_get(0x255D), frames);
                total_seconds = frames / 60;
                libc_sprintf(hero_size_effect_time_text, hero_size_effect_time_format, total_seconds / 60, total_seconds - total_seconds / 60 * 60, (frames - total_seconds * 60) * 100 / 60);
                gui_element_set_text_level(0xE0008, (s32)hero_size_effect_time_text);
            }
        }
    }
}
