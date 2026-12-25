/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121890 (NTSC-U func_00121890, commit 403f30a9) */
#include "common.h"

extern s32 D_003D11D0[];
/* Returns entry i of the word table at D_003D11D0. */
s32 func_004978C0(s32 i) {
    return D_003D11D0[i];
}
