/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BBBA0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


extern s32 ssl_method_cert_free[];

extern void ERR_put_error(s32, s32, s32, s32, s32);

/* Frees a certificate through the installed certificate method. Without one, records SSL error
   function 14 with reason 14. */
void ssl_dispatch_cert_free(void *cert) {
    if (ssl_method_cert_free[0] != 0) {
        ((void (*)(void *))ssl_method_cert_free[0])(cert);
    } else {
        ERR_put_error(26, 112, 14, 0, 0);
    }
}
