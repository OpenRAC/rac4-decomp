/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_find_subject;
s64 ERR_put_error();

/* Finds a certificate by subject through the installed certificate method. Without one, records
   SSL error function 147 with reason 14. */
s64 ssl_dispatch_find_subject(void *store, s32 type, void *name, void *object) {
    if (ssl_method_find_subject) return ((s64 (*)(void *, s32, void *, void *))ssl_method_find_subject)(store, type, name, object);
    ERR_put_error(26, 147, 14, 0, 0);
    return 0;
}
