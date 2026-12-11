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

// Notify peers if active, then clear and reset slot arg1 in arg0's table.
s32 func_01EB87A0(u8 *arg0, s32 arg1) {
    struct { u16 f0; u8 f2; u8 f3; } msg;
    Type2 l;
    u16 sp60;
    s32 sp64;
    u8 idx;
    Type3 *slot;
    u32 i;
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
    slot = *(Type3 **)(arg0 + 0x188) + idx;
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
        ret = func_01EBAEE0(arg0, 0, 0, 0xF000, &l);
        if (ret != 0 && ret != 0xD2F3) {
            return ret;
        }
    }
    for (i = 0; i < *(u16 *)(arg0 + 0x19C); i++) {
        slot->f0[i] = 0;
    }
    func_0011A518(slot->f4, 0, 0xC);
    slot->f10 = NULL;
    slot->f14 = *(u32 *)(arg0 + 0x1DC);
    return 0;
}
