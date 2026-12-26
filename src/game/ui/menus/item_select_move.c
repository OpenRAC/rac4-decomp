#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ItemSelectMenu {
    s32 f0;
    s32 selected_item;
    s32 dirty_flags;
    u8 _pC[0x58];
} ItemSelectMenu;

extern s32 index_step_previous(s32 *, s32, s32 (*)(s32));
extern s32 index_step_next(s32 *, s32, s32 (*)(s32));
extern void ui_play_sound(s32 arg0);
extern s32 item_select_is_slot_selectable(s32 arg0);
extern void item_select_unhighlight_icon(s32 arg0);
extern void item_select_highlight_item(s32 selection);
extern s32 gui_context_current(void);
extern ItemSelectMenu item_select_screens[];

/* Steps the selected item of the current player backward or forward among the available ones (12
   entries); on a change it shows the new one, plays sound 0xF and marks dirty bit 1. */
void item_select_move(s32 mode) {
    ItemSelectMenu *e = &item_select_screens[gui_context_current()];
    s32 changed;

    if (e->selected_item < 0) {
        return;
    }
    item_select_unhighlight_icon(e->selected_item);
    switch (mode) {
    case 0:
        e->selected_item--;
        changed = index_step_previous(&e->selected_item, 0xC, item_select_is_slot_selectable);
        break;
    case 1:
        e->selected_item++;
        changed = index_step_next(&e->selected_item, 0xC, item_select_is_slot_selectable);
        break;
    case 3:
        changed = index_step_next(&e->selected_item, 0xC, item_select_is_slot_selectable);
        break;
    case 2:
        changed = index_step_previous(&e->selected_item, 0xC, item_select_is_slot_selectable);
        break;
    default:
        changed = 0;
        break;
    }
    if (changed != 0) {
        item_select_highlight_item(e->selected_item);
        ui_play_sound(0xF);
        e->dirty_flags |= 1;
    }
}
