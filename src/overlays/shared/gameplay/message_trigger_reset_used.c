#include "common.h"
#include "names/levels.h"

// Clear the 4 flags at pvar+0x8C whose slot at pvar+0x50 is in use (not -1).

typedef struct MessageTriggerPvars {
    char _p0[0x50];
    s32 f50[4];
    char _p60[0x8C - 0x60];
    u8 used[4];
} MessageTriggerPvars;

typedef struct Moby {
    char _p0[0xAC];
    MessageTriggerPvars *pvars;
} Moby;

void message_trigger_reset_used(Moby *moby) {
    MessageTriggerPvars *pvars = moby->pvars;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (pvars->f50[i] != -1) {
            pvars->used[i] = 0;
        }
    }
}
