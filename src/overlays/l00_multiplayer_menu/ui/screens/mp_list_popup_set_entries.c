#include "common.h"
#include "names/levels.h"
/* Fills the list popup with up to 256 entries and resets its first row and selection. */
void mp_list_popup_set_entries(u8 *menu, const u32 *entries, s32 count)
{
    s32 index;
    if (count > 256)
        count = 256;
    *(s32 *)(menu + 0x668) = 0;
    *(s32 *)(menu + 0x660) = count;
    *(s32 *)(menu + 0x664) = 0;
    for (index = 0; index < *(s32 *)(menu + 0x660); index++) {
        *(u32 *)(menu + 0x260 + index * 4) = *entries++;
    }
}
