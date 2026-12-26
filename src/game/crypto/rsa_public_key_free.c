/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct BigNumber {
    s32 w[3];
} BigNumber;
typedef struct RsaPublicKey {
    s32 len;
    void *buf;
    s32 f8;
    BigNumber n;
    BigNumber e;
} RsaPublicKey;
extern void bigint_free(void *);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);

/* Releases an RSA public key: clears its modulus and exponent and wipes and frees its block buffer.
 * Parameter s is the key. */
void rsa_public_key_free(RsaPublicKey *key) {
    bigint_free(&key->n);
    bigint_free(&key->e);
    if (key->buf != 0) {
        mem_set_checked(key->buf, 0, key->len);
        lib_free(key->buf);
    }
}
