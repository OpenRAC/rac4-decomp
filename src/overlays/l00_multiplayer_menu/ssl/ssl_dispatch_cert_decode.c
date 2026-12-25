/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_cert_decode;
s64 ERR_put_error();

/* Decodes a certificate through the installed certificate method. Without one, records SSL error
   function 105 with reason 14. */
s64 ssl_dispatch_cert_decode(void) {
    if (ssl_method_cert_decode) return ((s64 (*)(void))ssl_method_cert_decode)();
    ERR_put_error(26, 105, 14, 0, 0);
    return 0;
}
