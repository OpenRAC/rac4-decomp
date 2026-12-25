#include "common.h"

extern u8 D_1F87F0[];

/* Maps cup (0..4) to a value, then returns whether byte 9 of that 0xC-byte entry is nonzero. */
s32 func_004BF020(s32 cup) {
    s32 record = -1;
    s32 result;
    switch (cup) {
    case 0:
        record = 0x25;
        break;
    case 1:
        record = 0xF;
        break;
    case 2:
        record = 0x17;
        break;
    case 3:
        record = 0x26;
        break;
    case 4:
        record = 0x27;
        break;
    }
    result = 0;
    if (record > 0) {
        result = D_1F87F0[record * 12 + 9] != 0;
    }
    return result;
}
