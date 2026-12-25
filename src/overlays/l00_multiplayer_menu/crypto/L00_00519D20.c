/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Type1 {
    u8 pad0[0x78];
    u8 *f78;
} Type1;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 evp_cipher_ctx_key_length(Type1 *arg0);
extern void func_00525AD0(u8 *, s32, u8 *);

/* Copies the optional key into the context's state, then runs it over the state's tail. */
void func_L00_00519D20(Type1 *ctx, u8 *key) {
    u8 *state = ctx->f78;

    if (key != 0) {
        libc_memcpy(state, key, evp_cipher_ctx_key_length(ctx));
    }
    func_00525AD0(state + 0x10, evp_cipher_ctx_key_length(ctx), state);
}
