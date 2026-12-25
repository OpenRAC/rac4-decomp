#include "common.h"

// Clear the bytes +0x0, +0x14C and +0x1C0 and return the object.

typedef struct PlayerLookup {
    u8 f0;
    char _p1[0x14C - 0x1];
    u8 f14C;
    char _p14D[0x1C0 - 0x14D];
    u8 f1C0;
} PlayerLookup;

/* Clears the three pending flags of the player lookup object and returns it. */
PlayerLookup *func_L00_00776680(PlayerLookup *lookup) {
    lookup->f0 = 0;
    lookup->f14C = 0;
    lookup->f1C0 = 0;
    return lookup;
}
