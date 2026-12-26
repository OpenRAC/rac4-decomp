#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 vendor_menu_short_view[];
#define D_30D188 (D_30D188_[0])

/* Zeroes the 0x13AC-byte menu record at `vendor_menu`, probably the vendor's. */
void vendor_menu_clear_state(void) {
    fill_words(&vendor_menu_short, 0, 0x13AC);
}
