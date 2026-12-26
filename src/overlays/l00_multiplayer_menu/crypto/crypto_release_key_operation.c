/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct KeyOperation KeyOperation;
struct KeyOperation {
    char _p0[0x1C];
    s32 context;
};

s32 crypto_method_ctx_free(s32);

/* Frees the operation's public key context if it has one and returns 0. */
s32 crypto_release_key_operation(KeyOperation *operation) {
    s32 context;

    context = operation->context;
    if (context != 0) {
        crypto_method_ctx_free(context);
    }
    return 0;
}
