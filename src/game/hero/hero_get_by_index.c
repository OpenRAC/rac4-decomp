/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 hero_list[];
/* Returns the hero pointer in slot i. */
s32 hero_get_by_index(s32 i) {
    return hero_list[i];
}
