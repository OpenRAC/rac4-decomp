/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 kind; } CryptoMethod;
typedef struct { char _p0[0x28]; CryptoMethod *method; } CryptoContext;
/* Checks that the context has a method and that it is of kind method_kind. Returns 0, 0x203 when there is
   none or 0x205 when it differs. */
s32 crypto_ctx_check_method(CryptoContext *context, s32 method_kind) {
    CryptoMethod *method = context->method;
    if (method == 0) {
        return 0x203;
    }
    return method->kind == method_kind ? 0 : 0x205;
}
