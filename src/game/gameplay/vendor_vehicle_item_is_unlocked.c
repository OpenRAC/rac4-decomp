#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

// Returns nonzero when the byte at `vendor_vehicle_unlocked_flags_short` indexed by id is nonzero.
extern u8 vendor_vehicle_unlocked_flags_short[];

/* Returns 1 if the byte for the id in the table at `vendor_vehicle_unlocked_flags_short` is set, else 0. */
s32 vendor_vehicle_item_is_unlocked(s32 id) {
    return vendor_vehicle_unlocked_flags_short[id] != 0;
}
