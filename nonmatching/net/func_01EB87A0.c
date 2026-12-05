/* Not matching yet: BYTES 8/356 (tools/try_func.py func_01EB87A0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
extern void func_0011A518(void *, s32, s32);
extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern void func_01EB9880(void *, s32 *, u16 *);
extern s32 func_01EBAEE0(void *, s32, s32, u16, IovList *);

s32 func_01EB87A0(u8 *arg0, s32 arg1) {
    struct { u16 f0; u8 f2; } msg;
    IovList l;
    u16 sp60;
    s32 sp64;
    u8 idx;
    u8 *tmp;
    s32 r;
    s32 v;
    u32 i;

    idx = arg1;
    sp60 = 0xFFFE;
    sp64 = 0;
    r = 2;
    if (arg0 == NULL) {
        return r;
    }
    if (idx >= *(u32 *)(arg0 + 0x1D8)) {
        return r;
    }
    r = 3;
    if (*(u8 **)(arg0 + 0x188) == NULL) {
        return r;
    }
    tmp = *(u8 **)(arg0 + 0x188) + idx * 0x18;
    func_01EB9880(arg0, &sp64, &sp60);
    if (sp60 < *(u16 *)(arg0 + 0x19C)) {
        if (*(u8 *)(arg0 + 0x18C) == idx) {
            *(u8 *)(arg0 + 0x18C) = 0xFF;
        }
        msg.f0 = func_01EB8E98(8, 4);
        msg.f2 = idx;
        l.count = 0;
        l.total = 0;
        l.v[l.count].p = &msg;
        l.v[l.count].n = 4;
        l.total += 4;
        l.count++;
        r = func_01EBAEE0(arg0, 0, 0, 0xF000, &l);
        if (r != 0 && r != 0xD2F3) {
            return r;
        }
    }
    {
        u16 cnt = *(u16 *)(arg0 + 0x19C);
        s32 *p;
        i = 0;
        if (cnt != 0) {
            p = *(s32 **)tmp;
            do {
                i++;
                *p = 0;
                p += 1;
            } while (i < cnt);
        }
    }
    func_0011A518(tmp + 4, 0, 0xC);
    *(s32 *)(tmp + 0x10) = 0;
    v = *(s32 *)(arg0 + 0x1DC);
    r = 0;
    *(s32 *)(tmp + 0x14) = v;
    return r;
}
