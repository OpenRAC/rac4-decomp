/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_003CD008[];
extern s32 D_003CD058[];
extern s32 D_003CD0A8[];
struct S_003FE5F0;
typedef struct V_003FE5F0 V_003FE5F0;
typedef struct {
    s32 (*init)(V_003FE5F0 *, struct S_003FE5F0 *);
    s32 (*finish)(V_003FE5F0 *, struct S_003FE5F0 *);
} VT_003FE5F0;
struct V_003FE5F0 { VT_003FE5F0 *vt; };
typedef struct S_003FE5F0 { u8 pad0[0xC]; s32 count; u8 pad10[0x18]; s32 r; s32 flags; } S_003FE5F0;

/* Installs the method object a1 on the context a0: calls its first vtable method, then its second one if present, and keeps the second one's result in a0->r. Returns 0x200 when a context that already has a count refuses an object other than the one its flags (bits 2, 4, 8) allow (D_003CD008, D_003CD058, D_003CD0A8). Returns 0x206 when the second method returns 0.
 * Returns the first method's error code otherwise, or 0. */
s32 func_003FE5F0(S_003FE5F0 *ctx, V_003FE5F0 *method) {
    s32 r;

    if (ctx->count != 0
        && (!(ctx->flags & 2) || method != (V_003FE5F0 *)D_003CD008)
        && (!(ctx->flags & 4) || method != (V_003FE5F0 *)D_003CD058)
        && (!(ctx->flags & 8) || method != (V_003FE5F0 *)D_003CD0A8)) {
        return 0x200;
    }
    r = method->vt->init(method, ctx);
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
