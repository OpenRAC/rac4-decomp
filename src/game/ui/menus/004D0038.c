#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32 handle, u32 value);

extern u8 cheat_values[8];
extern u8 D_0021DE50[8];

typedef struct {
    s32 index;
    s32 f4;
    s32 value_count;
    u8 padC[0x10];
    s32 f1C[21];
    s32 *f70;
} Type1;

/* Step a wrapped byte option value up or down and update its UI label if present. */
void func_004D0038(Type1 *option, s32 backward) {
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
        D_0021DE50[option->index] = 1;
    }

    if (option->f70 != 0) {
        gui_element_set_text(ui_id_offset(option->f70 + 1, 2), text_get(option->f1C[cheat_values[option->index]]));
    }
}
