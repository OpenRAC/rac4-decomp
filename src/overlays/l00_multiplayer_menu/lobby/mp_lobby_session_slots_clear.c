#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 online_session_state_short[];

/* Zeroes word 15 of `online_session_state` and sets words 127 to 133 to -1. */
void mp_lobby_session_slots_clear(void) {
    s32 *p;
    s32 *q;
    s32 n;
    s32 m;

    m = -1;
    n = 4;
    online_session_state_short[15] = 0;
    p = online_session_state_short + 131;
    do {
        *p = m;
        n -= 1;
        p -= 1;
    } while (n >= 0);
    q = online_session_state_short;
    q[132] = -1;
    q[133] = -1;
}
