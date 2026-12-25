#include "common.h"
#include "names/levels.h"

void weapon_overrides_checksum_store();                              /* extern */
void func_L00_0071B478(s32);                           /* extern */
void func_L00_0071BE80(s32);                           /* extern */

/* Leaves a screen: calls `weapon_overrides_checksum_store`, then closes its widgets and frame. */
void func_L00_0071CEC8(s32 screen) {
    weapon_overrides_checksum_store();
    func_L00_0071B478(screen);
    func_L00_0071BE80(screen);
}
