#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f00;
} TurretTargetSlot;

extern TurretTargetSlot D_002480C0[];

/* Returns the index of the first zero word among the 256 at D_002480C0, or -1 when none is free. */
s32 turret_slot_find_free(s32 unused, s32 key)
{
    TurretTargetSlot *entry = D_002480C0;
    s32 i;

    for (i = 0; i < 256; i++, entry++) {
        if (entry->f00 == 0) {
            return i;
        }
    }
    return -1;
}
