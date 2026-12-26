/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { char _p0[0x14]; s32 (*f)(s32, u32 *); } Vt;
typedef struct { char _p0[0xC]; Vt *operations; char _p10[0xC]; s32 state; } Obj;
s32 crypto_error_to_status(s32);
/* Asks the cipher slot's algorithm for its block size through the method at +0x14. Returns 0 or
   the translated error. */
s32 alg_cipher_slot_get_length(Obj *slot, u32 *length) {
    s32 result = slot->operations->f(slot->state, length);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
