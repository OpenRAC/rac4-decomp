#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void hud_popup_shared_prompt_update(void);
extern void hud_popup_shared_icon_fade(void);
extern void hud_flash_timers_update(void);
extern u32 hud_popup_shared_short[];

// Run `hud_popup_shared_prompt_update`, `hud_popup_shared_icon_fade` and `hud_flash_timers_update` for bits 1, 0 and 2 of
// `hud_popup_shared_short`[9].
void hud_popup_shared_update(void) {
    if (hud_popup_shared_short[9] & 2) hud_popup_shared_prompt_update();
    if (hud_popup_shared_short[9] & 1) hud_popup_shared_icon_fade();
    if (hud_popup_shared_short[9] & 4) hud_flash_timers_update();
}
