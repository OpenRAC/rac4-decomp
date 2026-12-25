#include "common.h"

extern s32 func_004BEF28(s32);
extern u8 D_1F87F0[];

// Returns 1 if func_004BEF28 gives a negative value; otherwise bit 1 of the byte at offset 8 of the 0xC-byte entry, inverted.
s32 func_004BEF80(s32 cup) {
    s32 record;
    s32 locked;
    s32 byte;

    record = func_004BEF28(cup);
    locked = 1;
    if (record >= 0) {
        byte = D_1F87F0[record * 0xC + 8];
        locked = ((byte >> 1) & 1) ^ 1;
    }
    return locked;
}
