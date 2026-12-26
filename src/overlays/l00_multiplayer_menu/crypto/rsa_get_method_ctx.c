/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 crypto_lock(s32 a, s32 b, void *c, s32 d);
extern void *crypto_method_ctx_new(void);
extern void crypto_method_ctx_free(void *object);
extern s32 crypto_method_init(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 str_rsa_pk_c_2[];

/* Returns the RSA object's method context, creating and initializing it under a lock on first
   use. Returns null on failure. */
void *rsa_get_method_ctx(s32 *rsa) {
    void *cached;
    void *rechecked;
    void *method_ctx;

    cached = (void *)rsa[3];
    if (cached == 0) {
        crypto_lock(9, 9, str_rsa_pk_c_2, 0x352);
        rechecked = (void *)rsa[3];
        if (rechecked == 0) {
            method_ctx = crypto_method_ctx_new();
            if (method_ctx != 0) {
                if (crypto_method_init(method_ctx, rsa[2], rsa[1], 0, 0) != 0) {
                    crypto_method_ctx_free(method_ctx);
                    method_ctx = 0;
                } else {
                    rsa[3] = (s32)method_ctx;
                }
            }
        } else {
            method_ctx = rechecked;
        }
        crypto_lock(10, 9, str_rsa_pk_c_2, 0x367);
    } else {
        method_ctx = cached;
    }
    return method_ctx;
}
