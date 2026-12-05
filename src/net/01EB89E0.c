/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
extern u16 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBAEE0(void *, s32, s32, u16, IovList *);

s32 func_01EB89E0(u8 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    struct { u16 f0; u8 f2; u16 f4; u32 f8; } msg;
    IovList l;
    u8 idx;
    u16 j;
    s32 r;
    s32 e;

    idx = arg1;
    j = arg2;
    r = 0;
    if (arg0 == NULL) {
        return 2;
    }
    if (idx >= *(u32 *)(arg0 + 0x1D8)) {
        return 2;
    }
    if (*(u8 **)(arg0 + 0x188) == NULL) {
        return 3;
    }
    if (j >= *(u16 *)(arg0 + 0x19C)) {
        return 2;
    }
    if (arg3 < 4) {
        u8 *base = *(u8 **)(*(u8 **)(arg0 + 0x188) + idx * 0x18);
        u8 *p = *(u8 **)(base + j * 4);
        *(u32 *)(p + 0x48) = arg3;
        msg.f0 = func_01EB8E98(9, 0xC);
        msg.f2 = idx;
        msg.f4 = j;
        msg.f8 = arg3;
        l.count = 0;
        l.total = 0;
        l.v[l.count].p = &msg;
        l.v[l.count].n = 0xC;
        l.total += 0xC;
        l.count++;
        e = func_01EBAEE0(arg0, 0, 0, 0xF000, &l);
        if (e != 0) {
            return e;
        }
    } else {
        r = 2;
    }
    return r;
}
