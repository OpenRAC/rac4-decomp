#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 prefix[0xC];
    s32 value;
} Config;
extern Config game_settings;
extern s32 av_options_page;
extern void ui_play_sound(s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void gui_element_set_fill_fraction_pal(s32, s32, s32, f32, f32);
/* Adds the step (102 units each) to the setting at +0xC of `game_settings`, clamped to 0 to 1024, and
   redraws its bar; probably a volume. */
void av_options_adjust_group_1_volume(s32 direction)
{
    s32 value;
    s32 first, second;
    if (direction) {
        game_settings.value += (s32)((f32)direction * 102.4f);
        if ((u32)game_settings.value >= 1025U)
            ui_play_sound(4);
        else
            ui_play_sound(17);
        value = game_settings.value;
        if (value >= 1025)
            value = 1024;
        if (value <= -1)
            value = 0;
        game_settings.value = value;
    }
    first = ui_id_offset_pal(&av_options_page, 31);
    second = ui_id_offset_pal(&av_options_page, 32);
    gui_element_set_fill_fraction_pal(first, second, 0, (f32)game_settings.value * 0.0009765625f, 0.0f);
}
