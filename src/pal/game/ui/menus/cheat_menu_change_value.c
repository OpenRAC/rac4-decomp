/* cflags: -O2 -G8 -Wa,-G0 -fno-gcse */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct CheatOption {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x10];
    s32 value_texts[0x15];
    u8 *row;
} CheatOption;

extern u8 cheat_values[8];
extern u8 cheat_values_changed_flags[8];

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern const char *text_get(s32 id);
extern s32 gui_element_set_text(u32 id, const char *text);

/* Steps the selection of the menu at index f0 back or forward (wrapping at f8), marks it, and shows the text of the new choice. */
void cheat_menu_change_value(CheatOption *menu, s32 back)
{
    u8 *p = menu->f0 + cheat_values;
    u8 *base = cheat_values;

    if (back) {
        u8 v = *p;
        if (v == 0) {
            v = menu->f8;
        }
        *p = v - 1;
    } else {
        (*p)++;
        *p %= menu->f8;
    }
    if (*(u8 *)(menu->f0 + (s32)base) != 0) {
        cheat_values_changed_flags[menu->f0] = 1;
    }
    if (menu->row != 0) {
        s32 r = ui_id_offset((s32 *)(menu->row + 4), 2);
        gui_element_set_text(r, text_get(menu->value_texts[*(u8 *)(menu->f0 + (s32)base)]));
    }
}
