#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_307B30_[];
extern s32 D_307B58_[];
#define D_307B30 (D_307B30_[0])
#define D_307B58 (D_307B58_[0])

/* Clears all popup records and the shared popup state. */
void hud_popup_clear_all(void) {
    fill_words(&D_307B58, 0, 0x3B0);
    fill_words(&D_307B30, 0, 0x28);
}
