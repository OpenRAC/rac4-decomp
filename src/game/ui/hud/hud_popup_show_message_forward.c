#include "common.h"
#include "names/game.h"

/* Tail-free wrapper: calls `hud_popup_show_message` with a2 = -1, passing a0 and a1 through. */
extern void hud_popup_show_message();

/* Calls `hud_popup_show_message` with the two arguments and -1 as the third. */
void hud_popup_show_message_forward(s32 a0, s32 a1) {
    hud_popup_show_message(a0, a1, -1);
}
