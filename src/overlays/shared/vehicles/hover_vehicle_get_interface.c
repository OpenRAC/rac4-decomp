/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_04.h"
#include "names/levels.h"
extern s32 hover_vehicle_interface;
extern u8 hover_vehicle_tuning[];
/* Interface lookup: returns the block and its size in bytes for id 0 or 6 (6 is the vehicle
   tuning table), and 0 for other ids. */
void *hover_vehicle_get_interface(s32 unused, s32 interface_id, u32 *size) {
    switch (interface_id) {
    case 0:
        *size = 8;
        return &hover_vehicle_interface;
    case 6:
        *size = 0xD0;
        return hover_vehicle_tuning;
    default:
        return 0;
    }
}
