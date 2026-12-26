#include "common.h"
#include "names/levels.h"

// Returns 1 when slot 0's flag is set and every other used slot (id != -1) also has its flag set.
s32 mp_join_all_ready(u8 *menu) {
    s32 all_ready = menu[0x294] != 0;
    s32 i = 1;
    s32 *pad;

    if (all_ready) {
        pad = (s32 *)(menu + 0x268);
        menu += 0x294;
        do {
            if (*pad != -1) {
                if (menu[i] == 0) {
                    all_ready = 0;
                }
            }
            pad++;
            i++;
        } while (all_ready && i < 4);
    }
    return all_ready;
}
