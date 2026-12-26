/* cflags: -O2 -G8 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/vehicles/ridden_vehicle_get_interface.c, with the US names. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern u8 ridden_vehicle_query_interface[];
extern u8 D_003AB970[];

/* Interface query of a vehicle class: id 0 returns a table of 0x48 bytes and id 6 one of 0xD0
   bytes, storing the size in the output; other ids return null. */
u8 *ridden_vehicle_get_interface(s32 arg0, s32 interface_id, s32 *size_out) {
    if (interface_id == 0) goto block_3;
    if (interface_id == 6) goto block_4;
    return NULL;
block_3:
    *size_out = 0x48;
    return ridden_vehicle_query_interface;
block_4:
    *size_out = 0xD0;
    return D_003AB970;
}
