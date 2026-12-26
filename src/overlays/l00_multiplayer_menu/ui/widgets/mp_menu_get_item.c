/* cflags: @ee29 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/ui/widgets/mp_menu_get_item.c, with the US names. */
#include "common.h"
#include "names/levels.h"
/* Returns the child widget at the index, or 0 when past the count. */
s32 mp_menu_get_item(const u8 *menu,s32 index)
{
    if(index>=*(const s32 *)(menu+0x120))return 0;
    return *(const s32 *)((u32)menu+((u32)index<<2)+0x124U);
}
