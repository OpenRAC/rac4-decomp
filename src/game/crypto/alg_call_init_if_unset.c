/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { char _p0[0xC]; s32 fC; } Obj;
typedef struct { s32 (*f0)(Obj *, s32); } Ops;
/* Calls the first method of ops on context. Returns 0x212 for a null object and 0x20E when its field
   at +0xC is already set. */
s32 alg_call_init_if_unset(Obj *context, Ops *ops, s32 argument) {
    if (context == 0) {
        return 0x212;
    }
    if (context->fC != 0) {
        return 0x20E;
    }
    return ops->f0(context, argument);
}
