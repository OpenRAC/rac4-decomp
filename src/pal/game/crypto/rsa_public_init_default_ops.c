/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x24];
    char big_number_ops[4];
} RsaPublicKey;

extern void alg_install_big_ops(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 rsa_public_init(RsaPublicKey *, s32);

/* Installs the built-in big number operations at +0x24, then initializes an RSA public key from
   the given modulus and exponent. */
s32 rsa_public_init_default_ops(RsaPublicKey *object, s32 key_data)
{
    alg_install_big_ops(object->big_number_ops, 0, 0, 0, 0, 0, 0, 0);
    return rsa_public_init(object, key_data);
}
