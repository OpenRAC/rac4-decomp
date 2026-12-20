/* cflags: @ee29 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/L00_00717030.c, with the US names. */
#include "common.h"
s32 func_L00_00713210(const u8 *object,s32 index)
{
    if(index>=*(const s32 *)(object+0x120))return 0;
    return *(const s32 *)((u32)object+((u32)index<<2)+0x124U);
}
