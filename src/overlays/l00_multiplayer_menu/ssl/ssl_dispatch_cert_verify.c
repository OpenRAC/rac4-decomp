/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_cert_verify;
s64 ERR_put_error();

/* Verifies a certificate through the installed certificate method. Without one, records SSL
   error function 150 with reason 14. */
s64 ssl_dispatch_cert_verify(void *cert, void *key) {
    if (ssl_method_cert_verify) return ((s64 (*)(void *, void *))ssl_method_cert_verify)(cert, key);
    ERR_put_error(26, 150, 14, 0, 0);
    return 0;
}
