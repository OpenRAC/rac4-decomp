#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 iop_user_reset_event_slots_view[];
#define D_00165D48 (D_00165D48_[0])
extern s32 iop_user_reset_event_count_view[];
#define D_00165D4C (D_00165D4C_[0])
extern s32 iop_system_reset_event_slots_short_view[];
#define D_1ACE08 (D_1ACE08_[0])

// Clears the first word of one 16-byte entry of a table: the table at `iop_user_reset_event_slots` (count `iop_user_reset_event_count`) for a non-negative index, or the table at `iop_system_reset_event_slots_short` (32 entries) for a negative one; returns -0x69 when the index is out of range.
s32 system_event_remove_handler(s32 arg0) {
    s32 *base;
    u32 limit;
    s32 idx;

    idx = arg0;
    if (arg0 < 0) {
        base = &iop_system_reset_event_slots_short;
        idx = arg0 & 0x7FFFFFFF;
        limit = 0x20;
    } else {
        base = (s32 *)iop_user_reset_event_slots;
        limit = iop_user_reset_event_count;
    }
    if ((u32)idx < limit) {
        *(s32 *)((idx << 4) + (u32)base) = 0;
        return 0;
    }
    return -0x69;
}
