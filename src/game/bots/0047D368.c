/* cflags: -G0 */
#include "common.h"

extern s32 func_0047D4E8();
extern u8 D_00171B80[];

/* Sets byte flag index both in the squad state (at +0x1F4) and in the block at D_00171B80, and
   returns the squad state address plus the index. */
s32 func_0047D368(s32 index) {
    s32 squad = func_0047D4E8();
    (*(u8 *)(((squad + index) + 0x1F4))) = 1;
    (*(u8 *)(((index + ((s32)D_00171B80)) + 0))) = 1;
    return (squad + index);
}
