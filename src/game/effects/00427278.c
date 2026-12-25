#include "common.h"
#include "names/resident_data.h"

typedef struct Prof {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x218 - 0x14];
    s32 x218;
} Prof;

typedef struct Row {
    s32 v[6];
} Row;

typedef struct Slot {
    s32 id;
    s32 time;
} Slot;

extern Prof online_session_state;
extern Row D_00222DD0[];
extern Slot D_003CEDD0[];

/* Returns the first of six entries that is still zero and was not returned in the last 2000
   ticks, and remembers it in an eight-slot list. Returns -1 when there is none. */
s32 func_00427278(void) {
    s32 *flags = D_00222DD0[online_session_state.x10].v;
    s32 entry;
    s32 slot;

    for (entry = 0; entry < 6; entry++) {
        if (flags[entry] != 0) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if (D_003CEDD0[slot].id == entry) {
                if (online_session_state.x218 - 2000 < D_003CEDD0[slot].time) {
                    break;
                }
                D_003CEDD0[slot].id = -1;
            }
        }
        if (slot < 8) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if (D_003CEDD0[slot].id == -1) {
                D_003CEDD0[slot].id = entry;
                D_003CEDD0[slot].time = online_session_state.x218;
                break;
            }
        }
        return entry;
    }
    return -1;
}
