/* Not matching yet: BYTES 8/404 (tools/try_func.py func_01EB8608 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"
extern void func_0011A518(void *, s32, s32);
extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern void func_01EB9880(void *, s32 *, u16 *);
extern s32 func_01EBAEE0(void *c, void *arg1, u32 n, u16 d, void *e5);
typedef struct {
    void *p;
    s32 n;
} Type1;
typedef struct {
    Type1 v[8];
    s32 total;
    s32 count;
} Type2;
typedef struct {
    u32 *f0;
    u8 f4[0xC];
    void *f10;
    u32 f14;
} Type3;

static __inline__ s32 more(u32 i, u32 n) {
    if (i < n)
        return 1;
    return 0;
}
static __inline__ u32 count(u8 *o) {
    if (o)
        return *(u16 *)(o + 0x19C);
    return 0;
}

// Choose the next object for slot arg1, resetting its table and notifying peers.
s32 func_01EB8608(u8 *arg0, s32 arg1) {
    struct { u16 f0; u8 f2; u8 f3; } msg;
    Type2 l;
    u16 sp60;
    s32 sp64;
    u8 idx;
    Type3 *slot;
    u32 i;
    u32 n;
    u32 *table;
    s32 ret;

    idx = arg1;
    sp60 = 0xFFFE;
    sp64 = 0;
    if (arg0 == NULL) {
        return 2;
    }
    if (idx >= *(u32 *)(arg0 + 0x1D8)) {
        return 2;
    }
    if (*(Type3 **)(arg0 + 0x188) == NULL) {
        return 3;
    }
    func_01EB9880(arg0, &sp64, &sp60);
    if (sp60 < *(u16 *)(arg0 + 0x19C) && (u32)(sp64 - 8) < 2) {
        slot = *(Type3 **)(arg0 + 0x188) + idx;
        n = *(u16 *)(arg0 + 0x19C);
        for (i = 0; more(i, n); i++) {
            slot->f0[i] = 0;
        }
        for (i = 0; i < 3; i++) {
            ((u32 *)slot->f4)[i] = 0;
        }
        slot->f10 = (void *)1;
        slot->f0[sp60] = (u32)(*(u8 **)(arg0 + 0x184) + sp60 * 0x50);
        msg.f0 = func_01EB8E98(6, 4);
        msg.f2 = idx;
        l.count = 0;
        l.total = 0;
        l.v[l.count].p = &msg;
        l.v[l.count].n = 4;
        l.total += 4;
        l.count++;
        ret = func_01EBAEE0(arg0, 0, 0, 0xF000, &l);
        if (ret != 0 && ret != 0xD2F3) {
            return ret;
        }
    } else {
        *(u8 *)(arg0 + 0x18C) = idx;
    }
    return 0;
}
