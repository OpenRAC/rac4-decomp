/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *p;
    s32 n;
} Iov;

typedef struct {
    Iov v[8];
    s32 total;
    s32 count;
} IovList;

extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBAEE0(void *c, void **arg1, u32 n, u16 d, s32 e5);

/* Records arg1 at 0x1B8 of arg0 and sends a 4-byte type-2 message carrying it; 2 if arg0 is null. */
s32 func_01EB83D8(u8 *arg0, s32 arg1) {
    IovList l;
    struct { u16 f0; u8 f2; u8 f3; } msg;
    s32 r;

    msg.f0 = func_01EB8E98(2, 4);
    msg.f2 = arg1;
    if (arg0 == 0) {
        return 2;
    }
    *(s32 *)(arg0 + 0x1B8) = arg1;
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = &msg;
    l.v[l.count].n = 4;
    l.total += 4;
    l.count++;
    r = func_01EBAEE0(arg0, 0, 0, 0xF000, (s32)&l);
    if (r != 0 && r != 0xD2F3) {
        return r;
    }
    return 0;
}
