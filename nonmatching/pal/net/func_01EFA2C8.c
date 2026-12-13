/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
/* PAL SCES_532.85 near miss. BYTES 6/160 (2 words differ).
 * First differing words at +0x74, +0x78.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EFA2C8__pal nonmatching/pal/net/func_01EFA2C8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x80];
    s32 *f80;
    u8 pad84[0x30];
    char *text;
    s32 capacity;
    u8 padBC[0x10];
    s32 range[2];
    s32 fD4;
    u8 padD8[0x1C];
    s32 fF4, fF8;
} NetTextContext;

extern s32 func_0011AB04(const char *);
extern void func_01EF9D10(NetTextContext *);
extern char *func_01EEDDB0(char *, const char *, u32);
extern s32 func_01EFA604(NetTextContext *, char *, s32 *);
extern void func_01EFAA2C(NetTextContext *, s32);

void func_01EFA2C8__pal(NetTextContext *ctx, const char *text) {
    s32 x, n;
    s32 *range = ctx->range;
    func_01EF9D10(ctx);
    x = func_0011AB04(text);
    n = ctx->capacity;
    if (x >= n) x = n;
    else if (x < n - 1) x++;
    func_01EEDDB0(ctx->text, text, x + 1);
    func_01EFA604(ctx, ctx->text, range);
    ctx->fD4 = range[0];
    ctx->fF4 = ctx->fF8;
    func_01EFAA2C(ctx, *ctx->f80);
}
