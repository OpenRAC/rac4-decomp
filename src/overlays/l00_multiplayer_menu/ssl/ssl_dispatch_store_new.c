/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_store_new;
s64 ERR_put_error();

/* Creates a certificate store through the installed certificate method. Without one, records SSL
   error function 148 with reason 14. */
s64 ssl_dispatch_store_new(void) {
    if (ssl_method_store_new) return ((s64 (*)(void))ssl_method_store_new)();
    ERR_put_error(26, 148, 14, 0, 0);
    return 0;
}
