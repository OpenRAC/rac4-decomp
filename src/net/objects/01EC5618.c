/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u32 fC;
    s32 f10;
    u8 f14[0x200];
} NetBuf;

typedef struct {
    u8 pad0[0x44];
    s32 f44;
    s32 f48;
    u8 pad4C[0x38];
    NetBuf f84;
} NetCtx;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 func_01EC7368(void *);

// Queues or flushes a packet payload in NetCtx, batching compatible message types and updating ack state.
s32 func_01EC5618(NetCtx *ctx, s32 type, s32 arg2, u8 *src, u32 len, s32 flags) {
    NetBuf *buf;
    s32 flag7;
    s32 batch;
    s32 ret;

    if (src == 0 && len != 0) {
        return 2;
    }
    if (len > 0x200) {
        return 2;
    }
    buf = &ctx->f84;
    flag7 = (flags >> 7) & 1;
    if (buf->f10 != 0) {
        if ((type == 2 || type == 3 || type == 0x32 || type == 0x33) && buf->f0 == type && buf->f4 == arg2 && buf->fC + len <= 0x200) {
            batch = 1;
        } else {
            batch = 0;
        }
    } else {
        batch = 1;
    }
    if (!batch) {
        ret = func_01EC7368(ctx);
        if (ret != 0) {
            return ret;
        }
    }
    buf->f8 = flags;
    buf->f0 = type;
    buf->f4 = arg2;
    libc_memcpy(buf->f14 + buf->fC, src, len);
    buf->fC += len;
    buf->f10++;
    if (type != 2 && type != 3 && type != 0x32 && type != 0x33) {
        func_01EC7368(ctx);
    }
    if (flag7 != 0) {
        if (ctx->f44 != 0) {
            if (ctx->f48 == 0xFFFF) {
                ctx->f48 = arg2;
            } else if (ctx->f48 != arg2 && arg2 != 0xFFFF) {
                ctx->f48 = 0xFFFE;
            }
        } else {
            ctx->f48 = arg2;
        }
        ctx->f44 = 1;
    }
    return 0;
}
