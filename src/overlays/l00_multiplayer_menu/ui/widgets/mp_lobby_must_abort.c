#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *match_setup;
extern u8 online_session_state_short[];

/* Is any of the 10 slots busy (state 7 or more, or state 5 on the current team)? */
s32 mp_lobby_must_abort(void) {
    u8 *p = match_setup;
    u8 *team;
    u8 *state;
    s32 i;

    if (p != 0) {
        i = 0;
        state = p + 0x10E;
        team = p + 0x104;
        for (; i < 10; i++) {
            if (online_session_state_short[0x251] != 0 || *(s32 *)(online_session_state_short + 0x2DC) != 0) {
                return 1;
            }
            if (state[i] >= 7) {
                return 1;
            }
            if (team[i] == *(s32 *)(online_session_state_short + 0x10) && state[i] == 5) {
                return 1;
            }
        }
    }
    return 0;
}
