#include "common.h"
#include "names/pal/levels.h"

/* Encode a big-endian 16-bit value. The wider branches of the original encoder are unreachable here. */
void ucs2_to_utf8_char(const u8 *input, u8 *output)
{
    u8 high;
    u8 low;
    s32 value;
    u32 masked;

    high = input[0];
    low = input[1];
    value = (high << 8) | low;
    masked = value & 0xFFFF;
    if (masked < 0x80U) {
        output[1] = 0;
        output[0] = (u8)(value & 0x7F);
        return;
    }
    if ((u32)(masked - 0x80) < 0x780U) {
        output[1] = (u8)((value & 0x3F) | 0x80);
        output[0] = (u8)(((masked >> 6) & 0x1F) | 0xC0);
        output[2] = 0;
        return;
    }
    if ((u32)(masked - 0x800) <= 0xF7FFU) {
        output[0] = (u8)((masked >> 0xC) | 0xE0);
        output[1] = (u8)(((masked >> 6) & 0x3F) | 0x80);
        output[2] = (u8)((value & 0x3F) | 0x80);
        output[3] = 0;
        return;
    }
    if (masked >= 0x10000U && masked < 0x200000U) {
        output[0] = (u8)(((masked >> 18) & 0x7) | 0xF0);
        output[1] = (u8)(((masked >> 12) & 0x3F) | 0x80);
        output[2] = (u8)(((masked >> 6) & 0x3F) | 0x80);
        output[3] = (u8)((value & 0x3F) | 0x80);
        output[4] = 0;
        return;
    }
    if (masked >= 0x200000U && masked < 0x4000000U) {
        output[0] = (u8)(((masked >> 24) & 0x3) | 0xF8);
        output[1] = (u8)(((masked >> 18) & 0x3F) | 0x80);
        output[2] = (u8)(((masked >> 12) & 0x3F) | 0x80);
        output[3] = (u8)(((masked >> 6) & 0x3F) | 0x80);
        output[4] = (u8)((value & 0x3F) | 0x80);
        output[5] = 0;
        return;
    }
    if (masked >= 0x4000000U && masked < 0x80000000U) {
        output[0] = (u8)(((masked >> 30) & 0x1) | 0xFC);
        output[1] = (u8)(((masked >> 24) & 0x3F) | 0x80);
        output[2] = (u8)(((masked >> 18) & 0x3F) | 0x80);
        output[3] = (u8)(((masked >> 12) & 0x3F) | 0x80);
        output[4] = (u8)(((masked >> 6) & 0x3F) | 0x80);
        output[5] = (u8)((value & 0x3F) | 0x80);
        output[6] = 0;
    }
}
