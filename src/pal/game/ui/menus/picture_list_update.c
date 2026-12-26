#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 mode, a, flags;
    char gap[0xE4];
    char list[0x6C];
} State;
extern State picture_list_screens[];
extern s32 gui_context_current_pal(void), ui_list_update(void *);
extern void picture_list_handle_input(void), func_004D2AD0(void), picture_list_show_selected(void), picture_list_update_highlight(void), gui_id_base_clear(void *);
/* Per-frame update of the current player's picture list screen: handles input in state 0, leaves
   state 1, runs `gui_id_base_clear` in state 2, then redraws what the dirty bits 1, 2 and 4 ask for
   and updates the list. */
void picture_list_update(void *descriptor)
{
    State *p = picture_list_screens + gui_context_current_pal();
    switch (p->mode) {
    case 1:
        p->mode = 0;
        break;
    case 2:
        gui_id_base_clear(descriptor);
        break;
    case 0:
        picture_list_handle_input();
        break;
    }
    if (p->flags & 1)
        func_004D2AD0();
    if (p->flags & 2)
        picture_list_show_selected();
    ui_list_update(p->list);
    if (p->flags & 4)
        picture_list_update_highlight();
}
