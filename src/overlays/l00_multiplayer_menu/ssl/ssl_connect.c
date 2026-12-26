/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 SSL_clear(void *, s32);         /* extern */
s32 SSL_state();                      /* extern */

/* Puts the connection in connect state if it is not already set up, then runs the method's
   connect handshake and returns its result. */
s32 SSL_connect(void *ssl) {
    if (!(SSL_state() & 0x3000) || (SSL_state(ssl) & 0x4000)) {
        SSL_clear(ssl, 0);
    }
    return (*(s32 (**)(void *))((u8 *)((*(void **)((u8 *)(ssl) + 8))) + 0x14))(ssl);
}
