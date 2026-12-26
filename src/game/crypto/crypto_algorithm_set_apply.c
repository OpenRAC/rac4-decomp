/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4AE8 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 key_argument;
    s32 f8;
    s32 cipher_argument;
    s32 f10;
    s32 f14;
    s32 key_provider;
    s32 cipher_provider;
    s32 padding_mode;
    s32 chaining_mode;
} CipherAlgorithmSet;

extern s32 entry_list_find(void *, s32 *, void *);
extern s32 cipher_session_new(s32, void *, s32, s32, s32, s32, s32, s32);

/* Looks up the algorithm set registered under key a0 in context a1 and passes its fields to `cipher_session_new` with the context's field at +0x14.
 * Returns that call's result, or 0 if the lookup fails. */
s32 crypto_algorithm_set_apply(void *key, void *ctx) {
    CipherAlgorithmSet *p;
    if (entry_list_find(ctx, (s32 *)&p, key) != 0) {
        return 0;
    }
    return cipher_session_new(0, (u8 *)ctx + 0x14, p->key_provider, p->key_argument, p->cipher_provider, p->cipher_argument, p->padding_mode, p->chaining_mode);
}
