/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed(s32 offset, s32 count, s32 *excluded);

static inline u32 rotateLeft13(u32 value)
{
    return ((value << 13) & 0xFFFFE000) | (value >> 19);
}

/* Transform each word whose byte offset is not excluded. */
s32 func_004036B0__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = rotateLeft13(value) ^ 0x09F8ED17;
        }
    }
    return 0;
}

static inline u32 rotateLeft8(u32 value)
{
    return ((value << 8) & 0xFFFFFF00) | (value >> 24);
}

static inline u32 shuffleWord(u32 value)
{
    u32 middle = (value << 16) & 0x00FF0000;
    middle |= ((s32)value >> 8) & 0xFF;
    middle |= (value << 8) & 0xFF000000;
    middle |= ((s32)value >> 16) & 0xFF00;
    return middle;
}

s32 func_00403770__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = shuffleWord(rotateLeft8(value) ^ 0xA95128C3);
        }
    }
    return 0;
}

s32 func_00403870__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = rotateLeft8(rotateLeft13(shuffleWord(value))) ^ 0x09F8ED17;
        }
    }
    return 0;
}

s32 func_00403988__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = value ^ 0x09F8ED17;
        }
    }
    return 0;
}

s32 func_00403A28__pal(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = value ^ 0xA95128C3;
        }
    }
    return 0;
}
