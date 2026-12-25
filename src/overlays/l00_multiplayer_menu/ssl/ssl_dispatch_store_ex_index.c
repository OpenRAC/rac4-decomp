/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_store_ex_index;
s64 ERR_put_error();

/* Gets the extra-data index of a store through the installed certificate method. Without one,
   records SSL error function 102 with reason 14, returning -1. */
s64 ssl_dispatch_store_ex_index(void) {
    if (ssl_method_store_ex_index) return ((s64 (*)(void))ssl_method_store_ex_index)();
    ERR_put_error(26, 102, 14, 0, 0);
    return -1;
}
