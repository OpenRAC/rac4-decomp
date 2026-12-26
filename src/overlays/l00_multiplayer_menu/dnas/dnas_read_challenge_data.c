/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D2828 (src/levels/39_multiplayer_menu/L39_004D2710.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern void dnas_digest_regions(s32, s32, u8, u32, u32, u8 *);
extern s32 dnas_decode_challenge_pair(s32, s32, s32);
extern s32 dnas_random_menu(void);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(void *dst, void *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        ((u8 *)dst)[i] = ((u8 *)src)[i];
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Process the challenge fields against input and fill the reply bytes
 * at output. Return 1 or -1. */
s32 dnas_read_challenge_data(s32 input_size, s32 input, u8 *challenge, s32 output) {
    u8 digest[16];
    u8 key[16];
    u32 lengths;
    u32 offsets;
    s32 ret;

    DNAS_BEGIN(func_L00_0050E628, 0, func_L00_005336A0);
    copy(&lengths, challenge, 4);
    copy(&offsets, challenge + 4, 4);
    dnas_digest_regions(input_size, input, challenge[0x18], lengths, offsets, digest);
    copy(key, challenge + 8, 16);
    ret = -1;
    if (dnas_decode_challenge_pair((s32)digest, (s32)key, output) >= 0) {
        ret = 1;
    }
    lengths = 0;
    offsets = 0;
    randfill(digest, 8);
    randfill(key, 16);
    DNAS_END(func_L00_0050E628, 0, func_L00_005336A0);
    return ret;
}
