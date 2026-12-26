#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32 handle, u32 value);

extern u8 cheat_values[8];
extern u8 cheat_values_changed_flags[8];

typedef struct {
    s32 index;
    s32 f4;
    s32 value_count;
    u8 padC[0x10];
    s32 value_texts[21];
    s32 *row;
} CheatOption;

/* Step a wrapped byte option value up or down and update its UI label if present. */
void cheat_menu_change_value(CheatOption *option, s32 backward) {
    u8 *p = &cheat_values[option->index];

    if (backward != 0) {
        if (*p != 0) {
            (*p)--;
        } else {
            *p = option->value_count - 1;
        }
    } else {
        (*p)++;
        *p %= option->value_count;
    }

    if (cheat_values[option->index] != 0) {
        cheat_values_changed_flags[option->index] = 1;
    }

    if (option->row != 0) {
        gui_element_set_text(ui_id_offset(option->row + 1, 2), text_get(option->value_texts[cheat_values[option->index]]));
    }
}
