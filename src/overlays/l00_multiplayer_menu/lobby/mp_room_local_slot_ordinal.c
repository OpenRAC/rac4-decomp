/* cflags: */
/* Same code as `mp_lobby_slot_is_local` (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 online_session_state_short[];
extern u8 *match_setup;

/* Returns whether the room slot belongs to the local client, and writes to the output how many
   local slots come before it (-1 when there are none up to and including it). */
s32 mp_room_local_slot_ordinal(s32 menu, s32 slot, s32 *ordinal) {
    s32 i;

    *ordinal = -1;
    if (match_setup != 0 && slot >= 0) {
        i = 0;
        do {
            if (*(u8 *)((u32)match_setup + i + 0x104) == online_session_state_short[4]) {
                *ordinal += 1;
            }
            i++;
        } while (i <= slot);
    }
    return *(u8 *)((u32)match_setup + slot + 0x104) == online_session_state_short[4];
}
