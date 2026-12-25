/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CBDC0). */
extern s32 SSL_state();
extern s32 ssl_ctx_remove_session(void *, void *);

/* If a connection has a session, has not sent its shutdown and is past the handshake, marks the
   session not resumable and removes it from the cache. Returns 1 if it did, else 0. */
s32 ssl_clear_bad_session(u8 *ssl) {
    if (*(s32 *)(ssl + 0xB0) != 0 && !(*(s32 *)(ssl + 0x2C) & 1)
        && (SSL_state() & 0x3000) != SSL_state(ssl)
        && !(SSL_state(ssl) & 0x4000)
        && SSL_state(ssl) != 3) {
        *(s32 *)(*(u8 **)(ssl + 0xB0) + 0x8C) = 1;
        ssl_ctx_remove_session(*(void **)(ssl + 0xDC), *(void **)(ssl + 0xB0));
        return 1;
    }
    return 0;
}
