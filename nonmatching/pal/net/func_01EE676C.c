/* PAL SCES_532.85 near miss.
 * BYTES 10/112 (5 words differ). Resets the context and releases the two attached objects. The first
 * conditional is branch-likely and the vtable loads use different registers.
 * Reproduce: python3 tools/check_func.py --version pal func_01EE676C nonmatching/pal/net/func_01EE676C.c
 * --diff
 */
#include "common.h"

typedef struct Type2 Type2;
typedef struct Type3 Type3;
typedef struct Type4 Type4;
typedef struct {
    u8 pad0[0x18];
    void (*f18)(Type2 *, s32);
} Type1;
struct Type2 {
    Type1 *f0;
};
struct Type3 {
    u8 pad0[0x3A38];
    Type4 *f3A38;
    u8 pad3A3C[0x5B20 - 0x3A3C];
    Type2 *f5B20;
};
extern void func_01EE66B0(Type3 *, s32);
extern void func_01EE9B40(s32);
extern void func_01EE4D48(Type4 *);
extern s32 func_01EDFAE8(void);

/* Release the two attached objects after resetting the connection. */
void func_01EE676C(Type3 *ctx)
{
    Type4 *object;
    Type2 *handler;

    func_01EE66B0(ctx, 0);
    func_01EE9B40((s32)ctx);
    object = ctx->f3A38;
    if (object != NULL) {
        func_01EE4D48(object);
        ctx->f3A38 = NULL;
    }
    handler = ctx->f5B20;
    if (handler != NULL) {
        handler->f0->f18(handler, 0);
        ctx->f5B20 = NULL;
    }
    func_01EDFAE8();
}
