/* cflags: -O2 -G8 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby/station_screen_get_mission_record.c, with the US names. */
#include "common.h"
#include "names/levels.h"
extern void *D_0021EBD0;
/* Returns the address of the 32-byte record numbered `index` (0 to 63) in the pvars of the moby
   at D_0021EBD0, or 0 out of range. */
s32 station_screen_get_mission_record(s32 index) {
    s32 records = *(s32 *)((u8 *)D_0021EBD0 + 0xAC);
    s32 temp_4;
    if (index < 0) goto block_6;
    if (index < 8) goto block_3;
    temp_4 = index - 8;
    goto block_5;
block_3:
    return records + (index << 5);
block_5:
    if (temp_4 < 0x38) goto block_7;
block_6:
    return 0;
block_7:
    return records + 0x100 + (temp_4 << 5);
}
