/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_cert_encode;
s64 ERR_put_error();

/* Encodes a certificate through the installed certificate method. Without one, records SSL error
   function 106 with reason 14. */
s64 ssl_dispatch_cert_encode(void *cert, u8 **out) {
    if (ssl_method_cert_encode) return ((s64 (*)(void *, u8 **))ssl_method_cert_encode)(cert, out);
    ERR_put_error(26, 106, 14, 0, 0);
    return 0;
}
