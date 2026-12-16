/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u8 pad1C[0x50 - 0x1C]; } Item_50;
typedef struct {
    s32 f0;
    u8 pad4[0x184 - 4];
    Item_50 *f184;
    u8 pad188[0x190 - 0x188];
    Item_50 **f190;
    u8 pad194[0x19C - 0x194];
    u16 f19C;
    u8 pad19E[0x1BC - 0x19E];
    s32 f1BC;
} Ctx_1C0;
extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBAEE0(Ctx_1C0 *, Item_50 **, u32, u16, IovList *);
extern s32 func_01EBEE20(s32, s32, IovList *);

// Pushes a type-10 header, sends to the slots in [start, end) whose bit is set in mask, then pops the header.
s32 func_01EB81C0__pal(Ctx_1C0 *c, u16 start, u16 end, u8 *mask, u16 flags, IovList *l) {
    u16 msg;
    u32 n;
    s32 deferred;
    s32 r;
    Item_50 *s;
    u16 i;

    n = 0;
    deferred = 0;
    if (c == NULL) {
        return 2;
    }
    if (mask == NULL) {
        return 2;
    }
    if (c->f19C < end) {
        return 2;
    }
    flags |= 0x8000;
    msg = func_01EB8E98(10, (u16)(l->total + 2));
    if (l->count < 8) {
        l->v[l->count].p = &msg;
        l->v[l->count].n = 2;
        l->total += 2;
        l->count++;
    }
    for (i = start; i < end; i++) {
        if ((mask[i >> 3] >> (i & 7)) & 1) {
            s = &c->f184[i];
            if (s->f18 != 0 && !(flags & 0x4000) && c->f1BC != 0) {
                deferred = 1;
                continue;
            }
            if ((u32)(s->f0 - 3) < 2U) {
                c->f190[n++] = s;
            }
        }
    }
    r = func_01EBAEE0(c, c->f190, n, flags, l);
    if (r != 0 && r != 0xD2F3) {
        return r;
    }
    r = 0;
    if (deferred) {
        r = func_01EBEE20(c->f0, flags, l);
        if (r != 0) {
            return r;
        }
    }
    l->count--;
    l->total -= l->v[l->count].n;
    return r;
}
