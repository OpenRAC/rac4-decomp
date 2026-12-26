/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { char _p0[0xC]; s32 operations; } AlgContext;
typedef struct { s32 (*init)(AlgContext *, s32); } AlgOperations;
/* Calls the first method of ops on context. Returns 0x212 for a null object and 0x20E when its field
   at +0xC is already set. */
s32 alg_call_init_if_unset(AlgContext *context, AlgOperations *ops, s32 argument) {
    if (context == 0) {
        return 0x212;
    }
    if (context->operations != 0) {
        return 0x20E;
    }
    return ops->init(context, argument);
}
