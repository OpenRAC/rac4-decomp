/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"

typedef struct {
    s32 pad, mode;
    u8 p8[0x70];
    u16 id;
} Obj;
typedef struct {
    int active;
    u8 gap[16];
    u16 flags;
} Entry;
typedef struct {
    s32 pad[5];
    s32 queue[3];
    Entry *head;
    u8 p24[0x38];
    u16 id;
    u8 p5e[6];
    u16 seq;
    u8 p66[14];
    int key;
} Peer;
typedef struct {
    u16 flags, seq;
} Hdr;
typedef struct {
    u32 code;
    u8 type, zero;
    u16 src, dst;
    u8 data[64];
} Msg;
typedef struct {
    u8 pad[48];
    void (*fill)(int, int, u8 *);
} Ops;
extern Ops *D_00168220;
extern void func_01EB6250(s32 *);
extern void func_01EBFA50(Obj *, Peer *, u16, s32, Hdr *);
extern s32 func_01EBFB30(Obj *, s32 *, PalNetSpans *, u16, int);
s32 func_01EC0DB8__pal(Obj *o, Peer *p) {
    Hdr hdr;
    PalNetSpans list;
    Msg msg;
    Hdr info;
    Entry *e;
    int len, result;
    u16 flags;
    while ((e = p->queue ? p->head : NULL) && e->active) {
        if (e->flags & 0x800)
            goto remove;
        return 0;
    }
    goto build;
remove:

    func_01EB6250(p->queue);
    p->seq--;
build:
    msg.code = 0x20a0013;
    msg.type = 2;
    msg.src = p->id;
    msg.dst = o->id;
    msg.zero = 0;
    if (o->mode == 1) {
        len = 74;
        D_00168220->fill(-1, p->key, msg.data);
        flags = 0xc000;
    } else {
        len = 10;
        flags = 0x4000;
    }
    func_01EBFA50(o, p, flags, len, &hdr);
    ((u8 *)&info)[0] = ((u8 *)&hdr)[0];
    ((u8 *)&info)[1] = ((u8 *)&hdr)[1];
    info.flags &= 0xf800;
    if (info.flags & 0x6000)
        info.seq = 4;
    else
        info.seq = 2;
    list.total = list.count = 0;
    if (list.count < 8) {
        list.v[list.count].data = &msg;
        list.v[list.count].size = len;
        list.total += len;
        list.count++;
    }
    if (list.count < 8) {
        int n = info.seq;
        list.v[list.count].data = &hdr;
        list.v[list.count].size = n;
        list.total += n;
        list.count++;
    }
    result = func_01EBFB30(o, p->queue, &list, 0x8800, 0);
    if (result)
        p->seq--;
    return result;
}
