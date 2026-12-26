#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"

typedef struct NetState {
    u8 pad0[0x10];
    s32 row_index;
    u8 pad14[0x218 - 0x14];
    s32 time;
} NetState;

typedef struct Row {
    s32 v[6];
} Row;

typedef struct Claim {
    s32 entry;
    s32 time;
} Claim;

extern NetState online_session_state_pal;
extern Row D_003DE970[];
extern Claim entry_claims[];

/* Picks the first of six entries that is zero in the current row of D_003DE970 and not claimed
   in the last 2000 time units, records the claim in one of eight slots and returns its index, or
   -1. */
s32 func_L00_00571068(void) {
    s32 *row = D_003DE970[online_session_state_pal.row_index].v;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        if (row[i] != 0) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (entry_claims[j].entry == i) {
                if (online_session_state_pal.time - 2000 < entry_claims[j].time) {
                    break;
                }
                entry_claims[j].entry = -1;
            }
        }
        if (j < 8) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (entry_claims[j].entry == -1) {
                entry_claims[j].entry = i;
                entry_claims[j].time = online_session_state_pal.time;
                break;
            }
        }
        return i;
    }
    return -1;
}
