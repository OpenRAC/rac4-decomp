/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

void *mp_clan_request_rank(s32, s32, s32);             /* extern */

/* Looks up one numbered value for a clan and returns the word at +0x18 of the reply, or 0 when
   there is no clan or reply. */
s32 mp_clan_get_stat_value(s32 clan, s32 stat_id) {
    void *reply;

    if (clan != 0) {
        reply = mp_clan_request_rank(clan, stat_id, 1);
        if (reply != NULL) {
            return *(s32 *)((u8 *)reply + 0x18);
        }
    }
    return 0;
}