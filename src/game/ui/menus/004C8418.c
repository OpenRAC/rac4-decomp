#include "common.h"
#include "names/game_data.h"

extern s32 vendor_menu_short_view[];
#define D_30D188 (D_30D188_[0])

/* Sets the flag at `vendor_menu_short` to 1 */
void func_004C8418(void) {
    vendor_menu_short = 1;
}
