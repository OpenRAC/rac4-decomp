/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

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
extern s32 func_L00_005C9620(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_element_set_color_level(s32, s32);
extern s32 gui_element_set_scale_level(s32, f32, f32);
extern void command_menu_place(s32);

s32 command_menu_button_widget_offsets_l41[4] = {6, 9, 8, 7};
s32 D_L41_00221388[4] = {0, 0, 0, 0};

/* Reset all four rows for this slot, then restore the previous selection. */
void command_menu_reset(s32 index)
{
    CommandMenuResetEntry *row;
    s32 *addp = command_menu_button_widget_offsets_l41;
    s32 saved;
    s32 which;
    s32 i;
    f32 scale;
    s32 base;

    saved = gui_context_current();
    gui_context_select(index);
    which = func_L00_005C9620(index);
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
        gui_element_set_scale_level(command_menu_root_ids_l41[which] + *addp, command_menu_element_scales[which], command_menu_element_scales[which] * scale);
        row += 1;
        addp += 1;
        i -= 1;
    } while (i >= 0);
    D_L41_00221388[index] = 0;
    command_menu_place(index);
    gui_context_select(saved);
}
