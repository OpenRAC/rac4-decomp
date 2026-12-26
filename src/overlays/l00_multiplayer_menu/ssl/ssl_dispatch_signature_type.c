/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_signature_type;
s64 ERR_put_error();

/* Gets a certificate signature type through the installed certificate method. Without one,
   records SSL error function 119 with reason 14. */
s64 ssl_dispatch_signature_type(void *cert) {
    if (ssl_method_signature_type) return ((s64 (*)(void *))ssl_method_signature_type)(cert);
    ERR_put_error(26, 119, 14, 0, 0);
    return 0;
}
