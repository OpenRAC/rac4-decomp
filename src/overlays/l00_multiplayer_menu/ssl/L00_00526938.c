/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *crypto_malloc(s32);
extern void *crypto_attrs_copy(void *a1, void *a2, int a3);
extern void rsa_free(void *arg0);
extern void *rsa_new_from_method(void *arg0);

// Creates the entry for arg0's key, copies arg0's 12-byte payload into it, and frees the entry on failure.
s32 *func_L00_00526938(s32 *arg0) {
    s32 *s0;
    s32 *temp;

    s0 = (s32 *)rsa_new_from_method((void *)arg0[2]);
    if (s0 == 0) {
        return 0;
    }
    if (crypto_attrs_copy((void *)s0[1], (void *)arg0[1], 0x12) == 0) {
        goto block_5;
    }
    if (arg0[6] != 0) {
        temp = crypto_malloc(0xC);
        s0[6] = (s32)temp;
        if (temp == 0) {
            goto block_5;
        }
        temp[0] = ((s32 *)arg0[6])[0];
        ((s32 *)s0[6])[1] = ((s32 *)arg0[6])[1];
        ((s32 *)s0[6])[2] = ((s32 *)arg0[6])[2];
    }
    return s0;
block_5:
    if (s0 != 0) {
        rsa_free(s0);
    }
    return 0;
}
