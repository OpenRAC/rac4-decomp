/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 encrypt;
    u8 pad8[0x24];
    u8 iv[0x4C];
    void *key;
} CipherContext;
extern void func_L00_005210B0(u8 *, u8 *, unsigned long, void *, u8 *, s32);

/* Encrypt or decrypt length bytes from in to out with the context's key, chaining through its
 * initial value. */
void func_L00_00519CC0(CipherContext *ctx, u8 *out, u8 *in, u32 length) {
    func_L00_005210B0(in, out, length, ctx->key, ctx->iv, ctx->encrypt);
}
