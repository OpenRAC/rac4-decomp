/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    void *ctx;
    s32 current_method;
    void *cert;
    void *untrusted;
    s32 purpose;
    s32 trust;
    s32 check_time;
    void *chain;
    s32 pad20[3];
    struct { void *sk; s32 dummy; } ex_data;
} CTX_0052DC88;
void X509_STORE_CTX_cleanup();
void crypto_free(void *);

/* X509_STORE_CTX_free: Frees a verify context: it cleans it up first when it still holds a chain.
 * Parameter self is the context. */
void func_L00_0052DC88(CTX_0052DC88 *self) {
    if (self->chain != 0) {
        X509_STORE_CTX_cleanup(self);
    }
    crypto_free(self);
}
