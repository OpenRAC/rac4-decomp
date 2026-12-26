#include "pal/mask_state.h"
#include "pal/profile_001721E0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* Returns whether the room slot belongs to the local client, and writes to the output how many
   local slots come before it (-1 when there are none up to and including it). */
s32 mp_room_local_slot_ordinal(s32 menu, s32 slot, s32 *ordinal) {
    s32 i;

    *ordinal = -1;
    if (D_L00_0021E070 != 0 && slot >= 0) {
        i = 0;
        do {
            if (*(u8 *)((u32)D_L00_0021E070 + i + 0x104) == online_session_state_pal.f10) {
                *ordinal += 1;
            }
            i++;
        } while (i <= slot);
    }
    return *(u8 *)((u32)D_L00_0021E070 + slot + 0x104) == online_session_state_pal.f10;
}
