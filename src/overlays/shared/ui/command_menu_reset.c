/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 command;
    s32 label;
    s32 icon;
    s32 f10;
    u8 f14;
    u8 pad15[3];
} CommandMenuResetEntry;

extern CommandMenuResetEntry command_menu_entries_l41[][4];
extern s32 command_menu_root_ids_l41[];
extern f32 command_menu_element_scales[];
extern s32 ui_player_set_weapon_override_level(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_element_set_color_level(s32, s32);
extern s32 func_L00_0069C890(s32, f32, f32);
extern void command_menu_place(s32);

s32 command_menu_button_widget_offsets[4] = {6, 9, 8, 7};
s32 command_menu_press_amounts[4] = {0, 0, 0, 0};

/* Reset all four rows for this slot, then restore the previous selection. */
void command_menu_reset(s32 index)
{
    CommandMenuResetEntry *row;
    s32 *addp = command_menu_button_widget_offsets;
    s32 saved;
    s32 which;
    s32 i;
    f32 scale;
    s32 base;

    saved = gui_context_current();
    gui_context_select(index);
    which = ui_player_set_weapon_override_level(index);
    row = command_menu_entries_l41[index];
    scale = 1.33333f;
    i = 3;
    do {
        base = command_menu_root_ids_l41[which];
        row->enabled = 0;
        row->command = 0;
        row->label = 0;
        row->icon = 0;
        row->f10 = 0;
        row->f14 = 0;
        gui_element_set_color_level(base + *addp, 0x80D0D0D0);
        func_L00_0069C890(command_menu_root_ids_l41[which] + *addp, command_menu_element_scales[which], command_menu_element_scales[which] * scale);
        row += 1;
        addp += 1;
        i -= 1;
    } while (i >= 0);
    command_menu_press_amounts[index] = 0;
    command_menu_place(index);
    gui_context_select(saved);
}
