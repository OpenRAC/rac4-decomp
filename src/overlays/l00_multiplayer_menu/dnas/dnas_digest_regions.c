/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3160 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern void dnas_sha1_mp_menu(u8 *, s32, u8 *);

/* Digest the indicated input regions and fold the partial results into out.
 * Return zero. */
s32 dnas_digest_regions(s32 size, u8 *input, s32 selector, u32 lengths, u32 offsets, u8 *out) {
    u8 combined[0x14];
    u8 digest[0x14];
    u32 i;
    u32 offset;
    s32 divisor = 3;
    s32 quotient;

    DNAS_BEGIN(func_L00_0050EF60, 0, func_L00_005336A0);
    {
        u8 *d = combined;
        u32 j;
        for (j = 0; j < 0x14; j++) {
            d[j] = 0;
        }
    }
    {
        u8 *d = digest;
        u32 j;
        for (j = 0; j < 0x14; j++) {
            d[j] = 0;
        }
    }
    quotient = selector / divisor;
    offset = offsets & 0xFF;
    dnas_sha1_mp_menu(input + offset, lengths & 0xFF, digest);
    offset = (offsets >> 8) & 0xFF;
    dnas_sha1_mp_menu(input + offset, (lengths >> 8) & 0xFF, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    offset = (offsets >> 16) & 0xFF;
    dnas_sha1_mp_menu(input + offset, (lengths >> 16) & 0xFF, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    offset = offsets >> 24;
    dnas_sha1_mp_menu(input + offset, lengths >> 24, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    for (i = 0; i < 8; i++) {
        out[i] = combined[i] ^ combined[i + 8];
    }
    for (i = 0; i < 4; i++) {
        out[i] ^= combined[i + 0x10];
    }
    DNAS_END(func_L00_0050EF60, 0, func_L00_005336A0);
    return 0;
}
