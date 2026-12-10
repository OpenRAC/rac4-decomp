/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_004F8148, func_L39_004F8690, func_L39_004F87A0, func_L39_004F8220, func_L39_004F82C0, func_L39_004F8360, func_L39_004F8420, func_L39_004F84E0. */
#include "common.h"

typedef s32 (*PalMenuWordTransform)(s32, s32, s32, s32, s32 *);

extern PalMenuWordTransform D_L00_004A9B60[];
extern u32 func_L00_00565650(s32);
extern s32 func_L00_00565110(s32, s32, s32 *);

/* Run the selected operations in order, leaving the skipped word offsets alone. */
s32 func_L00_005656B8(s32 cursor, s32 end, s32 base, s32 selection, s32 skipCount, s32 *skipOffsets)
{
    u32 operations = func_L00_00565650(selection);
    s32 count = operations >> 28;
    s32 i;

    for (i = 0; i < count; i++) {
        D_L00_004A9B60[((s32)operations >> (i * 4)) & 0xF](cursor, end, base, skipCount, skipOffsets);
    }
    return 0;
}

s32 func_L00_00565D18(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_00565110(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            s32 adjusted = (((s32)((u32)word << 8) & 0xFF00) | ((word >> 8) & 0xFF0000)) |
                           (((word >> 16) & 0xFF) | ((s32)((u32)word << 16) & 0xFF000000));
            adjusted ^= 0xA95128C3;
            *(s32 *)cursor = ((adjusted >> 8) & 0xFFFFFF) |
                             ((s32)((u32)adjusted << 24) & 0xFF000000);
        }
    }
    return 0;
}

s32 func_L00_00565E28(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_00565110(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor ^ 0x09F8ED17;
            s32 firstRotation = ((word >> 8) & 0xFFFFFF) | ((s32)((u32)word << 24) & 0xFF000000);
            s32 secondRotation = ((firstRotation >> 13) & 0x7FFFF) |
                                 ((s32)((u32)firstRotation << 19) & 0xFFF80000);
            *(s32 *)cursor = (((s32)((u32)secondRotation << 8) & 0xFF00) |
                              ((secondRotation >> 8) & 0xFF0000)) |
                             (((secondRotation >> 16) & 0xFF) |
                              ((s32)((u32)secondRotation << 16) & 0xFF000000));
        }
    }
    return 0;
}

s32 func_L00_00565F50(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (func_L00_00565110(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0x09F8ED17;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 func_L00_00565FF0(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (func_L00_00565110(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0xA95128C3;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 func_L00_00566090(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_00565110(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            *(s32 *)cursor = ((word >> 13) & 0x7FFFF) | ((s32)((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}

s32 func_L00_00566150(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_00565110(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            *(s32 *)cursor = ((word >> 8) & 0xFFFFFF) | ((s32)((u32)word << 24) & 0xFF000000);
        }
    }
    return 0;
}

s32 func_L00_00566210(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (func_L00_00565110(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            *(s32 *)cursor = (((s32)((u32)word << 8) & 0xFF00) | ((word >> 8) & 0xFF0000)) |
                             (((word >> 16) & 0xFF) | ((s32)((u32)word << 16) & 0xFF000000));
        }
    }
    return 0;
}
