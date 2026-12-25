#include "common.h"

extern s32 func_004BEF28(s32);
extern u8 D_1F87F0[];

// Returns 0 if func_004BEF28 gives a value not above zero; otherwise bit 2 of the byte at offset 8 of the 0xC-byte entry, inverted.
s32 func_004BEFD0(s32 cup) {
    s32 record;
    s32 result;
    s32 byte;

    record = func_004BEF28(cup);
    result = 0;
    if (record > 0) {
        byte = D_1F87F0[record * 0xC + 8];
        result = ((byte >> 2) & 1) ^ 1;
    }
    return result;
}
