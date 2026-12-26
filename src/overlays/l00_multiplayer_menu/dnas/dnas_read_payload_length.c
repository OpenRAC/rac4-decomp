/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B54C8 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct {
    u8 pad0[8];
    u8 *buf;
} DnasReadPayloadLengthView;

extern u32 dnas_swap_u32_mp_menu(u32);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Read the four bytes at src into the untagged reply length at dst.
 * Return 4 or -106 outside 1 through 32768. */
s32 dnas_read_payload_length(u8 *src, DnasReadPayloadLengthView *dst) {
    u32 length;
    s32 ret;
    u32 decoded;

    DNAS_BEGIN(func_L00_004F12C8, 0, func_L00_004F9150);
    ret = 4;
    copy((u8 *)&length, src, 4);
    decoded = dnas_swap_u32_mp_menu(length);
    length = decoded;
    if (decoded == 0 || length > 0x8000) {
        ret = -106;
    } else {
        copy(dst->buf, (u8 *)&length, 4);
    }
    DNAS_END(func_L00_004F12C8, 0, func_L00_004F9150);
    return ret;
}
