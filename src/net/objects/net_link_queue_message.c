/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 type;
    s32 target;
    s32 flags;
    u32 length;
    s32 batched_count;
    u8 data[0x200];
} NetBuf;

typedef struct {
    u8 pad0[0x44];
    s32 f44;
    s32 f48;
    u8 pad4C[0x38];
    NetBuf batch;
} NetCtx;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 net_link_write_packet(void *);

// Queues or flushes a packet payload in NetCtx, batching compatible message types and updating ack state.
s32 net_link_queue_message(NetCtx *ctx, s32 type, s32 arg2, u8 *src, u32 len, s32 flags) {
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
    buf = &ctx->batch;
    flag7 = (flags >> 7) & 1;
    if (buf->batched_count != 0) {
        if ((type == 2 || type == 3 || type == 0x32 || type == 0x33) && buf->type == type && buf->target == arg2 && buf->length + len <= 0x200) {
            batch = 1;
        } else {
            batch = 0;
        }
    } else {
        batch = 1;
    }
    if (!batch) {
        ret = net_link_write_packet(ctx);
        if (ret != 0) {
            return ret;
        }
    }
    buf->flags = flags;
    buf->type = type;
    buf->target = arg2;
    libc_memcpy(buf->data + buf->length, src, len);
    buf->length += len;
    buf->batched_count++;
    if (type != 2 && type != 3 && type != 0x32 && type != 0x33) {
        net_link_write_packet(ctx);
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
