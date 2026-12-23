/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_0051E198(s32 offset, s32 count, const s32 *excluded);

static inline u32 rotateRight8(u32 value)
{
    return (((s32)value >> 8) & 0x00FFFFFF) | ((value << 24) & 0xFF000000);
}

static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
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

typedef s32 (*WordOperation)(s32, s32, s32, s32, const s32 *);

s32 func_L00_004F9DA0(s32 address, s32 end, s32 base, s32 count, const s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_L00_0051E198(address - base, count, excluded) > 0) {
            *(u32 *)address = restoreWord(*(u32 *)address);
        }
    }
    return 0;
}

s32 func_L00_004F9E78(s32 address, s32 end, s32 base, s32 count, const s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_L00_0051E198(address - base, count, excluded) > 0) {
            *(u32 *)address = rotateRight13(*(u32 *)address ^ 0x09F8ED17);
        }
    }
    return 0;
}

s32 func_L00_004F9F50(s32 address, s32 end, s32 base, s32 count, const s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_L00_0051E198(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = rotateRight8(restoreWord(value) ^ 0xA95128C3);
        }
    }
    return 0;
}

s32 func_L00_004FA060(s32 address, s32 end, s32 base, s32 count, const s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_L00_0051E198(address - base, count, excluded) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = restoreWord(rotateRight13(rotateRight8(value ^ 0x09F8ED17)));
        }
    }
    return 0;
}
