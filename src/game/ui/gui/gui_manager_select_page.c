/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E71C8 (NTSC-U func_003E7080, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 gui_table_ref_is_set(s32 *);
/* Makes page slot index the manager's current page when the slot (below 8) is filled; returns 1 on
   success. */
s32 gui_manager_select_page(s32 *manager, s32 index) {
    u8 *t;
    if (gui_table_ref_is_set(manager) != 0) {
        return 0;
    }
    t = (u8 *)manager[1];
    if (t != 0 && (u32)index < 8 && *(s32 *)(t + (index << 2)) != 0) {
        *(s32 *)(t + 0x14) = index;
        return 1;
    }
    return 0;
}
