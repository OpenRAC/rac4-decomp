#include "common.h"
#include "names/levels.h"

/* Sets the byte at vars+0x501 to 1 if any of the six bytes at vars+0x47C is 9, else 0. */
void jumping_bot_update_loadout_flag(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    u8 *entry = vars + 0x47C;
    s32 tag = 9;
    s32 one = 1;
    s32 i;
    vars[0x501] = 0;
    i = 5;
    do {
        u8 value = *entry;
        i--;
        if (value == 0) goto next;
        if (value == tag) vars[0x501] = one;
next:
        ;
    } while (i >= 0 && (entry++, 1));
}
