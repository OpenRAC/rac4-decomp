/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { char _p0[8]; s32 (*f8)(s32, s32, s32, s32, s32, s32, s32); } Vt;
typedef struct { char _p0[0x10]; Vt *algorithm; char _p14[0xC]; s32 state; } Obj;
s32 crypto_error_to_status(s32);
/* Calls the method at +8 of the object's algorithm on its state and returns 0 or the translated
   error. */
s32 alg_vt8_call_checked_b(Obj *object, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    s32 result = object->algorithm->f8(object->state, a1, a2, a3, a4, a5, a7);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
