#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
typedef struct { s32 a; s32 b; s32 id; } Slot;
typedef struct { s32 value; u8 pad[28]; } Item;
extern Entry dpad_commands[];
extern Slot dpad_hud_slot_elements[];
extern Item notice_types[];
extern s32 dpad_hud_widgets;
extern u8 dpad_hud_states[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 dpad_hud_is_direction_disabled(s32);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);

/* In single player, sets the icon of each of the four d-pad entries from its command type, or
   shows or hides it by its flag for entries reported by `dpad_hud_is_direction_disabled`. */
void dpad_hud_update_icons(void)
{
    s32 *state = (s32 *)(dpad_hud_states + gui_context_current() * 0x64);
    s32 i;

    if (is_online_game != 0)
        return;
    if (D_0021EDD8 != 0)
        return;
    for (i = 0; i < 4; i++) {
        if (dpad_hud_is_direction_disabled(i)) {
            gui_element_set_visible(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].id), state[10 + i] != 0);
        } else {
            Item *icon = &notice_types[dpad_commands[i].a];
            gui_element_set_image_index(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].id), icon->value);
            gui_element_set_visible(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].id), 1);
        }
    }
}
