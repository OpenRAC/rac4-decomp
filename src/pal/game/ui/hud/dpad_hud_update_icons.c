#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 dpad_hud_states[];
extern s32 dpad_hud_slot_elements[];
extern s32 dpad_commands[];
extern s32 notice_types[];
extern s32 dpad_hud_widgets;
extern s32 gui_context_current_pal(void);
extern s32 dpad_hud_is_direction_disabled(s32);
extern s32 ui_id_offset_pal(const s32 *, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_image_index(s32, u32);

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* In single player, sets the icon of each of the four d-pad entries from its command type, or
   shows or hides it by its flag for entries reported by `dpad_hud_is_direction_disabled`. */
void dpad_hud_update_icons(void)
{
    s32 index = gui_context_current_pal();
    s32 *record;
    s32 *entries;
    s32 *values;
    s32 *params;
    s32 i;
    record = (s32 *)((u32)dpad_hud_states + (u32)index * 0x64);
    if (is_online_game != 0 || D_0021EE58 != 0) {
        return;
    }
    entries = (s32 *)address((u32)dpad_hud_slot_elements, 8);
    values = dpad_commands;
    params = record + 0xA;
    for (i = 0; i < 4; i++) {
        if (dpad_hud_is_direction_disabled(i) != 0) {
            gui_element_set_visible(ui_id_offset_pal(&dpad_hud_widgets, entries[0]), params[0] != 0);
        } else {
            s32 value = values[0];
            u32 *resource = (u32 *)((u32)notice_types + ((u32)value << 5));
            s32 handle = ui_id_offset_pal(&dpad_hud_widgets, entries[0]);
            gui_element_set_image_index(handle, *resource);
            gui_element_set_visible(ui_id_offset_pal(&dpad_hud_widgets, entries[0]), 1);
        }
        entries += 3;
        values += 3;
        params++;
    }
}
