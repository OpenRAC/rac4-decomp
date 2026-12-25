/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    s32 fC;
} Xfer;

typedef struct {
    u8 pad0[0x10];
    s32 f10[4];
} Hdr;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8[5];
    u8 *f1C;
    u8 *f20;
    s32 f24;
    u8 *f28;
    u8 *f2C;
    Hdr *f30;
    s32 f34;
    u8 *f38;
    s32 f3C;
    u8 *f40;
} Chan;

extern s32 func_00126F40(s32);
extern s32 func_00126F60(Xfer *, s32);
extern void libc_memset(void *, s32, s32);

/* Frees finished transfer handles, then queues the pending part of the ring (one or two pieces) and its header in a free slot. */
s32 func_01E9B468(Chan *p)
{
    Xfer x[3];
    s32 i;
    s32 slot;
    s32 n;
    s32 saved;
    s32 r;
    u8 *rd;
    u8 *wr;

    n = 0;
    slot = -1;
    for (i = 0; i < 5; i++) {
        if (p->f8[i] != 0) {
            if (func_00126F40(p->f8[i]) >= 0) {
                continue;
            }
            p->f8[i] = 0;
        }
        slot = i;
    }
    if (slot == -1) {
        return 0;
    }
    if (p->f4 != 0) {
        libc_memset(x, 0, sizeof(x));
        wr = p->f20;
        rd = p->f1C;
        if (rd < wr) {
            x[n].f0 = (u32)rd;
            x[n].f8 = wr - rd;
            x[n].f4 = (u32)(p->f38 + (rd - p->f28));
        } else if (wr < rd) {
            x[n].f0 = (u32)rd;
            x[n].f8 = p->f2C - rd;
            x[n].f4 = (u32)(p->f38 + (rd - p->f28));
            n++;
            x[n].f0 = (u32)p->f28;
            x[n].f8 = wr - p->f28;
            x[n].f4 = (u32)p->f38;
        } else {
            x[n].f0 = (u32)p->f28;
            x[n].f8 = p->f24;
            x[n].f4 = (u32)p->f38;
        }
        n++;
        saved = p->f30->f10[0];
        p->f30->f10[0] = p->f20 - p->f28;
        x[n].f0 = (u32)p->f30->f10;
        x[n].f8 = sizeof(p->f30->f10);
        x[n].f4 = (u32)(p->f40 + 0x10);
        r = func_00126F60(x, n + 1);
        p->f8[slot] = r;
        if (r != 0) {
            p->f4 = 0;
            p->f1C = p->f20;
        } else {
            p->f30->f10[0] = saved;
        }
    }
    return 0;
}
