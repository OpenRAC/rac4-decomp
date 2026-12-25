/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_cert_cleanup;
s64 ERR_put_error();

/* Cleans up certificate data through the installed certificate method. Without one, records SSL
   error function 138 with reason 14. */
s64 ssl_dispatch_cert_cleanup(void) {
    if (ssl_method_cert_cleanup) return ((s64 (*)(void))ssl_method_cert_cleanup)();
    ERR_put_error(26, 138, 14, 0, 0);
    return 0;
}
