#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Cycles the selected slot setting and refreshes its dependent labels. */
typedef struct {
    char pad[0x2F10];
    s32 slot;
} Player;
extern s32 control_layout[];
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32);
extern void ui_play_sound(s32);
extern void pause_menu_format_control_layout_row(s32), pause_menu_format_invert_yaw_row(s32), pause_menu_format_invert_pitch_row(s32), pause_menu_format_percent_row(s32), pause_menu_format_toggle_row(s32);
/* Steps the current player's character to the next of three settings (probably control layouts),
   plays menu sound 16 and redraws the five option rows. */
void controls_menu_cycle_layout(void)
{
    s32 player = gui_context_current();
    s32 *layout = &control_layout[local_hero_get(player)->slot];
    *layout = (*layout + 1) % 3;
    ui_play_sound(16);
    pause_menu_format_control_layout_row(player);
    pause_menu_format_invert_yaw_row(player);
    pause_menu_format_invert_pitch_row(player);
    pause_menu_format_percent_row(player);
    pause_menu_format_toggle_row(player);
}
