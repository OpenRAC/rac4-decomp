#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 team_rockets_short[];

/* Message handler: finds a rocket by the team and id bytes of the message and, if it is still
   alive, stores the state byte at +0xBC of its pvars (a set state is only replaced by 2).
   Returns 3, probably the message length. */
s32 net_rocket_set_state(s32 arg0, s32 arg1, s32 arg2, u8 *msg) {
    u8 *rocket = *(u8 **)(team_rockets_short + msg[0] * 4 + msg[2] * 0x18);
    u8 *pvars;
    u8 value;

    if (rocket != 0 && rocket[0x20] != 0xFE && rocket[0x20] != 0xFD) {
        pvars = *(u8 **)(rocket + 0xAC);
        value = msg[1];
        if (pvars[0xBC] == 0 || value == 2) {
            pvars[0xBC] = value;
        }
    }
    return 3;
}
