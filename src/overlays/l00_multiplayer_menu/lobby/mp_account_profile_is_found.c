#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;
extern u8 D_1DFD8D[];
void *mp_player_lookup_account_by_name(s32, void *, s32);

/* Looks up the record for this index and returns 1 when bit 31 of its word at offset 0x18 is
   clear; returns 0 otherwise or when there is no record. */
u32 mp_account_profile_is_found(s32 index) {
    s32 *obj;
    s32 *temp_v0;
    s32 temp_a2;
    u32 var_v1;

    temp_a2 = index * 0x1E0;
    obj = (s32 *)mp_session;
    temp_v0 = mp_player_lookup_account_by_name(obj[0x5C / 4], (u8 *)D_1DFD8D + temp_a2, temp_a2);
    var_v1 = 0;
    if (temp_v0 != 0) {
        var_v1 = ((u32)~temp_v0[0x18 / 4]) >> 31;
    }
    return var_v1;
}
