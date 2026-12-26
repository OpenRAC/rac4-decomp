/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B5000 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct {
    u8 pad0[0xC];
    u8 *buf;
    s32 *len;
} DnasReadTaggedPayloadView;

/* Fill the tagged reply buffer from src and return the previously
 * decoded length. */
s32 dnas_read_tagged_payload(u8 *src, DnasReadTaggedPayloadView *reply) {
    u8 *buf;
    s32 n;
    s32 i;

    DNAS_BEGIN(func_L00_004F0E00, 0, func_L00_004F9150);
    buf = reply->buf;
    n = *reply->len;
    for (i = 0; i < n; i++) {
        buf[i] = src[i];
    }
    DNAS_END(func_L00_004F0E00, 0, func_L00_004F9150);
    return n;
}
