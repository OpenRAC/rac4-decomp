#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32);
extern s32 ui_list_select_next(void *);
extern s32 ui_list_select_previous(void *);
extern s32 gui_context_current(void);
extern s32 results_menus_short[];

// Conditional function branching with structure modification
void results_menu_move(s32 arg0) {
    s32 index;
    s32 *obj_base;
    s32 *obj_field;
    s32 field_val;

    index = gui_context_current();
    obj_base = (s32 *)((index * 0x528) + (s32)results_menus_short);
    obj_field = (s32 *)((s32)obj_base + 0x4BC);
    field_val = *(s32 *)((s32)obj_field + 0x50);

    if (field_val < 2) {
        return;
    }

    if (arg0 != 0) {
        ui_list_select_previous(obj_field);
    } else {
        ui_list_select_next(obj_field);
    }

    ui_play_sound(0);

    *(s32 *)((s32)obj_base + 0x4) = *(s32 *)((s32)obj_base + 0x4) | 2;
}
