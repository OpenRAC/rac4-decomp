#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 hud_popup_shared_short_view[];
extern s32 hud_popups_short_view[];
#define D_307B30 (D_307B30_[0])
#define D_307B58 (D_307B58_[0])

/* Clears all popup records and the shared popup state. */
void hud_popup_clear_all(void) {
    fill_words(&hud_popups_short, 0, 0x3B0);
    fill_words(&hud_popup_shared_short, 0, 0x28);
}
