#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Returns 1 when arg0 is one of the n words at the pointer stored at +0xC0 of the table at `online_session_state` (n is the word the pointer at +0xBC leads to), else 0. */
s32 net_is_player_ignored(s32 arg0) {
    u8 *g = online_session_state;
    s32 *cnt;
    s32 *tbl;
    s32 i;

    cnt = *(s32 **)(g + 0xBC);
    if (cnt != 0) {
        tbl = *(s32 **)(g + 0xC0);
        if (tbl != 0) {
            for (i = 0; i < *cnt; i++) {
                if (tbl[i] == arg0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
