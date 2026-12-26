/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 alg_buffer_record_release(s32, s32, s32, s32, s32, s32, s32, s32);

/* Releases the pool embedded at +0x1C of a cipher slot. */
s32 alg_cipher_slot_free(s32 slot, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return alg_buffer_record_release(slot + 28, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
