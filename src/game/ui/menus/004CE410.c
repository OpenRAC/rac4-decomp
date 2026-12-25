/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"

extern s32 D_003D27D8[];
/* Returns the word at index i of the table D_003D27D8, used as the text id of tip i. */
s32 func_004CE410(s32 tip) {
    return D_003D27D8[tip];
}
