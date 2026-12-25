/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4AE8 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} S;

extern s32 func_003FE788(void *, s32 *, void *);
extern s32 cipher_session_new(s32, void *, s32, s32, s32, s32, s32, s32);

/* Looks up the algorithm set registered under key a0 in context a1 and passes its fields to `cipher_session_new` with the context's field at +0x14.
 * Returns that call's result, or 0 if the lookup fails. */
s32 func_003FD108(void *key, void *ctx) {
    S *p;
    if (func_003FE788(ctx, (s32 *)&p, key) != 0) {
        return 0;
    }
    return cipher_session_new(0, (u8 *)ctx + 0x14, p->f18, p->f4, p->f1C, p->fC, p->f20, p->f24);
}
