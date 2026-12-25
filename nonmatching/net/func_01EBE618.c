/* Not matching yet: BYTES 175/748 (54 words differ) (tools/try_func.py func_01EBE618 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef enum { CLIMB_A, CLIMB_B } ClimbState;

typedef struct {
    u16 f0;
} Hdr;
typedef struct {
    void *data;
    s32 size;
} Vec;
typedef struct {
    s32 f0;
    Vec v[8];
    u32 total;
    s32 count;
} Msg_;
typedef struct {
    Vec v[8];
    u32 total;
    s32 count;
} Msg;
typedef struct {
    u8 f0;
    u8 pad[0xB];
    u16 fC;
    u16 padE;
} Info;
typedef struct Node {
    s32 type;
    struct Node *next;
    Info info;
    u8 data[1];
} Node;
typedef struct {
    char pad0[0xC];
    Node *head;
} List;
typedef struct {
    s32 state;
    char pad4[0x10];
    List list;
    char pad24[0x64 - 0x24];
    u16 f64;
    char pad66[6];
    s32 f6C;
} Peer;
typedef struct {
    char p0[4];
    s32 f4;
    char p8[0x6C - 8];
    u32 f6C;
} Obj;

extern s32 func_01EBFD78(Node *node, u32 *out);
extern void func_01EBFA50(Obj *o, Peer *peer, u16 flags, s32 len, void *h);
extern s32 func_01EBFB30(void *, void *, Msg *, s32, s32);
extern s32 func_01EBFCC0(Obj *o, List *list, u16 flags, Node *p, Msg *msg);

static __inline__ Node *list_head(List *l) { return l ? l->head : 0; }
#define node_info(n) ((n) ? &(n)->info : 0)

static __inline__ u32 wide(u32 v) { return v; }
static __inline__ u16 bit13(u16 f) { return f & 0x2000; }

static __inline__ void size_of_header(u16 *size, const u16 *type) {
    if (*type & 0x6000) {
        *size = 4;
    } else {
        *size = 2;
    }
}

/* Send a message to a peer: append it to a queued packet with room, or send it behind a new header. */
s32 func_01EBE618(Obj *o, Peer *peer, u16 flags, Msg *msg)
{
    u8 hdr[16];
    u16 type;
    u16 size;
    u32 pending;
    Node *node;
    u16 rel;
    Node *found = 0;
    s32 r;

    if (!o) {
        return 0xD2F2;
    }
    if (!peer) {
        return 0xD2F3;
    }
    if (peer->state != 0xD) {
        return 0xD2F3;
    }
    if (!msg) {
        return 2;
    }
    if (msg->total == 0 || o->f6C < msg->total) {
        return 2;
    }
    if (o->f4 != 1) {
        flags &= 0x7FFF;
    }
    node = 0;
    if (&peer->list) {
        node = peer->list.head;
    }
    if (node) {
        rel = flags & 0x2000;
        do {
            Info *info;
            u8 *data;
            u32 len;
            u32 type;

            info = node->type != 0 ? node_info(node) : 0;
            if (info) {
                data = node->type != 0 ? node->data : 0;
                if (data) {
                    u16 w = *(u16 *)data;
                    type = w & 0xF800;
                    len = w & 0x7FF;
                    func_01EBFD78(node, &pending);
                    if (info->f0 == 0 && (info->fC & 0x8000) && pending == 0 && !(type & 0x1000)) {
                        if (found && rel && (type & 0x2000)) {
                            found = 0;
                        }
                        if (!((type ^ flags) & 0xF000) && !found && !(o->f6C < len + msg->total)) {
                            found = node;
                        }
                    }
                }
            }
            node = node->next;
        } while (node);
    }
    if (found) {
        r = func_01EBFCC0(o, &peer->list, flags, found, msg);
        if (r) {
            return r;
        }
    } else {
        func_01EBFA50(o, peer, flags, msg->total, hdr);
        ((u8 *)&type)[0] = hdr[0];
        ((u8 *)&type)[1] = hdr[1];
        type &= 0xF800;
        size_of_header(&size, &type);
        if (msg->count < 8) {
            msg->v[msg->count].data = hdr;
            msg->v[msg->count].size = size;
            msg->total += size;
            msg->count++;
        }
        r = func_01EBFB30(o, &peer->list, msg, 0x8000, 0);
        msg->count--;
        msg->total -= msg->v[msg->count].size;
        if (r && (flags & 0x4000)) {
            peer->f64--;
            return r;
        }
    }
    if (flags & 0x1000) {
        peer->f6C++;
    }
    return 0;
}
