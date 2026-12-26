/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_store_ex_index;
s64 ERR_put_error();

/* Gets the extra-data index of a store through the installed certificate method. Without one,
   records SSL error function 102 with reason 14, returning -1. */
s64 ssl_dispatch_store_ex_index(s32 argument, void *name, s32 on_new, s32 on_copy, s32 on_free) {
    if (ssl_method_store_ex_index) return ((s64 (*)(s32, void *, s32, s32, s32))ssl_method_store_ex_index)(argument, name, on_new, on_copy, on_free);
    ERR_put_error(26, 102, 14, 0, 0);
    return -1;
}
