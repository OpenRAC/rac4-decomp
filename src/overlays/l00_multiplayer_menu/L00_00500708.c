/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C4908 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct V_004C4908 {
    s32 id;
    s32 (*f4)(void *);
    void (*f8)(void *);
    void (*fC)(void *);
} V_004C4908;
typedef struct {
    char _p0[8];
    V_004C4908 *f8;
} C_004C4908;

s32 func_L00_00500708(C_004C4908 *ctx, V_004C4908 *m) {
    s32 ret = 1;

    if (ctx->f8 != m) {
        if (ctx->f8->id == m->id) {
            ctx->f8 = m;
        } else {
            ctx->f8->fC(ctx);
            ctx->f8 = m;
            ret = m->f4(ctx);
        }
    }
    ctx->f8->f8(ctx);
    return ret;
}
