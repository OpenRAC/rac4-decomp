/* cflags: @ee29 */
#include "common.h"

extern s8 D_004B0780[];
/* Counts significant bits using the nibble lookup table. */
s32 func_L00_00546E70(u64 value) {
    s32 shift;
    if (value & 0xFFFFFFFF00000000ULL) {
        if (value & 0xFFFF000000000000ULL) shift = value & 0xFF00000000000000ULL ? 56 : 48;
        else shift = value & 0x0000FF0000000000ULL ? 40 : 32;
    } else if (value & 0xFFFF0000ULL) shift = value & 0xFF000000ULL ? 24 : 16;
    else shift = value & 0xFF00ULL ? 8 : 0;
    value >>= shift;
    if (value & 0xF0) return D_004B0780[(s32)(value >> 4)] + shift + 4;
    return D_004B0780[(s32)value] + shift;
}
