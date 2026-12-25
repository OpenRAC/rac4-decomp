/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01ED9310(void *);
extern s32 func_01ED94F0(void *, s32);

// Sets the low nibble of the word at +0x24 to mode, clears +0x2C when mode < 3, then calls func_01ED94F0 and flags +0x4 on success.
s32 func_01ED9A30(void *slot, u32 mode, s32 out_id) {
    s32 temp_a1;
    s32 r;

    if (func_01ED9310(slot) == 0) {
        return -0x15;
    }
    temp_a1 = *(s32 *)((u8 *)slot + 0x24);
    if ((temp_a1 & 0xF) == mode) {
        return 0;
    }
    *(s32 *)((u8 *)slot + 0x24) = (temp_a1 & ~0xF) | (mode & 0xF);
    if (mode < 3U) {
        *(s32 *)((u8 *)slot + 0x2C) = 0;
    }
    r = func_01ED94F0(slot, out_id);
    if (r == 0) {
        *(s32 *)((u8 *)slot + 0x4) = 1;
    }
    return r;
}
