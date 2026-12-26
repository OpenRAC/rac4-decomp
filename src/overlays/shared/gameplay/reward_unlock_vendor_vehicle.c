#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 unlock_flags_grant(s32 arg0);
extern u8 vendor_vehicle_unlocked_flags[];

/* Sets the byte for the given index in `vendor_vehicle_unlocked_flags` to 1; index 8 also sets bit 0 of flag entry
   0x10. */
void reward_unlock_vendor_vehicle(s32 index) {
    vendor_vehicle_unlocked_flags[index] = 1;
    if (index == 8) {
        unlock_flags_grant(0x10);
    }
}
