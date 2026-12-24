/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef enum { STATE_NONE = -1, STATE_START } State;

typedef struct {
    State state;
    s32 user;
    u8 pad08[4];
    s32 flags;
    u8 *in;
    u32 inLength;
    u8 *text;
    u32 textLength;
    u8 *out;
    u32 outLength;
    u8 *data;
    u32 dataLength;
} Pump;

typedef struct {
    State state;
    u8 pad04[4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u32 f18;
    u32 f1C;
    u8 pad20[0x10];
    s32 f30;
    void *f34;
    s32 f38;
    s32 f3C;
    u8 pad40[0x414 - 0x40];
    u32 f414;
    u8 pad418[4];
    u8 *f41C;
    u8 *f420;
    u8 f424[0x800];
} Link;

extern s32 func_01EDEB80(Link *, u8 *, u32);
extern s32 func_01EDEEB8(Link *, u8 *, u32);
extern s32 func_01EDF0D0(Link *, u8 *, u32);
extern s32 func_01EDF1A0(Link *, u8 *, u32);
extern u32 func_01EDFB28(Link *, u8 *, u32);
extern s32 func_01EE0C28(Link *, u8, u8 *, u32);
extern s32 func_01EE0E18(Link *, s32, s32);
extern s32 func_01EE3070(void *);

/* Runs a secure link one step: feeds it the received bytes, answers the handshake states until none is left, and hands back what is to be sent and what was read. */
s32 func_01EDF750(Pump *pump, Link *link) {
    State state;
    s32 user;
    u32 used;

    if (link == 0 || pump == 0) {
        return -1;
    }
    pump->outLength = 0;
    pump->dataLength = 0;
    link->f18 = 0;
    link->f1C = 0;
    state = pump->state;
    user = pump->user;
    link->f30 = 0;
    pump->out = 0;
    pump->data = 0;
    link->f3C = user;
    if (state != link->state) {
        link->state = state;
        switch (state) {
        case 3:
            link->f38 = user;
            link->state = 5;
            link->f8 = 0;
            link->fC = 0;
            link->f10 = 0;
            link->f14 = 0;
            link->f18 += func_01EDEB80(link, link->f424, sizeof(link->f424));
            link->state = 6;
            break;
        case 0x30:
            func_01EE0E18(link, 1, 0);
            link->state = 0x31;
            break;
        case 0x32:
            link->state = 2;
            break;
        }
    }
    pump->state = link->state;
    used = 0;
    for (;;) {
        u32 count, left, length;

        if (pump->in == 0) {
            break;
        }
        length = pump->inLength;
        if (used >= length) {
            break;
        }
        count = link->f414 >> 1;
        left = length - used;

        if (count >= left) {
            count = left;
        }
        used += func_01EDFB28(link, pump->in + used, count);
        if (link->f30 != 0) {
            return link->f30;
        }
    }
    do {
        pump->state = link->state;
        switch (link->state) {
        case 9:
            pump->flags = func_01EE3070(link->f34);
            if ((pump->flags & 0x14) == 0x14) {
                pump->state = link->state = 10;
            } else {
                pump->state = link->state = 11;
            }
            break;
        case 10:
            link->state = 0x10;
            break;
        case 15:
            link->state = 0x10;
            break;
        case 11:
        case 12:
            link->state = 0x33;
            break;
        case 0x10:
            link->f18 += func_01EDEEB8(link, link->f424 + link->f18, sizeof(link->f424) - link->f18);
            link->state = 0x12;
            break;
        case 0x12:
            link->f18 += func_01EDF0D0(link, link->f424 + link->f18, sizeof(link->f424) - link->f18);
            link->f18 += func_01EDF1A0(link, link->f424 + link->f18, sizeof(link->f424) - link->f18);
            link->state = 0x14;
            break;
        case 0x13:
            link->f18 += func_01EDF0D0(link, link->f424 + link->f18, sizeof(link->f424) - link->f18);
            link->f18 += func_01EDF1A0(link, link->f424 + link->f18, sizeof(link->f424) - link->f18);
            link->state = 0x15;
            break;
        case 0x15:
            link->state = 0x20;
            break;
        case 0x33:
            link->state = 0x34;
            break;
        }
    } while (pump->state != link->state);
    if (pump->textLength != 0 && pump->text != 0) {
        if (link->state != 0x20) {
            return -5;
        }
        func_01EE0C28(link, 0x17, pump->text, pump->textLength);
    }
    if (link->f18 != 0) {
        pump->outLength = link->f18;
        pump->out = link->f424;
    }
    if (link->f1C != 0) {
        pump->dataLength = link->f1C;
        pump->data = link->f420;
    }
    return 0;
}
