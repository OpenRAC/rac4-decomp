#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 mode, selection, flags;
    char rest[0x58];
} State;
extern State item_select_screens[];
extern s32 gui_context_current_pal(void), index_step_previous(s32 *, s32, s32 (*)(s32)), index_step_next(s32 *, s32, s32 (*)(s32)), item_select_is_slot_selectable(s32);
extern void item_select_unhighlight_icon(s32), item_select_highlight_item(s32), ui_play_sound(s32);
/* Steps the selected item of the current player backward or forward among the available ones (12
   entries); on a change it shows the new one, plays sound 0xF and marks dirty bit 1. */
void item_select_move(s32 mode)
{
    State *p = item_select_screens + gui_context_current_pal();
    if (p->selection >= 0) {
        s32 found;
        item_select_unhighlight_icon(p->selection);
        switch (mode) {
        case 0:
            p->selection--;
            found = index_step_previous(&p->selection, 12, item_select_is_slot_selectable);
            break;
        case 1:
            p->selection++;
            found = index_step_next(&p->selection, 12, item_select_is_slot_selectable);
            break;
        case 3:
            found = index_step_next(&p->selection, 12, item_select_is_slot_selectable);
            break;
        case 2:
            found = index_step_previous(&p->selection, 12, item_select_is_slot_selectable);
            break;
        default:
            found = 0;
            break;
        }
        if (found) {
            item_select_highlight_item(p->selection);
            ui_play_sound(15);
            p->flags |= 1;
        }
    }
}
