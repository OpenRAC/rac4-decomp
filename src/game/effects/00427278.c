#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct OnlineSessionState {
    u8 pad0[0x10];
    s32 client_index;
    u8 pad14[0x218 - 0x14];
    s32 time;
} OnlineSessionState;

typedef struct Row {
    s32 v[6];
} Row;

typedef struct Slot {
    s32 id;
    s32 time;
} Slot;

extern OnlineSessionState online_session_state;
extern Row D_00222DD0[];
extern Slot weapon4_target_claims[];

/* Returns the first of six entries that is still zero and was not returned in the last 2000
   ticks, and remembers it in an eight-slot list. Returns -1 when there is none. */
s32 func_00427278(void) {
    s32 *flags = D_00222DD0[online_session_state.client_index].v;
    s32 entry;
    s32 slot;

    for (entry = 0; entry < 6; entry++) {
        if (flags[entry] != 0) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if (weapon4_target_claims[slot].id == entry) {
                if (online_session_state.time - 2000 < weapon4_target_claims[slot].time) {
                    break;
                }
                weapon4_target_claims[slot].id = -1;
            }
        }
        if (slot < 8) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if (weapon4_target_claims[slot].id == -1) {
                weapon4_target_claims[slot].id = entry;
                weapon4_target_claims[slot].time = online_session_state.time;
                break;
            }
        }
        return entry;
    }
    return -1;
}
