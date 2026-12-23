/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00405CF8(s32 offset, s32 count, s32 *excluded);

static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
}

s32 func_00409540__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            *(u32 *)address = rotateRight13(*(u32 *)address ^ 0x09F8ED17);
        }
    }
    return 0;
}

static inline u32 rotateRight8(u32 value)
{
    return (((s32)value >> 8) & 0x00FFFFFF) | ((value << 24) & 0xFF000000);
}

static inline u32 restoreWord(u32 value)
{
    u32 middle = (value << 8) & 0xFF00;
    u32 outer;

    middle |= ((s32)value >> 8) & 0x00FF0000;
    outer = ((s32)value >> 16) & 0xFF;
    outer |= (value << 16) & 0xFF000000;
    return middle | outer;
}

s32 func_00409618__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = rotateRight8(restoreWord(value) ^ 0xA95128C3);
        }
    }
    return 0;
}

s32 func_00409728__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = restoreWord(rotateRight13(rotateRight8(value ^ 0x09F8ED17)));
        }
    }
    return 0;
}

s32 func_00409850__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            *(u32 *)address = *(u32 *)address ^ 0x09F8ED17;
        }
    }
    return 0;
}

s32 func_004098F0__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            *(u32 *)address = *(u32 *)address ^ 0xA95128C3;
        }
    }
    return 0;
}

s32 func_00409990__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 13) & 0x7FFFF) | (((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}

s32 func_00409A50__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 8) & 0xFFFFFF) | (((u32)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
