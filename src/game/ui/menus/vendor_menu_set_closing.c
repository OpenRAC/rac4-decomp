#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 vendor_menu_short_view[];
#define D_30D188 (D_30D188_[0])

/* Sets the flag at `vendor_menu_short` to 1 */
void vendor_menu_set_closing(void) {
    vendor_menu_short = 1;
}
