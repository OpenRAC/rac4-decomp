/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"

typedef struct {
    u32 sec, day;
} Date;
typedef struct Node {
    u8 pad0[8];
    struct Node *parent;
    u8 padC[8];
    s32 flags;
    u8 pad18[16];
    u32 stamp;
    u8 pad2C[12];
    Date date;
    u8 pad40[40];
    s32 key[4];
    u8 pad78[0x40];
    s32 issuer[4];
} Node;
extern s32 func_01EE1758(s32 *, s32 *);
extern s32 func_01EE2CE0(u8 *, u8 *);

s32 func_01EE3070(Node *p)
{
    Date d;
    u32 days;
    Node *q;
    s32 r;
    if (!p)
        return 0x200;
    if (p->flags & 4)
        return p->flags;
    if (p->stamp) {
        days = p->stamp / 86400;
        d.day = 2440587 + days;
        d.sec = 43200 + (p->stamp - days * 86400);
        if (d.sec >= 86400) {
            d.day++;
            d.sec -= 86400;
        }
        if (d.day >= p->date.day && (d.day > p->date.day || d.sec >= p->date.sec))
            p->flags |= 0x100;
    }
    if (!p->parent) {
        if (!func_01EE1758(p->key, p->issuer)) {
            p->flags |= 0x40;
            q = p;
        } else {
            p->flags &= ~0x40;
            q = (Node *)func_01EE1770(p->issuer);
        }
        p->parent = q;
        if (q && !func_01EE2CE0((u8 *)p, (u8 *)q)) {
            if (p->flags & 0x40) {
                p->flags = (p->flags & ~0x18) | 4;
                if (p->flags & 0x80)
                    p->flags |= 0x10;
            } else
                p->flags |= 0x18;
        } else
            p->flags = (p->flags & ~0x18) | 12;
    }
    if ((p->flags & 0x18) != 0x18)
        return p->flags;
    if (p->flags & 0x40)
        return p->flags;
    {
        r = func_01EE3070(p->parent);
        if ((r & 0x18) != 0x18)
            p->flags = (p->flags & ~0x18) | (r & 0x118) | 4;
    }
    return p->flags;
}
