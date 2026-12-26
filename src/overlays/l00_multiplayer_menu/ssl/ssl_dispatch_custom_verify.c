/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_custom_verify;
s64 ERR_put_error();

/* Runs a custom verification through the installed certificate method. Without one, records SSL
   error function 111 with reason 14. */
s64 ssl_dispatch_custom_verify(void *ssl, void *chain, s32 callback, s32 argument, void *result) {
    if (ssl_method_custom_verify) return ((s64 (*)(void *, void *, s32, s32, void *))ssl_method_custom_verify)(ssl, chain, callback, argument, result);
    ERR_put_error(26, 111, 14, 0, 0);
    return 0;
}
