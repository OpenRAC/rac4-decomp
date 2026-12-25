#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *match_setup;
/* Returns the lobby slot shown on a menu row, or -1 when the row is empty, there is no roster or
   the slot has no player. */
s32 mp_lobby_menu_row_slot(const u8 *page,s32 row)
{
    s32 slot=*(const s32 *)((u32)page+((u32)row<<2)+0x270U);
    if(slot<0 || match_setup==0 ||
       *(u8 *)((u32)match_setup+(u32)slot+0x104U)==255)slot=-1;
    return slot;
}
