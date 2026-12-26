/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_subject;
s64 ERR_put_error();

/* Gets a certificate subject through the installed certificate method. Without one, records SSL
   error function 120 with reason 14. */
s64 ssl_dispatch_subject(void *cert) {
    if (ssl_method_subject) return ((s64 (*)(void *))ssl_method_subject)(cert);
    ERR_put_error(26, 120, 14, 0, 0);
    return 0;
}
