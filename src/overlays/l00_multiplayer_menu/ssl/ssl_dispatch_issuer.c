/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_issuer;
s64 ERR_put_error();

/* Gets a certificate issuer through the installed certificate method. Without one, records SSL
   error function 114 with reason 14. */
s64 ssl_dispatch_issuer(void *cert) {
    if (ssl_method_issuer) return ((s64 (*)(void *))ssl_method_issuer)(cert);
    ERR_put_error(26, 114, 14, 0, 0);
    return 0;
}
