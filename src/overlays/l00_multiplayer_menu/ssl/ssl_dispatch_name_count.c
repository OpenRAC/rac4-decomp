/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_name_count;
s64 ERR_put_error();

/* Counts the entries of a name through the installed certificate method. Without one, records
   SSL error function 127 with reason 14. */
s64 ssl_dispatch_name_count(void *name) {
    if (ssl_method_name_count) return ((s64 (*)(void *))ssl_method_name_count)(name);
    ERR_put_error(26, 127, 14, 0, 0);
    return 0;
}
