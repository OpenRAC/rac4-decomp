/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct CipherContext CipherContext;
typedef struct EvpCipher EvpCipher;
struct EvpCipher {
    char _p0[0x8];
    s32 key_length;
};
struct CipherContext {
    EvpCipher *cipher;
    char _p4[0x7C];
    s32 key_length;
};

/* Returns the context's key length override, or the cipher's default when it is 0. */
s32 evp_cipher_ctx_key_length(CipherContext *ctx) {
    s32 length;

    length = ctx->key_length;
    if (length == 0) {
        length = ctx->cipher->key_length;
    }
    return length;
}
