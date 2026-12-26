/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_key_decode;
s64 ERR_put_error();

/* Decodes a key through the installed certificate method. Without one, records SSL error
   function 108 with reason 14. */
s64 ssl_dispatch_key_decode(s32 type, void **key, u8 **data, s32 length) {
    if (ssl_method_key_decode) return ((s64 (*)(s32, void **, u8 **, s32))ssl_method_key_decode)(type, key, data, length);
    ERR_put_error(26, 108, 14, 0, 0);
    return 0;
}
