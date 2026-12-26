/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 tip_title_text_ids[];
/* Returns the word at index i of the table `tip_title_text_ids`, used as the text id of tip i. */
s32 tip_get_title_text_id(s32 tip) {
    return tip_title_text_ids[tip];
}
