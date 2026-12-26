#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
s32 ui_id_offset(s32 *arg0, s32 arg1);
extern const char *text_get(s32);
extern s32 gui_element_set_text(s32, u32);
extern s32 difficulty_menu_gui;
typedef struct DifficultyMenuScreen {
    s32 f0, selected_row, flags;
    char padC[0x10];
} DifficultyMenuScreen;
typedef struct DifficultyMenuRow {
    char pad[0x10];
    s32 description_text, f14;
} DifficultyMenuRow;
extern DifficultyMenuScreen difficulty_menu_screens[];
extern DifficultyMenuRow difficulty_menu_entries[];

/* Refresh the current entry's localized label and clear its pending bit. */
void difficulty_menu_show_selected(void)
{
    DifficultyMenuScreen *p = difficulty_menu_screens + gui_context_current();
    if (p->selected_row >= 0) {
        s32 handle = ui_id_offset(&difficulty_menu_gui, 5);
        gui_element_set_text(handle, (u32)text_get(difficulty_menu_entries[p->selected_row].description_text));
        p->flags &= ~1;
    }
}
