/* cflags: -fno-sched-interblock */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 *hero_pointers[10];
extern s32 game_frame_count;
extern s32 hero_size_effect_percent_text;
extern char hero_size_effect_percent_format[];
extern char hero_size_effect_time_text[];
extern char hero_size_effect_time_format[];
extern void gui_context_select(s32);
extern const char *text_get(s32 id);
extern s32 gui_element_set_text_level_pal(s32, const char *);
extern void hud_popup_show_time_default(s32 a0, const char *a1, s32 a2);
extern s32 libc_sprintf(char *destination, const char *format, ...);

void hero_size_effect_draw_hud(u8 *moby) {
    f32 *vars = *(f32 **)(moby + 0xAC);
    s32 i;
    s32 total_seconds;
    s32 r;
    f32 k200 = 200.0f;
    f32 half = 0.5f;
    f32 percent_scale = 100.0f;

    u8 **hero_slot = hero_pointers;
    u8 *hero = *hero_slot;

    for (i = 0; i < 10; hero_slot++, i++, hero = *hero_slot) {
        if (hero != 0) {
        gui_context_select(i);
        total_seconds = game_frame_count;
        r = total_seconds % 200;
        if ((f32)r / k200 < half) {
            gui_element_set_text_level_pal(0xE0007, text_get(0x3510));
            libc_sprintf((char *)&hero_size_effect_percent_text, hero_size_effect_percent_format, (s32)(vars[0] * percent_scale));
            gui_element_set_text_level_pal(0xE0008, (char *)&hero_size_effect_percent_text);
        } else {
            s32 frames = *(s32 *)(*(u8 **)(*(u8 **)((u8 *)vars + 0xC) + 0xAC) + 0xAC);
            hud_popup_show_time_default(0, text_get(0x255D), frames);
            total_seconds = frames / 50;
            libc_sprintf(hero_size_effect_time_text, hero_size_effect_time_format, total_seconds / 60, total_seconds - total_seconds / 60 * 60, (frames - total_seconds * 50) * 2);
            gui_element_set_text_level_pal(0xE0008, hero_size_effect_time_text);
        }
        }
    }
}
