#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 challenge_menu_screens[];
extern s32 challenge_menu_gui;

s32 gui_context_current(void);
s32 ui_id_offset(const s32 *arg0, s32 arg1);
const char *text_get(s32 arg0);
s32 gui_element_set_text(s32 handle, u32 value);

/* Shows the description and second text of the selected challenge and clears dirty bit 2. */
void level_challenge_menu_show_details(void)
{
    s32 object;
    s32 auxiliary;
    s32 index;
    s32 pointer;
    s32 entry;
    s32 first;
    const char *text;

    object = (s32)(challenge_menu_screens + gui_context_current() * 0x103C);
    auxiliary = object + 0xF90;
    index = *(s32 *)(auxiliary + 0x54);
    if (index < 0) {
        pointer = 0;
    } else {
        pointer = *(s32 *)(auxiliary + 0x34) + index * 0x18;
    }
    entry = *(s32 *)(pointer + 8);
    first = ui_id_offset(&challenge_menu_gui, 0x10);
    text = text_get(*(s32 *)(entry + 8));
    gui_element_set_text(first, (u32)text);
    first = ui_id_offset(&challenge_menu_gui, 0x13);
    gui_element_set_text(first, (u32)(entry + 0xD));
    *(s32 *)(object + 8) &= -3;
}
