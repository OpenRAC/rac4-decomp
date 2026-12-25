/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"

extern s32 D_003D2830[];
/* Returns the word at index i of the table D_003D2830, the popup id of tip i. */
s32 func_004CE428(s32 tip) {
    return D_003D2830[tip];
}
