/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_public_key;
s64 ERR_put_error();

/* Gets a certificate public key through the installed certificate method. Without one, records
   SSL error function 117 with reason 14. */
s64 ssl_dispatch_public_key(void *cert) {
    if (ssl_method_public_key) return ((s64 (*)(void *))ssl_method_public_key)(cert);
    ERR_put_error(26, 117, 14, 0, 0);
    return 0;
}
