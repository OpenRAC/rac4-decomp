/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 D_003CD008[];
extern s32 D_003CD058[];
extern s32 D_003CD0A8[];
struct CryptoContext;
typedef struct CryptoMethod CryptoMethod;
typedef struct {
    s32 (*init)(CryptoMethod *, struct CryptoContext *, s32);
    s32 (*finish)(CryptoMethod *, struct CryptoContext *);
} CryptoMethodTable;
struct CryptoMethod { CryptoMethodTable *vt; };
typedef struct CryptoContext { u8 pad0[0xC]; s32 count; u8 pad10[0x18]; s32 r; s32 flags; } CryptoContext;

/* Installs the method object a1 on the context a0: calls its first vtable method with the parameters, then its second one if present, and keeps the second one's result in a0->r. Returns 0x200 when a context that already has a count refuses an object other than the one its flags (bits 2, 4, 8) allow (D_003CD008, D_003CD058, D_003CD0A8). Returns 0x206 when the second method returns 0.
 * Returns the first method's error code otherwise, or 0. */
s32 crypto_ctx_set_method(CryptoContext *ctx, CryptoMethod *method, s32 params) {
    s32 r;

    if (ctx->count != 0
        && (!(ctx->flags & 2) || method != (CryptoMethod *)D_003CD008)
        && (!(ctx->flags & 4) || method != (CryptoMethod *)D_003CD058)
        && (!(ctx->flags & 8) || method != (CryptoMethod *)D_003CD0A8)) {
        return 0x200;
    }
    r = method->vt->init(method, ctx, params);
    if (r != 0) {
        return r;
    }
    if (method->vt->finish != 0) {
        r = method->vt->finish(method, ctx);
        ctx->r = r;
        if (r == 0) {
            return 0x206;
        }
    }
    return 0;
}
