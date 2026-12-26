#include "common.h"
#include "names/levels.h"

void weapon_overrides_checksum_store();                              /* extern */
void mp_screen_close_widgets(s32);                           /* extern */
void mp_screen_release_resources(s32);                           /* extern */

/* Leaves a screen: calls `weapon_overrides_checksum_store`, then closes its widgets and frame. */
void func_L00_0071CEC8(s32 screen) {
    weapon_overrides_checksum_store();
    mp_screen_close_widgets(screen);
    mp_screen_release_resources(screen);
}
