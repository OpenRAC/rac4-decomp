/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 SSL_state();                            /* extern */

/* Runs the method's shutdown slot unless the handshake is still in progress and quiet shutdown
   is off, in which case it returns 1; a null connection also returns 1. */
s32 SSL_shutdown(void *ssl) {
    if (ssl != NULL) {
        if (!(SSL_state() & 0x3000) || ((*(s64 *)((u8 *)(ssl) + 0x100)) & 0x40000)) {
            return (*(s32 (**)(void *))((u8 *)((*(void **)((u8 *)(ssl) + 8))) + 0x24))(ssl);
        }
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return 1;
    }
    return 1;
}
