/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 f2; u16 f4; } Type1;
typedef struct { s32 f0; s32 f4; } Type3;
typedef struct { Type3 f0; s32 f8; } Type4;
extern void *func_01EB62B8(void *, s32, void *);
extern void *func_01EB66E8(void *arg0);

/* Builds the {pointer, length} list for packet arg1 followed by a 12-byte trailer and appends it to arg0's list */
void *func_01EC19D0(u8 *arg0, u8 *arg1, Type3 arg2, s32 arg3) {
    Type4 t;
    IovList l;
    Type1 h;

    t.f0 = arg2;
    t.f8 = arg3;
    ((u8 *)&h.f2)[0] = arg1[0];
    ((u8 *)&h.f2)[1] = arg1[1];
    ((u8 *)&h.f0)[0] = arg1[0];
    ((u8 *)&h.f0)[1] = arg1[1];
    h.f2 &= 0xF800;
    h.f0 &= 0x7FF;
    if (h.f2 & 0x6000) {
        h.f4 = 4;
    } else {
        h.f4 = 2;
    }
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = arg1;
    l.v[l.count].n = h.f4 + h.f0;
    l.total += h.f4 + h.f0;
    l.count++;
    if (l.count < 8) {
        l.v[l.count].p = &t;
        l.v[l.count].n = 0xC;
        l.total += 0xC;
        l.count++;
    }
    return func_01EB62B8(arg0 + 0x2C, (s32)func_01EB66E8(arg0 + 0x2C), &l);
}
