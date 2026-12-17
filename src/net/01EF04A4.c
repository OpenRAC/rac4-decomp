/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"


typedef struct Ctx_1EF04A4 Ctx_1EF04A4;

typedef struct {
    u8 pad0[0xC];
    s32 (*send)(Ctx_1EF04A4 *, u16 *, u32);
} Ops_1EF04A4;

struct Ctx_1EF04A4 {
    u8 pad0[0x10414];
    s32 sent;
    u8 pad10418[4];
    Ops_1EF04A4 *ops;
};

extern char D_0019C540[];
extern void func_01F0C090(char *, s32);

s32 func_01EF04A4(Ctx_1EF04A4 *ctx, u16 *buf, u32 n) {
    s32 off = 4;
    s32 r;

    if (n >= 0x100) {
        func_01F0C090(D_0019C540, 0x52);
    }
    if (n != 0) {
        if (n >= 5) {
            off = n;
        }
    }
    r = ctx->ops->send(ctx, buf + off, n);
    ctx->sent++;
    return r;
}
