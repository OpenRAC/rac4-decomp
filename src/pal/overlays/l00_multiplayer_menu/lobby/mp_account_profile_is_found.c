#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void *mp_player_lookup_account_by_name(void *, u8 *);
extern u8 D_001DFE0D[];

/* Looks up the record for this index and returns 1 when bit 31 of its word at offset 0x18 is
   clear; returns 0 otherwise or when there is no record. */
u32 mp_account_profile_is_found(s32 index)
{
    s32 temp_a2;
    u32 var_v1;
    void *temp_v0;

    temp_a2 = index * 0x1E0;
    temp_v0 = mp_player_lookup_account_by_name(*(void **)((s8 *)mp_session_pal + 0x5C),
                              D_001DFE0D + temp_a2);
    var_v1 = 0;
    if (temp_v0 != NULL) {
        var_v1 = (u32)~*(s32 *)((s8 *)temp_v0 + 0x18) >> 0x1F;
    }
    return var_v1;
}
