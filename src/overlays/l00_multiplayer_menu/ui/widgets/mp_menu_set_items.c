#include "common.h"
#include "names/levels.h"

/* Stores up to 256 child widgets, notifies those not in state 3, selects the first and returns
   the count. */
s32 mp_menu_set_items(u8 *menu, s32 count, u8 **items) {
    s32 i;

    *(s32 *)(menu + 0x120) = count;
    if (count > 0x100) {
        *(s32 *)(menu + 0x120) = 0x100;
    }
    for (i = 0; i < *(s32 *)(menu + 0x120); i++) {
        u8 *e = items[i];
        if (e != 0) {
            *(u8 **)(menu + 0x124 + i * 4) = e;
            if (*(s32 *)(e + 4) != 3) {
                (*(void (**)(u8 *, s32, s32))(*(u8 **)(e + 0x58) + 0x20))(e, 0, 0);
            }
        } else {
            *(u8 **)(menu + 0x124 + i * 4) = 0;
        }
    }
    if (*(s32 *)(menu + 0x120) > 0) {
        *(s32 *)(menu + 0x524) = 0;
    } else {
        *(s32 *)(menu + 0x524) = -1;
    }
    *(s32 *)(menu + 0x528) = *(s32 *)(menu + 0x524);
    return *(s32 *)(menu + 0x120);
}
