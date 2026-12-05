/* Not matching yet: BYTES 161/224 (tools/try_func.py func_01EBCB40 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { char _p0[0x50]; } Slot_50;
typedef struct { char _p0[0x184]; Slot_50 *slots; char _p188[0x14]; u16 f19C; char _p19E[4]; u16 f1A2; u16 f1A4; } Conn;
extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EA9888(u8 *p, u32 v);
extern s32 func_01EABC68(u32 *out);
extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBAE58(Conn *, Slot_50 *, u16, IovList *);

s32 func_01EBCB40(Conn *c) {
    IovList l;
    u8 buf[6];
    u8 *bp = buf;
    u32 id;
    u16 a = c->f1A2;

    if (a < c->f19C) {
        u16 b = c->f1A4;
        if (a != b) {
            if (b == 0xFFFE) {
                return 0;
            }
            func_01EABC68(&id);
            func_01EA9888(bp + 2, id);
            func_01EA9828(bp, func_01EB8E98(0xF, 6));
            l.count = 0;
            l.total = 0;
            l.v[l.count].p = bp;
            l.v[l.count].n = sizeof(buf);
            l.total += sizeof(buf);
            l.count++;
            return func_01EBAE58(c, &c->slots[c->f1A2], 0xF000, &l);
        }
    }
    return 0xD4E6;
}
