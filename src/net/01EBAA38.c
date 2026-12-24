/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 idx; u8 f4; } Hdr6;
typedef struct { s32 f0; u8 pad4[0x1C - 4]; s32 f1C; u8 pad20[0x34 - 0x20]; u16 f34; u8 pad36[0x50 - 0x36]; } Slot;
typedef struct {
    u8 pad0[0x184];
    Slot *f184;
    s32 f188;
    u8 f18C;
    u8 pad18D[0x19C - 0x18D];
    u16 f19C;
    u16 f19E;
    u16 f1A0;
    u16 f1A2;
    u16 f1A4;
    u8 pad1A6[0x1F0 - 0x1A6];
    void (*f1F0)(u16, s32, s32, s32);
    u8 pad1F4[0x1FC - 0x1F4];
    void (*f1FC)(u16, s32, s32);
    u8 pad200[0x218 - 0x200];
    s32 f218;
} Conn;

extern s32 func_01EB8608(Conn *, u8);
extern u16 func_01EB8E98(s32, s32);
extern s32 func_01EBAE58(void *, void *, u16, IovList *);

/* Looks whether the host may leave its waiting state: once no peer is still joining or moving, tells the callback
 * the host's place among the connected peers and greets those that came before it. Returns 0, 3 without that callback, or a send error. */
s32 func_01EBAA38(Conn *c) {
    Hdr6 h;
    IovList l;
    u16 greeting;
    s32 state;
    s32 connected = 0;
    s32 place = 1;
    s32 joining = 0;
    s32 moving = 0;
    s32 result;
    u16 host = 0xFFFE;
    u16 number;
    u16 i;
    Slot *s;
    Slot *slots;

    if (c->f1A4 == host) {
        return 0;
    }
    host = c->f1A4;
    slots = c->f184;
    state = slots[host].f0;
    number = slots[host].f34;
    for (i = 0; i < c->f19C; i++) {
        switch (slots[i].f0) {
        case 0:
            break;
        case 1:
        case 2:
            joining++;
            break;
        case 3:
        case 4:
            connected++;
            if (slots[i].f34 < number) {
                place++;
            }
            break;
        case 5:
            h.f0 = func_01EB8E98(0x12, 6);
            l.count = 0;
            l.total = 0;
            h.idx = i;
            h.f4 = 0;
            l.v[l.count].p = &h;
            l.v[l.count].n = sizeof(h);
            l.total += sizeof(h);
            l.count++;
            result = func_01EBAE58(c, &slots[c->f1A2], 0xF000, &l);
            if (result != 0) {
                return result;
            }
            slots = c->f184;
            slots[i].f0 = 6;
            moving++;
            break;
        case 6:
            moving++;
            break;
        case 7:
        case 8:
        case 9:
            break;
        }
    }
    if (state != 7 || joining != 0 || connected == 0) {
        return 0;
    }
    if (moving != 0) {
        return 0;
    }
    slots[host].f0 = 8;
    if (c->f1F0 == NULL) {
        return 3;
    }
    c->f1F0(host, place, 0, c->f218);
    s = c->f184;
    for (i = 0; i < c->f19C; i++) {
        if (s->f0 == 3 || s->f0 == 4) {
            if (s->f1C != 0) {
                s->f1C = 0;
                c->f1FC(i, 0, c->f218);
            } else if (s->f34 < number) {
                greeting = func_01EB8E98(1, 2);
                l.count = 0;
                l.total = 0;
                l.v[l.count].p = &greeting;
                l.v[l.count].n = sizeof(greeting);
                l.total += sizeof(greeting);
                l.count++;
                result = func_01EBAE58(c, s, 0xF000, &l);
                if (result != 0) {
                    return result;
                }
                c->f19E++;
            }
        }
        s++;
    }
    if (c->f188 != 0 && c->f18C != 0xFF) {
        func_01EB8608(c, c->f18C);
        c->f18C = 0xFF;
    }
    return 0;
}
