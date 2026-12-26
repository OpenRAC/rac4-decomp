/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 tip_popup_ids[];
/* Returns the word at index i of the table `tip_popup_ids`, the popup id of tip i. */
s32 tip_get_popup_id(s32 tip) {
    return tip_popup_ids[tip];
}
