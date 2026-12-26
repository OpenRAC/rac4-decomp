#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

struct KickedIdRing {
    u8 pad[0x15AC];
    s32 arr[16];
};

extern struct KickedIdRing online_session_state;

/* Looks for a value in the 16-entry ring; if found, clears that entry to -1 and returns 1, else
   returns 0. */
s32 net_kicked_ids_take(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (online_session_state.arr[i] == id) {
            found = 1;
            online_session_state.arr[i] = -1;
            break;
        }
    }
    return found;
}
