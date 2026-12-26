/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_method_chain_verify;
s64 ERR_put_error();

/* Verifies a certificate chain through the installed certificate method. Without one, records
   SSL error function 100 with reason 14. */
s64 ssl_dispatch_chain_verify(void *ssl, void *chain, s32 store, s32 callback, s32 argument, void *result) {
    if (ssl_method_chain_verify) return ((s64 (*)(void *, void *, s32, s32, s32, void *))ssl_method_chain_verify)(ssl, chain, store, callback, argument, result);
    ERR_put_error(26, 100, 14, 0, 0);
    return 0;
}
