#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    u8 f8;
    u8 pad9[3];
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad15[7];
    u8 f1C;
} BuddyLists;

/* Initializes both buddy list states (inactive, index -1), the revision and the add and remove
   wait flags, and returns the object. */
BuddyLists *mp_buddies_initialize(BuddyLists *buddies) {
    buddies->f0 = 0;
    buddies->f4 = -1;
    buddies->f8 = 0;
    buddies->fC = -1;
    buddies->f10 = -1;
    buddies->f14 = 0;
    buddies->f1C = 0;
    return buddies;
}
