#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_list_update(void *);
extern void cheat_menu_clear_dirty_bit1(void);
extern void cheat_menu_clear_dirty_bit2(void);
extern void cheat_menu_update_highlight(void);
extern void cheat_menu_handle_input(void);
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_context_current(void);
extern u8 D_0021DE39;
extern u8 cheat_menu_screens_short[];
extern s32 D_002209DC;

/* Updates the state of the entry for the current owner, then its flags and its sub-entry. */
void cheat_menu_update(s32 arg0) {
    u8 *e;
    s32 state;

    e = cheat_menu_screens_short + gui_context_current() * 0x1A4;
    state = *(s32 *)e;
    switch (state) {
    case 1:
        *(s32 *)e = 0;
        D_002209DC = -D_0021DE39;
        break;
    case 2:
        gui_id_base_clear((s32 *)arg0);
        D_002209DC = -D_0021DE39;
        break;
    case 0:
        cheat_menu_handle_input();
        break;
    }
    if (*(s32 *)(e + 8) & 1) {
        cheat_menu_clear_dirty_bit1();
    }
    if (*(s32 *)(e + 8) & 2) {
        cheat_menu_clear_dirty_bit2();
    }
    ui_list_update(e + 0x138);
    if (*(s32 *)(e + 8) & 4) {
        cheat_menu_update_highlight();
    }
}
