/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { char _p0[0xC]; s32 (*f)(s32, s32, s32, s32, s32, s32, s32, s32); } Vt;
typedef struct { char _p0[0xC]; Vt *operations; char _p10[0xC]; s32 state; } Obj;
s32 crypto_error_to_status(s32);
/* Calls the algorithm method at +0xC on the slot's state and returns 0 or the translated error. */
s32 alg_cipher_slot_update(Obj *slot, s32 algorithm, s32 key_state, s32 output, s32 output_length, s32 input, s32 length, s32 rest) {
    s32 result = slot->operations->f(slot->state, algorithm, key_state, output, output_length, input, length, rest);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
