/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct RsaCipher RsaCipher;

typedef struct {
    s32 (*pad)(RsaCipher *, s32, s32);
} Operations;

struct RsaCipher {
    char _p0[0x30];
    s32 buffer;
    s32 block_size;
    s32 used;
    char _p3C[4];
    Operations *methods;
};

extern s32 alg_vt8_call_checked(RsaCipher *, s32, s32, s32, s32, s32, s32, s32);
extern s32 alg_vtC_call_checked(RsaCipher *, s32, s32 *, s32, s32, s32);

/* Pads the buffered data, encrypts the block into the caller's output and empties the buffer.
   Returns 0 or an error. */
s32 rsa_encrypt_block(RsaCipher *rsa, s32 out, s32 out_length, s32 max_length, s32 arg4, s32 arg5)
{
    s32 value;
    s32 error;

    error = rsa->methods->pad(rsa, arg4, arg5);
    if (error != 0) {
        return error;
    }
    error = alg_vt8_call_checked(rsa, out, out_length, max_length, rsa->buffer, rsa->block_size, 0, arg5);
    if (error != 0) {
        return error;
    }
    error = alg_vtC_call_checked(rsa, 0, &value, 0, 0, arg5);
    if (error == 0) {
        rsa->used = 0;
    }
    return error;
}
