/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 f0; } In;
typedef struct { char _p0[0x28]; In *f28; } Obj;
/* Checks that the context has a method and that it is of kind method_kind. Returns 0, 0x203 when there is
   none or 0x205 when it differs. */
s32 crypto_ctx_check_method(Obj *context, s32 method_kind) {
    In *method = context->f28;
    if (method == 0) {
        return 0x203;
    }
    return method->f0 == method_kind ? 0 : 0x205;
}
