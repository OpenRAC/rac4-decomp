/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct MenuBufferOwner MenuBufferOwner;

typedef struct {
    u8 pad[0x18];
    void (*release)(MenuBufferOwner *);
} MenuBufferMethods;

struct MenuBufferOwner {
    MenuBufferMethods *methods;
    u8 pad[0x70];
    u32 size;
    void *buffer;
};

extern void *libc_memset(void *out, s32 value, u32 size);

/* Frees the flagged data strings of a 16-entry error state and then the state. */
void err_state_free(u8 *state) {
    s32 end = (s32)(state + 0x108);
    void **item = (void **)(state + 0x88);
    s32 flag = (s32)(state + 0xC8);

    do {
        void *entry = *item;

        if (entry != NULL && (*(s32 *)flag & 1) != 0) {
            crypto_free(entry);
            *item = NULL;
        }
        *(s32 *)flag = 0;
        flag += 4;
        item++;
    } while (flag < end);

    crypto_free(state);
}

/* Runs the cipher's cleanup hook, wipes and frees the cipher data and clears the whole context. */
void evp_cipher_ctx_cleanup(MenuBufferOwner *ctx) {
    MenuBufferMethods *methods = ctx->methods;
    void *buffer;

    if (methods != NULL && methods->release != NULL) {
        methods->release(ctx);
    }
    buffer = ctx->buffer;
    if (buffer != NULL) {
        libc_memset(buffer, 0, ctx->size);
        crypto_free(ctx->buffer);
        ctx->buffer = NULL;
        ctx->size = 0;
    }
    libc_memset(ctx, 0, 0x90);
}

/* Cleans up a cipher context, frees its cipher data and frees the context. */
void evp_cipher_ctx_free(MenuBufferOwner *ctx)
{
    evp_cipher_ctx_cleanup(ctx);
    if (ctx->buffer != NULL) {
        crypto_free(ctx->buffer);
    }
    crypto_free(ctx);
}
