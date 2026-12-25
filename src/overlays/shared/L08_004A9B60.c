#include "common.h"

typedef struct {
    u8 pad00[0x34];
    u16 flags;
} Moby;

/* Clears flag 2 of a moby. */
void func_L08_004A9B60(Moby *moby) {
    moby->flags &= ~2;
}
