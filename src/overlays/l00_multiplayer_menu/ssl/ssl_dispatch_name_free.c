/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ssl/ssl_dispatch_cert_free.c (c36a0004), wrapper at 004F8128. */
extern void (*ssl_method_name_free)(void *);
extern void ERR_put_error(s32, s32, s32, const char *, s32);

/* Frees a certificate name through the installed certificate method. Without one, records SSL
   error function 124 with reason 14. */
void ssl_dispatch_name_free(void *name) {
    if (ssl_method_name_free != NULL) {
        ssl_method_name_free(name);
    } else {
        ERR_put_error(26, 0x7C, 14, NULL, 0);
    }
}
