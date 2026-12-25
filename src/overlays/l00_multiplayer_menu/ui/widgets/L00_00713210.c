/* cflags: @ee29 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/ui/widgets/L00_00717030.c, with the US names. */
#include "common.h"
/* Returns the child widget at the index, or 0 when past the count. */
s32 func_L00_00713210(const u8 *menu,s32 index)
{
    if(index>=*(const s32 *)(menu+0x120))return 0;
    return *(const s32 *)((u32)menu+((u32)index<<2)+0x124U);
}
