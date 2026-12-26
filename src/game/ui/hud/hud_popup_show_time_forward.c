#include "common.h"
#include "names/game.h"

/* Wrapper: calls `hud_popup_show_time` with a3 = -1, passing a0 to a2 through. */
extern void hud_popup_show_time();

/* Calls `hud_popup_show_time` with the three arguments and -1 as the fourth. */
void hud_popup_show_time_forward(s32 a0, s32 a1, s32 a2) {
    hud_popup_show_time(a0, a1, a2, -1);
}
