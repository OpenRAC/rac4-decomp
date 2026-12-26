/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ssl/ssl_dispatch_cert_free.c (c36a0004), wrapper at 004F7FC0. */
extern void (*ssl_method_cert_retain)(void *);
extern void ERR_put_error(s32, s32, s32, const char *, s32);

/* Takes a reference on a certificate through the installed certificate method. Without one,
   records SSL error function 136 with reason 14. */
void ssl_dispatch_cert_retain(void *certificate) {
    if (ssl_method_cert_retain != NULL) {
        ssl_method_cert_retain(certificate);
    } else {
        ERR_put_error(26, 0x88, 14, NULL, 0);
    }
}
