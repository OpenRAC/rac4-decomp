/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C35D8 (src/levels/39_multiplayer_menu/L39_004C3428.c, GPL-3.0), the same code in both games. */

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
typedef struct Type1 {
    s32 f0;
} Type1;
typedef struct Type2 {
    u8 pad0[0x18];
    s32 cert_store;
    u8 pad1c[0x74];
    s32 f90;
    s32 f94;
    s32 custom_verify_callback;
    s32 custom_verify_argument;
} Type2;
typedef struct Type3 {
    u8 pad0[0xDC];
    Type2 *ctx;
    u8 padE0[8];
    long verify_result;
} Type3;
extern s32 ssl_dispatch_custom_verify(void *, void *, s32, s32, void *);
extern s32 ssl_dispatch_chain_verify(void *, void *, s32, s32, s32, void *);
extern void err_clear_error(void);
/* Verifies the peer's certificate chain, with the context's custom callback when set and the
   default chain check otherwise. Returns the verification result. */
s32 ssl_verify_peer_chain(Type3 *ssl, Type1 *chain) {
    Type2 *ctx;
    s32 ret;
    if (chain == 0 || chain->f0 == 0) {
        return 0;
    }
    ctx = ssl->ctx;
    if (ctx->custom_verify_callback != 0) {
        ret = ssl_dispatch_custom_verify(ssl, chain, ctx->custom_verify_callback, ctx->custom_verify_argument, &ssl->verify_result);
    } else {
        ret = ssl_dispatch_chain_verify(ssl, chain, ctx->cert_store, ctx->f90, ctx->f94, &ssl->verify_result);
    }
    if (ssl->verify_result == 0x32) {
        ERR_put_error(0x14, 0xD0, 0xC2, 0, 0);
    }
    if (ret != 0) {
        err_clear_error();
    }
    return ret;
}
