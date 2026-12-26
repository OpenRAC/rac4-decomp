/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_name_compare;
s64 ERR_put_error();

/* Compares two names through the installed certificate method. Without one, records SSL error
   function 121 with reason 14. */
s64 ssl_dispatch_name_compare(void *left, void *right) {
    if (ssl_method_name_compare) return ((s64 (*)(void *, void *))ssl_method_name_compare)(left, right);
    ERR_put_error(26, 121, 14, 0, 0);
    return 0;
}
