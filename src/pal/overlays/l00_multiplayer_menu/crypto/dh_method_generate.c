/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004E2440.c, func_L39_004E27B8. */
typedef struct {
    u8 pad00[4];
    u32 flags;
    s32 bits;
    u8 prime[0x14];
    u8 generator[0x14];
    u8 publicKey[0x14];
    u8 privateKey[0x14];
    void *order;
    u8 pad60[4];
    void *montgomery;
} DhState;

typedef struct {
    u8 pad00[8];
    DhState *exchange;
} DhMethodCtx;

extern void *bn_ctx_new(void);
extern void bn_ctx_free(void *);
extern s32 bnrand(void *, void *, s32, s32, s32);
extern s32 bn_mod_exp_dispatch(void *, void *, void *, void *, void *, void *);

/* Command 5 of the DH method: picks a private key unless one is kept, computes the public key
   and marks both present. Returns 0 on success. */
s32 dh_method_generate(DhMethodCtx *ctx, s32 command, void *argument, s32 flags)
{
    void *bn_ctx;
    DhState *state;
    s32 result;

    if (command != 5) {
        return 2;
    }
    bn_ctx = bn_ctx_new();
    if (bn_ctx == NULL) {
        return 1;
    }
    state = ctx->exchange;
    if (!(state->flags & 1)) {
        result = 3;
    } else if (state->order == NULL) {
        result = 4;
    } else {
        if (!(flags & 1) || !(state->flags & 4)) {
            bnrand(state->privateKey, state->order, state->bits, 1, 0);
        }
        result = bn_mod_exp_dispatch(state->montgomery, state->publicKey, state->generator,
                                  state->privateKey, NULL, bn_ctx);
        if (result == 0) {
            state->flags |= 6;
        }
    }
    if (bn_ctx != NULL) {
        bn_ctx_free(bn_ctx);
    }
    return result;
}
