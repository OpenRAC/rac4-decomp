/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct CipherContext {
    u8 pad0[0x78];
    u8 *cipher_data;
} CipherContext;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 evp_cipher_ctx_key_length(CipherContext *arg0);
extern void func_00525AD0(u8 *, s32, u8 *);

/* Copies the optional key into the context's state, then runs it over the state's tail. */
void rc4_init_key(CipherContext *ctx, u8 *key) {
    u8 *state = ctx->cipher_data;

    if (key != 0) {
        libc_memcpy(state, key, evp_cipher_ctx_key_length(ctx));
    }
    func_00525AD0(state + 0x10, evp_cipher_ctx_key_length(ctx), state);
}
