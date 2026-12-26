/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_name_entry;
s64 ERR_put_error();

/* Gets a name entry through the installed certificate method. Without one, records SSL error
   function 126 with reason 14. */
s64 ssl_dispatch_name_entry(void *name, s32 index) {
    if (ssl_method_name_entry) return ((s64 (*)(void *, s32))ssl_method_name_entry)(name, index);
    ERR_put_error(26, 126, 14, 0, 0);
    return 0;
}
