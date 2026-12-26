#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void hud_popup_shared_close(void);
s32 gui_context_select(s32 a0);
s32 gui_context_current(void);

s32 hud_popup_screen_get(s32);
s32 gui_id_base_clear(s32);
extern s32 hud_popup_shared_short_view[];
#define D_307B30 (D_307B30_[0])

/* Closes a player's popup screen, closing the shared one too when no player is left. */
void hud_popup_close(s32 player) {
    s32 temp_a0;
    s32 previous;

    temp_a0 = hud_popup_shared_short & ~(1 << player);
    hud_popup_shared_short = temp_a0;
    if (temp_a0 == 0) {
        hud_popup_shared_close();
    }
    previous = gui_context_current();
    gui_context_select(player);
    gui_id_base_clear(hud_popup_screen_get(player));
    gui_context_select(previous);
}
