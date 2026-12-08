#include "common.h"

extern u8 *D_0021DFE8;
extern u8 D_172160[];

/* Is any of the 10 slots busy (state 7 or more, or state 5 on the current team)? */
s32 func_L00_00719EE8(void) {
    u8 *p = D_0021DFE8;
    u8 *team;
    u8 *state;
    s32 i;

    if (p != 0) {
        i = 0;
        state = p + 0x10E;
        team = p + 0x104;
        for (; i < 10; i++) {
            if (D_172160[0x251] != 0 || *(s32 *)(D_172160 + 0x2DC) != 0) {
                return 1;
            }
            if (state[i] >= 7) {
                return 1;
            }
            if (team[i] == *(s32 *)(D_172160 + 0x10) && state[i] == 5) {
                return 1;
            }
        }
    }
    return 0;
}
