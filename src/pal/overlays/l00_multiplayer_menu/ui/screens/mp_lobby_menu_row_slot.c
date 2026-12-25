#include "common.h"
#include "names/pal/levels.h"
/* Full native lookup; address arithmetic wraps in the target word width. */
extern u8 *D_L00_0021E070;
/* Returns the lobby slot shown on a menu row, or -1 when the row is empty, there is no roster or
   the slot has no player. */
s32 mp_lobby_menu_row_slot(const u8 *page,s32 row)
{
    s32 slot=*(const s32 *)((u32)page+((u32)row<<2)+0x270U);
    if(slot<0 || D_L00_0021E070==0 ||
       *(u8 *)((u32)D_L00_0021E070+(u32)slot+0x104U)==255)slot=-1;
    return slot;
}
