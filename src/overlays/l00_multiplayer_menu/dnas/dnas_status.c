/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_initialized[];
extern u8 dnas_request[];

// Copy a 16-byte block into arg0 if `dnas_initialized` is set, keeping arg0's word at offset 0xC.
s32 dnas_status(u8 *arg0) {
    s32 saved = *(s32 *)(arg0 + 0xC);
    u8 *src;
    u32 i;

    if (arg0 == 0) {
        return -0xB;
    }
    if (dnas_initialized[0] == 0) {
        return -8;
    }
    src = dnas_request;
    for (i = 0; i < 0x10; i++) {
        arg0[i] = src[i];
    }
    *(s32 *)(arg0 + 0xC) = saved;
    return 0;
}
