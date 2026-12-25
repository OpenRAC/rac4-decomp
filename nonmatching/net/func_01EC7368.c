/* Not matching yet: BYTES 4/908 (1 words differ) (tools/try_func.py func_01EC7368 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "net_transfer_record.h"

typedef struct {
    s32 type;
    s32 channel;
    s32 flags;
    u32 len;
    s32 count;
    u8 data[0x200];
} NetBuf;

typedef struct {
    u8 pad0[8];
    s32 handle;
    s32 state;
    u8 pad10[0x10];
    s32 f20[0x13];
    NetTransferQueue queue;
    NetBuf buf;
} NetCtx;

typedef struct {
    s32 f0;
    s32 mode;
    u8 pad8[0x68];
    u32 version;
} Peer;

typedef struct {
    u8 pad0[0x3C];
    s32 (*send)(s32, s32, u8 *, u32);
} NetHooks;

extern s32 D_0016955C;
extern NetHooks *D_001681A0;

extern Peer *func_01EC5280(s32);
extern s32 func_01EC57D8(NetCtx *, u32);
extern s32 func_01EC7878(s32);
extern s32 func_01EA7338(NetTransferQueue *, u8 **);
extern s32 func_01EA97E0(u8 *, s32);
extern s32 func_01EA9828(u8 *, s32);
extern s32 func_01EA9800(u8 *, u8 *);
extern s32 func_01EA9888(u8 *, u32);
extern s32 func_01EA6E18(NetTransferQueue *, u32);
extern void func_0011A370(u8 *, u8 *, s32);
extern void func_0011A518(u8 *, s32, s32);

/* Writes the batched payload of the context out as one packet. */
s32 func_01EC7368(NetCtx *ctx) {
    u8 *base = 0;
    u8 size = 0;
    Peer *peer;
    NetTransferQueue *queue;
    NetBuf *buf;
    u8 *out;
    u32 len;
    s32 type;
    s32 key;
    s32 hasKey;
    s32 used;
    u8 *data;
    s32 ret;
    u8 *flags20;

    peer = func_01EC5280(ctx->handle);
    queue = &ctx->queue;
    ret = 3;
    if (queue != 0) {
        buf = &ctx->buf;
        if (buf != 0) {
            type = buf->type & 0x7F;
            len = buf->len;
            flags20 = ctx->pad10 + 0x10;
            if (flags20 != 0) {
                ret = 0;
                if (buf->count != 0) {
                    ret = 2;
                    if (len + 0x48 < 0x249) {
                        s32 err = func_01EC57D8(ctx, len + 0x48);

                        if (err != 0) {
                            ret = err;
                        } else {
                            key = func_01EC7878(ctx->handle);
                            hasKey = key != 0;
                            if (hasKey && ctx->state != 1) {
                                ret = 0xCB31;
                            } else {
                                s32 err = func_01EA7338(queue, &base);

                                if (err != 0) {
                                    ret = err;
                                } else {
    out = base;
    used = 0;
    if (hasKey && len != 0) {
        out += 7;
    } else {
        out += 3;
    }
    if (type == 3 || type == 0x33 || type == 0x1B) {
        if (type == 0x33) {
            used++;
            func_01EA97E0(out++, (u8)buf->flags);
        }
        func_01EA9828(out, (u16)buf->channel);
        out += 2;
        used += 2;
    }
    if (type == 4 || type == 0x34) {
        if (peer->version >= 0x6E) {
            if (type == 0x34) {
                used++;
                func_01EA97E0(out++, (u8)buf->flags);
            }
            data = buf->data;
            func_01EA9800(data, &size);
            if (size & 0x80) {
                size = (size & 0x7F) + 3;
            } else {
                size++;
            }
            func_0011A370(out, data, size);
            used += size;
            out += size;
        }
    }
    if (size < len) {
        len -= size;
        func_0011A370(out, buf->data + size, len);
        if (hasKey) {
            if ((key & 0xE0000000) == 0xE0000000) {
                u32 padded = len + 0x3F;

                padded -= padded % 0x40;

                if (len < padded) {
                    {
                        u32 extra = padded - len;

                        func_0011A518(out + len, 0, extra);
                    }
                    len = padded;
                }
            }
            if (!(D_0016955C == 0 && peer->mode == 1 &&
                  (type == 2 || type == 3 || type == 4 || type == 0x32 || type == 0x33 || type == 0x34))) {
                key = D_001681A0->send(ctx->handle & 0x7FFFFFFF, 0xFFFF, out, len);
            }
        }
        out += len;
        used += len;
    }
    {
        u8 head = hasKey == 0 ? type : type | 0x80;

        *base = head;
    }
    func_01EA9828(base + 1, (u16)used);
    if (hasKey && len != 0) {
        func_01EA9888(base + 3, key);
    }
                                    s32 err = func_01EA6E18(queue, out - base);

                                    if (err != 0) {
                                        ret = err;
                                    } else {
                                        ret = 2;
                                        if ((u32)(out - base) < 0x249) {
                                            ret = 0;
                                            buf->len = 0;
                                            buf->count = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
