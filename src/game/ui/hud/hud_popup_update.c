#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void hud_popup_message_fade(void);
void hud_popup_title_fade(void);
void hud_popup_time_fade(void);
void hud_popup_lines_fade(void);
void hud_popup_prompt_update(void);
s32 gui_context_current(void);

extern s32 hud_popups_short_view[];
#define D_307B58 (D_307B58_[0])

/* Runs the current player's popup updates selected by the record's flag bits. */
void hud_popup_update(void) {
    s32 *flags;

    flags = (s32 *)((u32)&hud_popups_short + ((u32)gui_context_current() * 0xECU));
    if (*flags & 1) {
        hud_popup_message_fade();
    }
    if (*flags & 2) {
        hud_popup_title_fade();
    }
    if (*flags & 4) {
        hud_popup_time_fade();
    }
    if (*flags & 8) {
        hud_popup_lines_fade();
    }
    if (*flags & 0x10) {
        hud_popup_prompt_update();
    }
}
