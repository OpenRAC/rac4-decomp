/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

void *func_L00_007715F0(s32, s32, s32);             /* extern */

/* Looks up one numbered value for a clan and returns the word at +0x18 of the reply, or 0 when
   there is no clan or reply. */
s32 func_L00_007292C0(s32 clan, s32 stat_id) {
    void *reply;

    if (clan != 0) {
        reply = func_L00_007715F0(clan, stat_id, 1);
        if (reply != NULL) {
            return *(s32 *)((u8 *)reply + 0x18);
        }
    }
    return 0;
}