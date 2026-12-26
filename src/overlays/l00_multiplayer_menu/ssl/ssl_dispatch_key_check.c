/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_key_check;
s64 ERR_put_error();

/* Checks a key through the installed certificate method. Without one, records SSL error function
   109 with reason 14. */
s64 ssl_dispatch_key_check(void *cert, void *key) {
    if (ssl_method_key_check) return ((s64 (*)(void *, void *))ssl_method_key_check)(cert, key);
    ERR_put_error(26, 109, 14, 0, 0);
    return 0;
}
