#include "common.h"
#include "names/levels.h"
s32 cell_list_spawn_sparks(void *, s32, s32); /* extern */

/* When the flag at +0x406 is set, calls `cell_list_spawn_sparks` on the block at +0x2A0 with two
   colors. */
void squad_draw_cell_sparks(void *squad) {
    if ((squad != NULL) && ((*(u8 *)((u8 *)(squad) + 0x406)) != 0)) {
        cell_list_spawn_sparks(squad + 0x2A0, 0x80000080, 0x80800060);
    }
}
