/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012DDC8 (NTSC-U func_0012DDC8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 func_0013A160();
extern s32 D_00167BF8[];
/* Creates a directory on a memory card through the open request with flag 0x40, and on success
   records command 11 as the pending memory card operation. */
s32 mc_mkdir(s32 port, s32 slot, s32 path) {
    s32 result = func_0013A160(port, slot, path, 0x40);
    if (result == 0) {
        D_00167BF8[0] = 0xB;
    }
    return result;
}
