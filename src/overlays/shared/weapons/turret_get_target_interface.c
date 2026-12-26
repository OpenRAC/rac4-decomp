#include "common.h"
#include "names/levels.h"

s32 func_00588670(s16, s32, s32);
typedef struct { u8 pad0[0xBC]; s16 class_id; } Type2;
typedef struct { u8 pad0[0x254]; Type2 *target; } TurretPvars;
typedef struct { u8 pad0[0xAC]; TurretPvars *pvars; } Moby;

// Look up the callback (func_00588670, table 8, 0x24 bytes) for the type of
// the +0x254 object of the linked +0xAC block; 0 when there is none.
s32 turret_get_target_interface(Moby *object) {
    Type2 *target = object->pvars->target;
    if (target == 0) return 0;
    return func_00588670(target->class_id, 8, 0x24);
}
