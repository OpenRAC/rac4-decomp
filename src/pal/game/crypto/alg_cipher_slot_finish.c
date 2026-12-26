/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00507510. */
#include "common.h"
#include "names/pal/game.h"

s32 crypto_error_to_status(s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 (*unk8)(s32, s32);
    s32 unkC;
    s32 (*finish)(s32, s32, s32);
} S_ops;

typedef struct {
    u8 pad0[0xC];
    S_ops *operations;
    u8 pad10[0x4];
    s32 unk14;
    u8 pad18[0x4];
    s32 state;
    u8 pad20[0x8];
    s32 unk28;
} CipherSlot;

/* Finishes a cipher slot: when the state at +0x28 is 1 runs the method at +8 first, then the
   method at +0x10, and clears the state. Returns 0 or the translated error. */
s32 alg_cipher_slot_finish(CipherSlot *slot, s32 argument_a, s32 argument_b) {
    s32 result;

    if (slot->unk28 == 1) {
        result = slot->operations->unk8(slot->state, slot->unk14);
        if (result != 0) {
            return crypto_error_to_status(result);
        }
    }
    slot->unk28 = 0;
    result = slot->operations->finish(slot->state, argument_a, argument_b);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
