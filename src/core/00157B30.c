#include "common.h"
#include "names/resident_data.h"

typedef union {
    u8 b[8];
    unsigned long q;
    struct { u32 a : 1; } f;
    u16 h[4];
} PackedOptions;

typedef struct {
    u8 pad0[8];
    u32 x8;
    u32 xC;
    u32 x10;
    u8 pad14[0xB3 - 0x14];
    u8 xB3;
    u8 padB4[0xBD - 0xB4];
    u8 language;
} BootSettings;

extern BootSettings D_00171D38;
extern s32 progressive_scan;
extern s32 D_0021DAA8;
extern s32 D_0021DAAC;

/* Unpacks the boot options written as 16 hex digits into the boot settings. */
void func_00157B30(char *text) {
    PackedOptions packed;
    u8 *cursor = (u8 *)text;
    u8 *out = packed.b;
    s32 hi, lo;
    s32 bits_from_1, bits_from_25, bits_from_2, bits_from_3, bits_from_14;
    while (*cursor != 0) {
        hi = -1;
        lo = -1;
        if (*cursor >= '0' && *cursor <= '9') {
            hi = *cursor - '0';
        } else if (*cursor >= 'A' && *cursor <= 'F') {
            hi = *cursor - 'A' + 10;
        }
        if (cursor[1] >= '0' && cursor[1] <= '9') {
            lo = cursor[1] - '0';
        } else if (cursor[1] >= 'A' && cursor[1] <= 'F') {
            lo = cursor[1] - 'A' + 10;
        }
        cursor += 2;
        *out++ = (hi << 4) + lo;
    }
    bits_from_1 = (s32)(packed.q >> 1);
    bits_from_2 = (s32)(packed.q >> 2);
    bits_from_3 = (s32)(packed.q >> 3);
    bits_from_14 = (s32)(packed.q >> 14);
    bits_from_25 = (s32)(packed.q >> 25);
    progressive_scan = bits_from_1 & 1;
    D_00171D38.xB3 = packed.f.a;
    D_00171D38.x8 = bits_from_2 & 1;
    D_00171D38.xC = bits_from_3 & 0x7FF;
    D_00171D38.x10 = bits_from_14 & 0x7FF;
    D_00171D38.language = bits_from_25 & 7;
    D_0021DAA8 = packed.h[2];
    D_0021DAAC = packed.h[3];
}
