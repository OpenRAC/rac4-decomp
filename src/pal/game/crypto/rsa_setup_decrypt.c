/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 f0;
    s32 f4;
} Slot;

typedef struct {
    char _p0[4];
    Slot *key;
    char _p8[0x38];
    s32 *methods;
} RsaCipher;

extern s32 alg_try_descriptors_struct(RsaCipher *);
extern s32 rsa_set_block_size(RsaCipher *, s32);

/* Fetches the key for decryption, keeps any cached method value in its second slot and sizes the
   block buffer to the full modulus. */
s32 rsa_setup_decrypt(RsaCipher *rsa)
{
    s32 error;

    rsa->key->f4 = 0;
    error = alg_try_descriptors_struct(rsa);
    if (error != 0) {
        return error;
    }
    if (rsa->key->f4 != 0) {
        rsa->methods[1] = rsa->key->f4;
    }
    return rsa_set_block_size(rsa, 0);
}
