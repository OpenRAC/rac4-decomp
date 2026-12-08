#include "common.h"

extern s32 func_004BEF28(s32);
extern u8 D_1F87F0[];

// Returns 1 if func_004BEF28 gives a negative value; otherwise bit 1 of the byte at offset 8 of the 0xC-byte entry, inverted.
s32 func_004BEF80(s32 arg0) {
    s32 temp_v0;
    s32 var_a0;
    s32 byte;

    temp_v0 = func_004BEF28(arg0);
    var_a0 = 1;
    if (temp_v0 >= 0) {
        byte = D_1F87F0[temp_v0 * 0xC + 8];
        var_a0 = ((byte >> 1) & 1) ^ 1;
    }
    return var_a0;
}
