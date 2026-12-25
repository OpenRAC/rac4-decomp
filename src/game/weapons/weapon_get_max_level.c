#include "common.h"
#include "names/game.h"

extern s32 func_0045CB50(void);
extern s32 D_003DDE48[];

/* Returns the highest upgrade level of a weapon, counting from 0: 98 when func_0045CB50 is true,
   else set by where its ten-entry table ends. */
s32 weapon_get_max_level(s32 weapon) {
    s32 i;
    s32 *entry;

    if (func_0045CB50() != 0) {
        return 0x62;
    }
    entry = (s32 *)((char *)D_003DDE48 + weapon * 0x28);
    for (i = 0; i < 10; i++) {
        if (*entry == 0) {
            return i - 1;
        }
        if (i == 9) {
            return 9;
        }
        entry++;
    }
    return -1;
}
