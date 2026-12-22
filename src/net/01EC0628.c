/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct { u8 bytes[8]; } A8;

typedef struct { u8 pad[0x5C]; u8 *data; } Context;
typedef struct { u8 pad[0x34]; u8 state[0x2C]; s32 id; u8 pad64[0x10]; s32 key; } Peer;
typedef struct { u8 pad[0x40]; s32 (*verify)(s32, s32, u32, u8 *, u16); } Ops;

extern Ops *D_001681A0;
extern s32 func_01EA8BA0(A8);
extern Peer *func_01EC1AF0(Context *, u8 *, A8, void *);
extern s32 func_01EC14B8(Peer *, u8 *, u32, u16 *);
extern void func_01EAB288(void *);
extern s32 func_01EC13E8(Peer *);
extern s32 func_01EC1310(Context *, u8 *, Peer *);
extern s32 func_01EC0FA8(Context *, Peer **, u8 *, A8, void *);
extern s32 func_01EC19D0(Context *, u8 *, A8, void *);
extern s32 func_01EC1438(Context *, u8 *, Peer *);
extern s32 func_01EC1670(Context *, u8 *, Peer *, s32);
extern s32 func_01EC0A78(Context *, Peer *, u8 *, u8 *, void *);

static inline void read16(u16 *dst, const u8 *p, u16 mask)
{
    ((u8 *)dst)[0] = p[0];
    ((u8 *)dst)[1] = p[1];
    *dst &= mask;
}

static inline void headerSize(u16 *bits, u16 *size) {
    if (*bits & 0x6000) *size = 4;
    else *size = 2;
}

static inline void getBlock(u8 *p, u16 *n, u8 **block, u8 **payload)
{
    *block = *payload = p + *n;
}

s32 func_01EC0628(Context *ctx, A8 addr, void *from, u32 size) {
    u16 extra;
    u16 len;
    u16 flags;
    u16 h1;
    u16 hlen;
    u16 h2;
    u16 skip;
    Peer *peer;
    u32 tag;
    s32 special, same;
    s32 result = 0;
    s32 process = 0;
    u8 *data;
    u8 *p;
    u8 *first;
    u8 *payload;
    u8 *block;
    u32 pos;
    s32 tagged;
    s32 err;

    peer = 0;
    special = 0;
    same = 0;
    if (func_01EA8BA0(addr)) return 2;
    if (!from) return 2;
    data = ctx->data;
    pos = 2;
    peer = func_01EC1AF0(ctx, data, addr, from);
    if (peer) {
        if (*(u16 *)data & 0x4000) {
            extra = 0;
            err = func_01EC14B8(peer, data + 2, size - 2, &extra);
            if (err) return err;
            pos += extra;
        }
        if ((*(u16 *)data & 0x3FF) == peer->id) same = 1;
        else func_01EAB288(peer->state);
    }
    if (size == pos) return 0;
    if (size - pos < 2) return 0xD2F5;
    first = p = data + pos;
    read16(&len, p, 0x7FF);
    if (peer) {
        if (*(u16 *)data & 0x1000) {
            err = func_01EC13E8(peer);
            if (err) return err;
        }
        if (*(u16 *)data & 0x2000) {
            err = func_01EC1310(ctx, p, peer);
            if (err) return err;
        }
    }
    if (*(u16 *)data & 0x8000) {
        if (!peer) {
            if (*(u16 *)data & 0x800) {
                err = func_01EC0FA8(ctx, &peer, data, addr, from);
                if (err) return err;
                if (peer) {
                    process = 1;
                    special = 1;
                }
            } else if ((*(u16 *)data & 0x3FF) == 0x1C3) {
                err = func_01EC19D0(ctx, first, addr, from);
                if (err) return err;
            }
        } else {
            u16 header;
            u16 raw;
            ((u8 *)&flags)[0] = first[0];
            ((u8 *)&flags)[1] = first[1];
            raw = flags;
            header = *(u16 *)data;
            flags = raw & 0xF800;
            if (header & 0x800) {
                process = 1;
                special = 1;
            } else if (!len) {
                err = func_01EC1438(ctx, data, peer);
                if (err) return err;
            } else {
                process = 1;
            }
        }
    }
    if (!process) return 0;
    while (result == 0 && pos < size) {
        p = data + pos;
        read16(&h1, p, 0xF800);
        headerSize(&h1, &hlen);
        getBlock(p, &hlen, &block, &payload);
        read16(&len, p, 0x7FF);
        read16(&flags, p, 0xF800);
        read16(&h2, p, 0xF800);
        headerSize(&h2, &skip);
        pos += skip + len;
        if (flags & 0x8000) {
            pos += 4;
            __builtin_memcpy(&tag, payload + len, 4);
            tagged = 1;
        } else {
            tag = 0;
            tagged = 0;
        }
        if (pos > size) {
            result = 0xD2F5;
            break;
        }
        if (tagged) {
            if (special) {
                block = payload + 10;
                len -= 10;
            }
            if (D_001681A0->verify(-1, peer->key, tag, block, len)) { result = 0xD2F5; break; }
        }
        if (!special) result = func_01EC1670(ctx, p, peer, same);
        else result = func_01EC0A78(ctx, peer, data, p, from);
    }
    return result;
}
