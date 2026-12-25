#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 D_0021EA58;
extern s32 current_level;
extern u8 D_1F87F0[];
s32 message_request_if_not_shown();

/* If the current slot's entry flag at +9 is clear, forward to `message_request_if_not_shown`. */
s32 func_L04_00522928(s16 a0, s16 a1, s32 a2) {
    if (D_0021EA58 != -1) {
        if (D_1F87F0[D_0021EA58 * 12 + ((current_level - 1) % 20) * 0x304 + 9] == 0) {
            return message_request_if_not_shown(a0, a1, a2);
        }
    }
    return 0;
}
