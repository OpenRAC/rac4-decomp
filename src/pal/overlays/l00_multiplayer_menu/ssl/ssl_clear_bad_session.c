/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern s32 ssl_ctx_remove_session(void *, void *);

// Marks the active session invalid and removes it when the connection state permits.
s32 ssl_clear_bad_session(PalMenuConnection *ssl)
{
    s32 mode;

    if (ssl->fB0 != NULL && !(ssl->f2C & 1)) {
        mode = SSL_state(ssl) & 0x3000;
        if (mode != SSL_state(ssl) &&
            !(SSL_state(ssl) & 0x4000) &&
            SSL_state(ssl) != 3) {
            ssl->fB0->f8C = 1;
            ssl_ctx_remove_session(ssl->fDC, ssl->fB0);
            return 1;
        }
    }
    return 0;
}
