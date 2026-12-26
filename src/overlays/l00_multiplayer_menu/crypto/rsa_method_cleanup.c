/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void func_00538B40(s32);
extern void bn_free(void *);

typedef struct RsaKeyBody {
    u8 pad0[4];
    u8 modulus[0x14];
    u8 f18[0x14];
    u8 f2C[0x14];
    s32 factor_count;
    u8 *factors;
    u8 pad1[8];
    s32 *factor_methods;
    s32 f54;
} RsaKeyBody;

/* Frees the sub-objects owned by the body at arg0->f8, then the body; returns 0. */
s32 rsa_method_cleanup(void *arg0) {
    RsaKeyBody *b = *(RsaKeyBody **)((u8 *)arg0 + 8);
    s32 n;
    s32 i;

    if (b == 0) return 0;
    n = b->factor_count;
    bn_free(b->modulus);
    bn_free(b->f18);
    bn_free(b->f2C);
    for (i = 0; i < n; i++) {
        bn_free(&b->factors[i * 0x3C]);
        bn_free(&b->factors[i * 0x3C + 0x14]);
        bn_free(&b->factors[i * 0x3C + 0x14 + 0x14]);
        if (b->factor_methods[i] != 0) func_00538B40(b->factor_methods[i]);
    }
    if (b->factors != 0) func_004FAD28(b->factors);
    if (b->factor_methods != 0) func_004FAD28(b->factor_methods);
    if (b->f54 != 0) func_00538B40(b->f54);
    func_004FAD28(b);
    return 0;
}
