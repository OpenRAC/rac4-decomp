/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_005285C8(s32 a0);
extern void func_0052DD28(void *a0, s32 a1);
extern s32 ssl_get_ex_data_x509_store_ctx_idx(void);
extern void x509_store_ctx_set_ex_data(void *a0, s32 a1, s32 a2);
extern void X509_STORE_CTX_init(void *a0, s32 a1, s32 a2, void *a3);
extern void X509_STORE_CTX_cleanup(void *a0);
extern s32 X509_verify_cert(void *a0, s32 a1);

/* Builds a verification context from the store and the chain, verifies it with the callback or
   the default verifier, and stores the context's error word through out_error when given. Returns the
   verify result. */
s32 ssl_verify_chain_with_store(s32 ssl, u8 *chain, s32 store, s32 (*verify)(void *, s32), s32 verify_arg, s64 *out_error) {
    s32 context[0x10];
    s32 ret;

    X509_STORE_CTX_init(context, store, **(s32 **)(chain + 4), chain);
    if (func_005285C8(ssl) >= 0) {
        func_0052DD28(context, func_005285C8(ssl));
    }
    x509_store_ctx_set_ex_data(context, ssl_get_ex_data_x509_store_ctx_idx(), ssl);
    if (verify != 0) {
        ret = verify(context, verify_arg);
    } else {
        ret = X509_verify_cert(context, verify_arg);
    }
    if (out_error != 0) {
        *out_error = (s64) context[9];
    }
    X509_STORE_CTX_cleanup(context);
    return ret;
}
