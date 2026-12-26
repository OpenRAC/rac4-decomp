#include "common.h"
#include "names/levels.h"

typedef struct TriggerRelayMoby {
    char pad0[0x20];
    u8 state;
} TriggerRelayMoby;

/* Returns 1 when the object is in state 2. */
s32 trigger_relay_is_complete(TriggerRelayMoby *moby) {
    return moby->state == 2;
}
