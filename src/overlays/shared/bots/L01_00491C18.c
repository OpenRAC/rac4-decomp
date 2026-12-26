/* cflags: */
/* Same code as func_L01_0043A9A0 (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 moby_get_jump_state(void *);
extern void moby_change_state_level(u8 *object, s32 new_state, s32 param);

// Outside states 11..13, change state according to the linked object's +0x410 mode and return 1.
s32 func_L01_00491C18(u8 *arg0) {
    u8 *linked = *(u8 **)(arg0 + 0xAC);

    if ((u32)(arg0[0x20] - 11) >= 3 && moby_get_jump_state(arg0) == 0) {
        switch (*(s32 *)(linked + 0x410)) {
        case 4:
            if (*(s32 *)(linked + 0x1E0) != 0) {
                moby_change_state_level(arg0, 4, -1);
            }
            return 1;
        case 1:
            if (*(s32 *)(linked + 0x1E0) != 0) {
                moby_change_state_level(arg0, 5, -1);
            }
            return 1;
        }
    }
    return 0;
}
