#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"

typedef void (*Fn_004D7628)(s32);

extern void message_stop_playback(void);
extern s32 ui_list_update(void *);
extern void leaderboard_menu_handle_input(void);
extern void leaderboard_menu_update_highlight(void);
extern void leaderboard_menu_fill_list(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern u8 leaderboard_menus[];
extern s32 D_0021FC14;

/* Per-frame update of the current player's leaderboard screen: runs its state and dirty bits,
   and on the first frame calls the hook found for record 0x26CA with the player's rank. */
void leaderboard_menu_update(s32 screen) {
    u8 *page;
    s32 state;
    Fn_004D7628 *hook;

    page = leaderboard_menus + gui_context_current() * 0x528;
    state = *(s32 *)page;
    switch (state) {
    case 0:
        *(s32 *)page = 2;
        break;
    case 1:
        message_stop_playback();
        gui_id_base_clear(screen);
        break;
    case 2:
        leaderboard_menu_handle_input();
        break;
    }
    if (*(s32 *)(page + 4) & 1) {
        leaderboard_menu_fill_list();
    }
    ui_list_update(page + 0x4BC);
    if (*(s32 *)(page + 4) & 2) {
        leaderboard_menu_update_highlight();
    }
    if (state == 0) {
        hook = class_vtable_get(0x26CA, 0, 4);
        if (hook != 0) {
            if (*hook != 0) {
                (*hook)(D_0021FC14);
            }
        }
    }
}
