/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 picture_list_title_text_ids[];
/* Returns the word at index i of the table `picture_list_title_text_ids`. */
s32 picture_list_get_title_text_id(s32 index) {
    return picture_list_title_text_ids[index];
}
