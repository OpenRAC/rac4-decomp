/* Call the overlay helper, store the returned word at +0x1C, and return 0 if nonzero or 10005 otherwise. */
/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct KeyOperation KeyOperation;
struct KeyOperation {
    char _p0[0x1C];
    s32 context;
};

s32 crypto_method_ctx_new();

/* Allocates the public key method context of the operation. Returns 0, or 0x2715 if allocation
   fails. */
s32 crypto_create_key_operation(KeyOperation *operation) {
    s32 context;

    context = crypto_method_ctx_new();
    operation->context = context;
    return (context != 0) ? 0 : 0x2715;
}
