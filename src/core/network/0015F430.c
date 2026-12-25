#include "common.h"
#include "names/resident_data.h"

struct S00172160 {
    u8 pad[0x15AC];
    s32 arr[16];
};

extern struct S00172160 online_session_state;

/* Looks for a value in the 16-entry ring; if found, clears that entry to -1 and returns 1, else
   returns 0. */
s32 func_0015F430(s32 id) {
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
