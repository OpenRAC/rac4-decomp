#include "common.h"

extern u8 *func_0046C1F0(s32, s32);

/* Spawns a sweeping arc effect (class 0x275E) that lasts 150 frames and runs between the two
   given path records; the third value is stored too. */
void func_L11_00408DE8(s32 start_node, s32 end_node, s32 arg2) {
    u8 *moby = func_0046C1F0(0x275E, 0x10);
    if (moby != NULL) {
        s32 *vars = *(s32 **)(moby + 0xAC);
        moby[0x30] = 0xFF;
        vars[0] = 0x96;
        vars[2] = end_node;
        vars[3] = arg2;
        vars[1] = start_node;
    }
}
