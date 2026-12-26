#include "common.h"
#include "names/levels.h"

void func_00446AA0(void *);
void vehicle_wreck_start_fade(void *);

// For type 0x20E3 run func_00446AA0; for type 0x20AB run `vehicle_wreck_start_fade`.
void tracked_moby_notify_added(u8 *object) {
    if (*(s16 *)(object + 0xBC) == 0x20E3) func_00446AA0(object);
    if (*(s16 *)(object + 0xBC) == 0x20AB) vehicle_wreck_start_fade(object);
}
