/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EACBF0(u8 *arg0, u32 arg1, u32 *arg2, u8 arg3, u16 arg4, u32 arg5);
extern s32 func_01EACCF8(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6, void *arg7, u32 arg_sp0);
extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBE908(s32, s32 *, u32, s32, s32);

/* Sends a request, then collects the kind-3 entries at +0x184 into the table at +0x194 and sends them. */
s32 func_01EBC970(u8 *arg0, u16 arg1, u16 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6)
{
    IovList l;
    u8 buf[0x90];
    u16 spF0;
    u32 spF4;
    u8 *q;
    u8 temp;
    s32 hi;
    s32 r;
    s32 cnt;
    u32 i;
    u32 n;
    u32 len;
    u8 *ent;
    s32 v;

    q = buf;
    spF4 = 0;
    spF0 = arg1;
    if (arg6 == 1) {
        hi = 0xB;
        temp = 7;
    } else {
        hi = 0xD;
        temp = 9;
    }
    if (arg3 != 0) {
        temp = hi;
    }
    q += 2;
    if (temp == 7 || temp == 9) {
        r = func_01EACBF0(q, 0x85, &spF4, temp, arg2, arg1);
    } else {
        r = func_01EACCF8(q, 0x85, &spF4, temp, arg5, (u8)arg4, (void *)arg3, &spF0, 1);
    }
    if (r != 0) {
        return r;
    }
    func_01EA9828(buf, func_01EB8E98(0xE, (u16)(spF4 + 2)));
    cnt = 0;
    len = spF4;
    l.count = 0;
    l.v[l.count].p = buf;
    l.total = 0;
    l.v[l.count].n = len + 2;
    l.total += len + 2;
    l.count++;
    n = *(u16 *)(arg0 + 0x19C);
    ent = *(u8 **)(arg0 + 0x184);
    for (i = r; i < n; i++, ent += 0x50) {
        if (*(s32 *)ent == 3 && ((v = *(s32 *)(ent + 4)) != 0 && *(s32 *)(ent + 0xC) != 0 || (v = *(s32 *)(ent + 8)) != 0 && *(s32 *)(ent + 0x10) != 0)) {
            (*(s32 **)(arg0 + 0x194))[cnt++] = v;
        }
    }
    if (cnt != 0) {
        r = func_01EBE908(*(s32 *)arg0, *(s32 **)(arg0 + 0x194), cnt, 0xF000, (s32)&l);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
