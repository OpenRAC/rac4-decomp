#include "common.h"

extern u8 *func_L00_005F1AE8(const u8 *owner);

/* Clears the active flag at +0xA of the owner's record and returns whether it was set; 0 without
   a record. */
s32 func_L01_005A4648(const u8 *owner)
{
    u8 *record = func_L00_005F1AE8(owner);
    if (record != NULL) {
        s32 was_active = record[0xA];
        record[0xA] = 0;
        return was_active != 0;
    }
    return 0;
}
