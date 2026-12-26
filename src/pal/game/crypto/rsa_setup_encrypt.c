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

extern s32 alg_try_descriptors_embedded(RsaCipher *);
extern s32 rsa_set_block_size(RsaCipher *, s32);

/* Fetches the key for encryption, keeps any cached method value in its first slot and sizes the
   block buffer, leaving room for padding. */
s32 rsa_setup_encrypt(RsaCipher *rsa)
{
    s32 error;

    rsa->key->f4 = 0;
    error = alg_try_descriptors_embedded(rsa);
    if (error != 0) {
        return error;
    }
    if (rsa->key->f4 != 0) {
        rsa->methods[0] = rsa->key->f4;
    }
    return rsa_set_block_size(rsa, 1);
}
