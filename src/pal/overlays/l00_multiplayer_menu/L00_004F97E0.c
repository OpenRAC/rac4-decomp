/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_004BDC08, func_L39_004BD5B8, func_L39_004BD658, func_L39_004BD6F8, func_L39_004BD7A8, func_L39_004BD858, func_L39_004BD930, func_L39_004BD9F0, func_L39_004BDAF0. */
#include "common.h"

typedef s32 (*PalMenuWordTransform)(s32, s32, s32, s32, s32 *);

extern PalMenuWordTransform D_L00_00498DD8[];
extern u32 func_L00_0051E6D8(s32);
extern s32 func_L00_0051E198(s32, s32, s32 *);

/* Run the selected operations in order, leaving the skipped word offsets alone. */
s32 func_L00_004F97E0(s32 cursor, s32 end, s32 base, s32 selection, s32 skipCount, s32 *skipOffsets)
{
    u32 operations = func_L00_0051E6D8(selection);
    s32 count = operations >> 28;
    s32 i;

    for (i = 0; i < count; i++) {
        D_L00_00498DD8[((s32)operations >> (i * 4)) & 0xF](cursor, end, base, skipCount, skipOffsets);
    }
    return 0;
}

s32 func_L00_004F98B8(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0x09F8ED17;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 func_L00_004F9958(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0xA95128C3;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 func_L00_004F99F8(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            *(u32 *)cursor = ((word << 13) & 0xFFFFE000) | ((word >> 19) & 0x1FFF);
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 func_L00_004F9AA8(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            *(u32 *)cursor = ((word << 8) & 0xFFFFFF00) | ((word >> 24) & 0xFF);
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 func_L00_004F9B58(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            *(s32 *)cursor = ((s32)((u32)word << 16) & 0x00FF0000) | ((word >> 8) & 0xFF) |
                             ((s32)((u32)word << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
        }
    }
    return 0;
}

s32 func_L00_004F9C30(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            *(u32 *)cursor = (((word << 13) & 0xFFFFE000) | (word >> 19)) ^ 0x09F8ED17;
        }
    }
    return 0;
}

s32 func_L00_004F9CF0(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            s32 adjusted = ((word << 8) & 0xFFFFFF00) | (word >> 24);
            adjusted ^= 0xA95128C3;
            *(s32 *)cursor = ((s32)((u32)adjusted << 16) & 0x00FF0000) | ((adjusted >> 8) & 0xFF) |
                             ((s32)((u32)adjusted << 8) & 0xFF000000) | ((adjusted >> 16) & 0xFF00);
        }
    }
    return 0;
}

s32 func_L00_004F9DF0(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            u32 reordered = ((s32)((u32)word << 16) & 0x00FF0000) | ((word >> 8) & 0xFF) |
                            ((s32)((u32)word << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
            u32 rotated = ((reordered << 13) & 0xFFFFE000) | (reordered >> 19);
            u32 shifted = ((rotated << 8) & 0xFFFFFF00) | (rotated >> 24);
            *(s32 *)cursor = shifted ^ 0x09F8ED17;
        }
    }
    return 0;
}
