#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct State {
    u8 pad[16];
    s32 volume;
} State;
extern State game_settings;
extern s32 av_options_page;
extern void ui_play_sound(s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void gui_element_set_fill_fraction_pal(s32, s32, s32, f32, f32);
/* Adds the step (102 units each) to the setting at +0x10 of `game_settings`, clamped to 0 to 1024,
   and redraws its bar; probably a volume. */
void av_options_adjust_shared_volume(s32 delta)
{
    s32 a, b;
    if (delta) {
        game_settings.volume = (s32)((u32)game_settings.volume + (u32)(s32)((f32)delta * 102.4f));
        if ((u32)game_settings.volume > 1024)
            ui_play_sound(4);
        else
            ui_play_sound(17);
        game_settings.volume = game_settings.volume > 1024 ? 1024 : game_settings.volume;
        game_settings.volume = game_settings.volume < 0 ? 0 : game_settings.volume;
    }
    a = ui_id_offset_pal(&av_options_page, 28);
    b = ui_id_offset_pal(&av_options_page, 29);
    gui_element_set_fill_fraction_pal(a, b, 0, (f32)game_settings.volume * (1.0f / 1024.0f), 0.0f);
}
