/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F55A0 (src/levels/39_multiplayer_menu/L39_004F55A0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct CbcIvBuffers { void *buf_a; void *buf_b; void *buf_c; s32 n; } CbcIvBuffers;

extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);

/* Wipes and frees the three key buffers made by hmac_key_buffers_init (third, first, then second). A null pointer is ignored. Returns 0. */
s32 cbc_iv_buffers_free(CbcIvBuffers *bufs) {
    if (bufs == 0) {
        return 0;
    }
    if (bufs->buf_c != 0) {
        mem_set_checked(bufs->buf_c, 0, bufs->n);
        lib_free(bufs->buf_c);
    }
    if (bufs->buf_a != 0) {
        mem_set_checked(bufs->buf_a, 0, bufs->n);
        lib_free(bufs->buf_a);
    }
    if (bufs->buf_b == 0) {
        return 0;
    }
    mem_set_checked(bufs->buf_b, 0, bufs->n);
    lib_free(bufs->buf_b);
    return 0;
}
