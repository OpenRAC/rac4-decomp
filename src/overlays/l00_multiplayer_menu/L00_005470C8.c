/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern void func_L00_00538128(void *p);
extern int func_L00_005382C8(int a1, int a2);
extern void func_L00_00538F08(s64 *dst, s64 *a, s32 na, s64 *b, s32 nb);
extern void func_L00_00547868(u64 *r, u64 *a, s32 n, u64 *t);
extern void func_L00_00547CF0(u64 *r, u64 *a, u64 *m, s32 n, u64 n0);

/* Rebuild the entry pair at arg4 from the word arrays arg1 and arg2; returns 1 when rebuilt. */
s32 func_L00_005470C8(void *arg0, void *arg1, void *arg2, void *arg3, s32 *arg4) {
    s32 sp0;
    s32 n;
    s32 s1;
    s32 c;
    s32 var;
    s32 *e0;
    s32 *e2;

    sp0 = 0;
    n = ((s32 *)arg3)[2];
    s1 = n * 2;
    c = arg4[0];
    e0 = (s32 *)((u8 *)arg4 + (c * 0x14 + 4));
    c++;
    e2 = (s32 *)((u8 *)arg4 + (c * 0x14 + 4));
    c++;
    arg4[0] = c;
    if ((s1 <= e0[2] ? (int)e0 : func_L00_005382C8((int)e0, s1)) == 0) {
        goto end;
    }
    if ((n * 2 <= ((s32 *)arg0)[2] ? (int)arg0 : func_L00_005382C8((int)arg0, n * 2)) == 0) {
        goto end;
    }
    if (arg1 == arg2) {
        if ((n * 2 <= e2[2] ? (int)e2 : func_L00_005382C8((int)e2, n * 2)) == 0) {
            goto end;
        }
        func_L00_00547868(*(u64 **)e0, *(u64 **)arg1, ((s32 *)arg1)[1], *(u64 **)e2);
    } else {
        func_L00_00538F08(*(s64 **)e0, *(s64 **)arg1, ((s32 *)arg1)[1], *(s64 **)arg2, ((s32 *)arg2)[1]);
    }
    for (var = ((s32 *)arg1)[1] + ((s32 *)arg2)[1]; var < n * 2; var++) {
        (*(u64 **)e0)[var] = 0;
    }
    e0[1] = s1;
    e0[3] = 0;
    sp0 = 1;
    func_L00_00547CF0(*(u64 **)arg0, *(u64 **)e0, *(u64 **)((u8 *)arg3 + 0x20), n, *(u64 *)((u8 *)arg3 + 0x48));
    ((s32 *)arg0)[3] = 0;
    ((s32 *)arg0)[1] = n;
    func_L00_00538128(arg0);
end:
    arg4[0] -= 2;
    return sp0;
}
