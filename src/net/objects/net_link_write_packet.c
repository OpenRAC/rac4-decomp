/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "net_transfer_record.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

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
extern NetHooks *net_callbacks;

extern Peer *net_session_find(s32);
extern s32 net_link_reserve_send_space(NetCtx *, u32);
extern s32 net_session_query_encryption(s32);
extern s32 dme_ring_write_pointer(NetTransferQueue *, u8 **);
extern s32 dme_write_u8(u8 *, s32);
extern s32 dme_write_le16(u8 *, s32);
extern s32 dme_read_u8(u8 *, u8 *);
extern s32 dme_write_le32(u8 *, u32);
extern s32 dme_ring_commit_write(NetTransferQueue *, u32);
extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(u8 *, s32, s32);

/* Writes the batched payload of the context out as one packet. */
s32 net_link_write_packet(NetCtx *ctx) {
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

    peer = net_session_find(ctx->handle);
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
                        s32 err = net_link_reserve_send_space(ctx, len + 0x48);

                        if (err != 0) {
                            ret = err;
                        } else {
                            key = net_session_query_encryption(ctx->handle);
                            hasKey = key != 0;
                            if (hasKey && ctx->state != 1) {
                                ret = 0xCB31;
                            } else {
                                s32 err = dme_ring_write_pointer(queue, &base);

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
            dme_write_u8(out++, (u8)buf->flags);
        }
        dme_write_le16(out, (u16)buf->channel);
        out += 2;
        used += 2;
    }
    if (type == 4 || type == 0x34) {
        if (peer->version >= 0x6E) {
            if (type == 0x34) {
                used++;
                dme_write_u8(out++, (u8)buf->flags);
            }
            data = buf->data;
            dme_read_u8(data, &size);
            if (size & 0x80) {
                size = (size & 0x7F) + 3;
            } else {
                size++;
            }
            libc_memcpy(out, data, size);
            used += size;
            out += size;
        }
    }
    if (size < len) {
        len -= size;
        libc_memcpy(out, buf->data + size, len);
        if (hasKey) {
            if ((key & 0xE0000000) == 0xE0000000) {
                u32 padded = len + 0x3F;

                padded -= padded % 0x40;

                if (len < padded) {
                    {
                        u32 extra = padded - len;

                        libc_memset(out + len, 0, extra);
                    }
                    len = padded;
                }
            }
            if (!(D_0016955C == 0 && peer->mode == 1 &&
                  (type == 2 || type == 3 || type == 4 || type == 0x32 || type == 0x33 || type == 0x34))) {
                key = net_callbacks->send(ctx->handle & 0x7FFFFFFF, 0xFFFF, out, len);
            }
        }
        out += len;
        used += len;
    }
    {
        s32 plain, marked, head;

        /* FAKEMATCH: no instruction. The disc keeps the copy of type that the select reads; -rnreg's copy propagation puts
         * type itself into the select and drops the copy, unless something other than a plain move sets it last.
         * volatile: without it sched2 puts the copy behind the xori and the ori. */
        __asm__ volatile("" : "=r"(plain) : "0"(type));
        marked = type | 0x80;
        if (hasKey) {
            head = marked;
            /* FAKEMATCH: a dead store, no instruction. With two statements in this arm the branch becomes a select only behind
             * combine, in the pass that compares hasKey by xori; with one it becomes a movz on hasKey itself in cse1. */
            ret = 0;
        } else {
            head = plain;
        }
        *base = head;
    }
    dme_write_le16(base + 1, (u16)used);
    if (hasKey && len != 0) {
        dme_write_le32(base + 3, key);
    }
                                    s32 err = dme_ring_commit_write(queue, out - base);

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
