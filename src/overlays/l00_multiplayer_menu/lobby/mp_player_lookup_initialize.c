#include "common.h"
#include "names/levels.h"

// Clear the bytes +0x0, +0x14C and +0x1C0 and return the object.

typedef struct MpPlayerLookup {
    u8 account_info_pending;
    char _p1[0x14C - 0x1];
    u8 find_pending;
    char _p14D[0x1C0 - 0x14D];
    u8 name_lookup_pending;
} MpPlayerLookup;

/* Clears the three pending flags of the player lookup object and returns it. */
MpPlayerLookup *mp_player_lookup_initialize(MpPlayerLookup *lookup) {
    lookup->account_info_pending = 0;
    lookup->find_pending = 0;
    lookup->name_lookup_pending = 0;
    return lookup;
}
