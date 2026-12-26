#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct GameSettings {
    int f0, f4, sound_mode;
} GameSettings;
extern GameSettings game_settings[];
extern int av_options_page;
extern char av_options_sound_mode_names[];
extern int D_003D9534[];
extern void snd_queue_command_0b(int);
extern void ui_play_sound(int);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, const char *);
/* Toggle the selected mode and refresh its label. */
void av_options_toggle_sound_mode(int a)
{
    if (a) {
        int b = game_settings[0].sound_mode == 0;
        game_settings[0].sound_mode = b;
        snd_queue_command_0b(b ^ 1);
        ui_play_sound(16);
    }
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D9534[0]), av_options_sound_mode_names + game_settings[0].sound_mode * 48);
}
