/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5050 (src/levels/39_multiplayer_menu/L39_004F5050.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct S { void *buf_a; void *buf_b; void *buf_c; s32 n; } S;
typedef struct S2 { void *key; s32 n; } S2;

extern void *lib_malloc(void *n);
extern void func_00403330(void *dst, const void *src, u32 n);

/* Allocates three buffers of the key length and fills two of them with buf_a copy of the key (the third stays empty). It looks like the ipad and opad working copies of an HMAC key plus buf_a scratch buffer.
 * Parameters: p receives the three buffers and the length, q is the key (pointer and length). Returns 0, or 0x10 when an allocation fails. */
s32 func_003FD670(S *bufs, s32 unused, S2 *in_key) {
    s32 n = in_key->n;
    bufs->n = n;
    if ((bufs->buf_a = lib_malloc((void *)n)) == 0) {
        return 0x10;
    }
    if ((bufs->buf_b = lib_malloc((void *)n)) == 0) {
        return 0x10;
    }
    if ((bufs->buf_c = lib_malloc((void *)n)) == 0) {
        return 0x10;
    }
    func_00403330(bufs->buf_a, in_key->key, n);
    func_00403330(bufs->buf_b, in_key->key, n);
    return 0;
}
