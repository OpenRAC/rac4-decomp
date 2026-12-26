/* cflags: @ee29 -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_menu_manager;
extern u8 *mp_session[];

static inline u8 *ready(u8 *base) {
    u8 *obj = *(u8 **)(base + 0x108);
    u8 *sel = 0;
    if (obj != 0) {
        if (obj[0xA8] == 1) {
            sel = obj;
        }
    }
    return sel;
}

/* Switches screens when the player has no clan (state 7) or does not lead it (state 5), unless a
   message box is open. Returns whether either applies. */
s32 mp_clan_leader_screen_check(void) {
    u8 *table = *(u8 **)(mp_session[0] + 0x3C);
    u8 *menu = mp_menu_manager;

    if (*(s32 *)table == -1) {
        if (ready(menu) == 0) {
            *(s32 *)(menu + 0x11C) = 7;
        }
        return 1;
    }
    if (table[0x30] == 0) {
        if (ready(menu) == 0) {
            *(s32 *)(menu + 0x11C) = 5;
        }
        return 1;
    }
    return 0;
}
