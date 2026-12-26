#include "common.h"
#include "names/levels.h"

// Return whether the object looked up for the type halfword at +0xBC has kind 1.
extern s32 func_00588670(s32 arg0, s32 arg1, s32 arg2);

/* Returns 1 when the class record of the moby's class (selector 6) starts with the value 1;
   turrets then use their longer vehicle range. */
s32 turret_target_is_vehicle(u8 *moby) {
    s32 *record;

    record = func_00588670(*(s16 *)(moby + 0xBC), 6, 0xD0);
    if (record != 0) {
        if (*record == 1) {
            return 1;
        }
    }
    return 0;
}
