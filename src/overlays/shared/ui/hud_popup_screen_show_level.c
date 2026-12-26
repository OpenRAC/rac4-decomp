#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 hud_popup_screen_get_level(s32);
void hud_popup_shared_screen_show_level();
s32 func_00699138(s32);
s32 func_0069DC48(s32);
s32 func_0069DC90();
s32 func_0069DE78(s32);
extern s32 hud_popup_screen_state[];
#define D_307B30 (D_0030D930[0])

/* Shows a player's popup screen: shows the shared screen on first use, marks the player in the
   screen mask, then starts and queues the player's own screen on their GUI page. */
void hud_popup_screen_show_level(s32 player) {
    s32 previous_context;

    if (D_307B30 == 0) {
        hud_popup_shared_screen_show_level();
    }
    D_307B30 |= 1 << player;
    previous_context = func_0069DC90();
    func_0069DC48(player);
    func_00699138(hud_popup_screen_get_level(player));
    func_0069DE78(hud_popup_screen_get_level(player));
    func_0069DC48(previous_context);
}
