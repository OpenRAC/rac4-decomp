/* cflags: @ee296 -O2 -G0 */
#include "common.h"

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
extern void func_00410478(void *);
extern void func_00403308(void *, s32, s32);
extern void func_00403440(void *);

/* Releases an RSA public key: clears its modulus and exponent and wipes and frees its block buffer.
 * Parameter s is the key. */
void func_004094E0(S_005090B8 *key) {
    func_00410478(&key->n);
    func_00410478(&key->e);
    if (key->buf != 0) {
        func_00403308(key->buf, 0, key->len);
        func_00403440(key->buf);
    }
}
