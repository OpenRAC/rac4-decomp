#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    u8 prefix[0x2F10];
    s32 category;
} Player;
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32);
extern void ui_play_sound(s32);
extern s32 pause_menu_format_invert_pitch_row(s32);
extern s32 control_layout[];
extern s32 player_control_options[][4], camera_invert_pitch[][10];
/* Flips the on/off option held in `camera_invert_pitch` for the current character's layout, copies it to
   the current player's live setting, plays menu sound 16 and redraws the row. */
s32 controls_menu_toggle_invert_pitch(void)
{
    s32 player = gui_context_current();
    s32 character = local_hero_get(player)->category;
    s32 layout = control_layout[character];
    s32 *saved = &camera_invert_pitch[layout][character];
    s32 *live = &player_control_options[layout][player];
    s32 value = (*saved & 1) ^ 1;
    *saved = value;
    *live = value;
    ui_play_sound(16);
    return pause_menu_format_invert_pitch_row(player);
}
