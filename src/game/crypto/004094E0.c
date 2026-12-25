/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct N_005090B8 {
    s32 w[3];
} N_005090B8;
typedef struct S_005090B8 {
    s32 len;
    void *buf;
    s32 f8;
    N_005090B8 n;
    N_005090B8 e;
} S_005090B8;
extern void bigint_free(void *);
extern void func_00403308(void *, s32, s32);
extern void lib_free(void *);

/* Releases an RSA public key: clears its modulus and exponent and wipes and frees its block buffer.
 * Parameter s is the key. */
void func_004094E0(S_005090B8 *key) {
    bigint_free(&key->n);
    bigint_free(&key->e);
    if (key->buf != 0) {
        func_00403308(key->buf, 0, key->len);
        lib_free(key->buf);
    }
}
