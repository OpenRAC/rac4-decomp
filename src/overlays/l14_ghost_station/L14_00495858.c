#include "common.h"

typedef struct {
    u8 pad00[0x34];
    u16 flags;
} Moby;

/* Clears flag 2 of a moby. */
void func_L14_00495858(Moby *moby) {
    moby->flags &= ~2;
}
