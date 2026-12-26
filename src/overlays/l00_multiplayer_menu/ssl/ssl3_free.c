/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C2588 (src/levels/39_multiplayer_menu/L39_004C2588.c, GPL-3.0), the same code in both games. */

typedef struct {
    u8 pad0[0x94];
    void *read_buffer;
    u8 pad98[0x14];
    void *write_buffer;
    u8 padB0[0x18];
    void *fC8;
    u8 padCC[0x2C];
    void *fF8;
    void *fFC;
} Ssl3State;
typedef struct { u8 pad0[0x54]; Ssl3State *f54; } SslConnection;
extern void evp_md_ctx_free(void *);
extern void crypto_free(void *);
extern void ssl3_cleanup_handshake(void *);
extern void libc_memset(void *, s32, s32);
/* Frees the handshake digest contexts, buffers and handshake data held by the connection's SSLv3
   state, then frees the state itself. */
void ssl3_free(SslConnection *ssl) {
    if (ssl->f54->fF8 != 0) {
        evp_md_ctx_free(ssl->f54->fF8);
    }
    if (ssl->f54->fFC != 0) {
        evp_md_ctx_free(ssl->f54->fFC);
    }
    if (ssl->f54->read_buffer != 0) {
        crypto_free(ssl->f54->read_buffer);
    }
    if (ssl->f54->write_buffer != 0) {
        crypto_free(ssl->f54->write_buffer);
    }
    if (ssl->f54->fC8 != 0) {
        crypto_free(ssl->f54->fC8);
    }
    ssl3_cleanup_handshake(ssl);
    libc_memset(ssl->f54, 0, 0x198);
    crypto_free(ssl->f54);
    ssl->f54 = 0;
}
