#include "common.h"
#include "names/levels.h"

extern void hud_popup_show_text_level(u32, s32);

/* Calls `hud_popup_show_text_level` with the same text and time. */
void hud_popup_show_text(u32 value, s32 time) {
    hud_popup_show_text_level(value, time);
}
