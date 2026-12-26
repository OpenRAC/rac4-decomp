/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { char _p0[0xC]; s32 (*f)(s32); } Vt;
typedef struct { char _p0[0xC]; Vt *operations; char _p10[0xC]; s32 state; } Obj;
s32 crypto_error_to_status(s32);
/* Calls the algorithm method at +0xC on the slot's state and returns 0 or the translated error. */
s32 alg_cipher_slot_update(Obj *slot) {
    s32 result = slot->operations->f(slot->state);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
