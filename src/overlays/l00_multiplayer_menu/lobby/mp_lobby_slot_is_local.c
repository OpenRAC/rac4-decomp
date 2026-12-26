#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 online_session_state_short[];
extern u8 *match_setup;

/* Returns whether the player in a lobby slot belongs to this client, and stores through the
   third argument that player's index among the local players up to this slot (-1 when there is
   none). */
s32 mp_lobby_slot_is_local(s32 page, s32 slot, s32 *local_index) {
    s32 i;

    *local_index = -1;
    if (match_setup != 0 && slot >= 0) {
        i = 0;
        do {
            if (*(u8 *)((u32)match_setup + i + 0x104) == online_session_state_short[4]) {
                *local_index += 1;
            }
            i++;
        } while (i <= slot);
    }
    return *(u8 *)((u32)match_setup + slot + 0x104) == online_session_state_short[4];
}
