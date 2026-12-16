/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u8 pad1C[0x3E - 0x1C]; u16 f3E[4]; u8 pad46[0x50 - 0x46]; } Item_50;
typedef struct { Item_50 **f0; Item_50 *f4[3]; s32 f10; s32 f14; } Group_18;
typedef struct {
    s32 f0;
    u8 pad4[0x184 - 4];
    Item_50 *f184;
    Group_18 *f188;
    u8 pad18C[0x190 - 0x18C];
    Item_50 **f190;
    u8 pad194[0x19C - 0x194];
    u16 f19C;
    u8 pad19E[0x1D8 - 0x19E];
    u32 f1D8;
} Ctx_1DC;
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; } Msg_8;
extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern void func_01EB9880(void *, s32 *, u16 *);
extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EA97E0(u8 *arg0, s32 arg1);
extern s32 func_01EBAEE0(void *c, Item_50 **arg1, u32 n, u16 d, s32 e5);

static inline void iov_push(IovList *l, void *p, s32 n) {
    if (l->count < 8) {
        l->v[l->count].p = p;
        l->v[l->count].n = n;
        l->total += n;
        l->count++;
    }
}

// Builds an 8-byte header for record idx/sub, pushes it on l and sends it to the group's peers (mode 1) or to every other member (mode 0).
s32 func_01EB8BE0__pal(Ctx_1DC *c, u8 idx, u8 sub, u16 flags, u8 prio, IovList *l) {
    Msg_8 msg;
    u16 self;
    s32 state;
    Group_18 *g;
    u32 n;
    u32 j;

    self = 0xFFFE;
    state = 0;
    if (c == NULL) {
        return 2;
    }
    if (idx >= c->f1D8) {
        return 2;
    }
    if (sub >= 4) {
        return 2;
    }
    if (l == NULL) {
        return 2;
    }
    func_01EB9880(c, &state, &self);
    if (self >= c->f19C) {
        return 0xD4ED;
    }
    if (c->f188 != NULL) {
        g = &c->f188[idx];
        func_01EA9828((u8 *)&msg.f0, func_01EB8E98(11, (u16)(l->total + 8)));
        func_01EA9828((u8 *)&msg.f2, c->f184[self].f3E[sub]++);
        func_01EA9828((u8 *)&msg.f4, self);
        func_01EA97E0(&msg.f6, (u8)(idx | (sub << 6)));
        func_01EA97E0(&msg.f7, ((prio & 0xF) << 4) | (flags & 0xF));
        iov_push(l, &msg, 8);
        if (&c->f184[self] != g->f0[self]) {
            return 0xD4EE;
        }
        if (g->f14 == 1) {
            Item_50 *peers[3];

            n = 0;
            for (j = 0; j < 3; j++) {
                if (g->f4[j] != NULL) {
                    peers[n++] = g->f4[j];
                }
            }
            func_01EBAEE0(c, peers, n, flags, (s32)l);
            return 0;
        }
        if (g->f14 == 0) {
            n = 0;
            j = 0;
            if (c->f19C != 0) {
                do {
                    if (j != self && g->f0[j] != NULL) {
                        c->f190[n++] = g->f0[j];
                    }
                } while (++j < c->f19C);
            }
            func_01EBAEE0(c, c->f190, n, flags, (s32)l);
        }
    }
    return 0;
}
