#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct PictureListMenu {
    s32 state;
    s32 f4;
    s32 dirty_flags;
} PictureListMenu;

extern s32 ui_list_update(void *);
extern void func_004D1BC0(void);
extern void picture_list_show_selected(void);
extern void picture_list_update_highlight(void);
extern void picture_list_handle_input(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern u8 picture_list_screens[];

/* Per-frame update of the current player's picture list screen: handles input in state 0, leaves
   state 1, runs `gui_id_base_clear` in state 2, then redraws what the dirty bits 1, 2 and 4 ask for
   and updates the list. */
void picture_list_update(s32 arg0) {
    PictureListMenu *entry = (PictureListMenu *)(picture_list_screens + gui_context_current() * 0x15C);

    switch (entry->state) {
    case 1:
        entry->state = 0;
        break;
    case 2:
        gui_id_base_clear(arg0);
        break;
    case 0:
        picture_list_handle_input();
        break;
    }
    if (entry->dirty_flags & 1) {
        func_004D1BC0();
    }
    if (entry->dirty_flags & 2) {
        picture_list_show_selected();
    }
    ui_list_update((u8 *)entry + 0xF0);
    if (entry->dirty_flags & 4) {
        picture_list_update_highlight();
    }
}
