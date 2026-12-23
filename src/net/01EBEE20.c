/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u16 f0; u16 f2; } Hdr;
typedef struct { void *data; s32 size; } Vec;
typedef struct { Vec v[8]; u32 total; s32 count; } Msg;
typedef struct { u32 f0; u32 f4; u8 data[0x12]; } Pkt;
typedef struct { char _p0[0x3C]; s32 list[2]; void *f44; char _p48[0x54 - 0x48]; s32 f54; char _p58[0x6C - 0x58]; u32 f6C; } Obj;

extern void *func_01EB66E8(void *arg0);
extern void func_01EBFA50(Obj *o, void *peer, u16 flags, s32 len, Hdr *h);
extern s32 func_01EBFB30(void *, void *, Msg *, s32, s32);
extern s32 func_01EBFCC0(s32 unused, s32 a, u16 flags, Pkt *p, Msg *o);

/* Send a message: append it to the last queued packet, or send it behind a new header. */
s32 func_01EBEE20(Obj *o, u16 flags, Msg *msg)
{
    struct { u16 len; u16 type; u16 size; u16 min; } h;
    Hdr hdr;
    Hdr tmp;
    Pkt *pkt;
    u8 *raw;
    s32 r;

    h.min = 0;
    if (!o) {
        return 0xD2F2;
    }
    if (!msg) {
        return 2;
    }
    if (msg->total == 0 || o->f6C < msg->total) {
        return 2;
    }
    if (flags & 0x4000) {
        return 2;
    }
    flags &= 0x7FFF;
    if (!o->f44) {
        return 0;
    }
    if (flags & 0x1000) {
        o->f54 = 1;
    }
    pkt = func_01EB66E8(o->list);
    if (pkt) {
        raw = (u8 *)pkt + 0x18;
        ((u8 *)&h.len)[0] = raw[0];
        ((u8 *)&h.len)[1] = raw[1];
        h.len &= 0x7FF;
        ((u8 *)&h.type)[0] = raw[0];
        ((u8 *)&h.type)[1] = raw[1];
        h.type &= 0xF800;
        if (h.type & 0x6000) {
            h.size = 4;
        } else {
            h.size = 2;
        }
        if (flags & 0x6000) {
            h.min = 4;
        } else {
            h.min = 2;
        }
        if (pkt->f0 != 0 && h.size < pkt->f0 && h.size >= h.min && o->f6C >= h.len + msg->total + h.size) {
            r = func_01EBFCC0((s32)o, (s32)o->list, flags, pkt, msg);
            if (r == 0) {
                goto fail;
            }
            goto done;
        }
    } else {
        func_01EBFA50(o, 0, flags, msg->total, &hdr);
        ((u8 *)&tmp)[0] = ((u8 *)&hdr)[0];
        ((u8 *)&tmp)[1] = ((u8 *)&hdr)[1];
        tmp.f0 &= 0xF800;
        if (tmp.f0 & 0x6000) {
            h.size = 4;
        } else {
            h.size = 2;
        }
        if (msg->count < 8) {
            msg->v[msg->count].data = &hdr;
            msg->v[msg->count].size = h.size;
            msg->total += h.size;
            msg->count++;
        }
        r = func_01EBFB30(o, o->list, msg, flags, 0);
        if (r) {
            goto done;
        }
        msg->count--;
        msg->total -= msg->v[msg->count].size;
    }
fail:
    r = 0;
done:
    return r;
}
