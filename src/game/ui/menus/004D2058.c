/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"

extern s32 D_003D2988[];
/* Returns the word at index i of the table D_003D2988. */
s32 func_004D2058(s32 index) {
    return D_003D2988[index];
}
