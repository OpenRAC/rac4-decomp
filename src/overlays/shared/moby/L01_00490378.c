#include "common.h"

typedef struct TriggerRelayMoby {
    char pad0[0x20];
    u8 state;
} TriggerRelayMoby;

/* Returns 1 when the object is in state 2. */
s32 func_L01_00490378(TriggerRelayMoby *moby) {
    return moby->state == 2;
}
