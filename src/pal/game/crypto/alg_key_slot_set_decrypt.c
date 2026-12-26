/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 alg_try_descriptors(s32, s32, s32, s32, s32, s32, s32, s32);

/* Sets up the key slot for decryption by trying its algorithm descriptors. */
s32 alg_key_slot_set_decrypt(s32 slot, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return alg_try_descriptors(slot, slot + 12, 0, arg1, 0, arg2, arg3, arg7);
}
