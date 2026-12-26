#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 hud_popup_screen_get(s32);
s32 hud_popup_shared_open();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
extern s32 hud_popup_shared_short_view[];
#define D_307B30 (D_307B30_[0])

/* Opens a player's popup screen, opening the shared one first if no player had it. */
void hud_popup_open(s32 player) {
    s32 previous;

    if (hud_popup_shared_short == 0) {
        hud_popup_shared_open();
    }
    hud_popup_shared_short |= 1 << player;
    previous = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(hud_popup_screen_get(player));
    gui_queue_screen(hud_popup_screen_get(player));
    gui_context_select(previous);
}
