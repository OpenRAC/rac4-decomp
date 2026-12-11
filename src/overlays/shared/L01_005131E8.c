#include "common.h"

extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_005E4118(void *);
extern void func_L01_00513430(void *);
extern void *func_L01_00588BC0(s32 arg0);
extern s32 *D_297680[];
extern s32 D_0021DE10;
extern u8 *D_00222D14;

/* Starts or continues an entry's slot: fills the slot record from the object and sets the entry's flags. */
s32 func_L01_005131E8(u8 *s1) {
    u8 *s0;
    s32 flag;
    s32 st;
    s32 slot;

    s1[0x30] = 0xFF;
    s0 = *(u8 **)(s1 + 0xAC);
    if ((s1[0xBE] ^ 1) & 1) {
        s1[0xBE] |= 1;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) return 1;
    st = D_0021DE10;
    if (s1[0x20] != 0) goto L3C4;

    if (*(s32 *)(s0 + 0x114) == -1 && *(s32 *)(s0 + 0x118) == *(s32 *)(s0 + 0x114)) {
        func_L00_005DD4A0(s1);
        return 1;
    }
    {
        s32 idx = *(s32 *)(s0 + 0xE8);
        s32 n;
        s32 cur;
        u8 *q;
        u8 *p;

        if (idx == -1) goto L328;
        n = *D_297680[idx];
        if (n == 0) goto L328;
        cur = *(s32 *)(s0 + 0x13C);
        if (!(cur < n)) goto L328;
        if (cur < 0) goto L328;
        s1[0x20] = 1;
        *(s32 *)(s0 + 0xEC) = -1;
        slot = *(s32 *)(s0 + 0x118);
        if (slot >= 0) goto L338;
        q = func_L01_00588BC0(*(s32 *)(s0 + 0x114));
        *(void **)(s0 + 0x11C) = q;
        if (q == 0) {
            q = func_L00_005DD000(*(s32 *)(s0 + 0x114), 0x80);
            *(void **)(s0 + 0x11C) = q;
            if (q == 0) goto L328;
        }
        (*(u8 **)(s0 + 0x11C))[0x30] = s1[0x30];
        *(u16 *)(*(u8 **)(s0 + 0x11C) + 0x32) = *(u16 *)(s1 + 0x32);
        (*(u8 **)(s0 + 0x11C))[0x31] = 1;
        *(u64 *)(*(u8 **)(s0 + 0x11C) + 0x38) = *(u64 *)(s1 + 0x38);
        p = *(u8 **)(s0 + 0x11C);
        if (*(s32 *)(p + 0x24) == 0) goto L328;
        func_L00_005E4118(p);
        goto L378;
    }

L328:
    func_L00_005DD4A0(s1);
    return 1;

L338:
    {
        u8 *m = D_00222D14 + (slot << 8);
        u8 *m2;
        *(u8 **)(s0 + 0x11C) = m;
        m[0x30] = s1[0x30];
        m2 = *(u8 **)(s0 + 0x11C);
        *(s16 *)(m2 + 0x32) = (*(s16 *)(m2 + 0x32) < 0xFF) ? 0xFF : *(s16 *)(m2 + 0x32);
        *(s32 *)(s0 + 0x114) = *(s16 *)(*(u8 **)(s0 + 0x11C) + 0xBC);
    }

L378:
    {
        u32 cid = *(u16 *)(*(u8 **)(s0 + 0x11C) + 0xBC);
        if (cid - 0x269B < 2) {
            *(s16 *)(s0 + 0x110) = 0;
        } else {
            s32 scid = (s16)cid;
            if (scid == 0x26A0 || scid == 0x212B || scid == 0x212C) {
                *(s16 *)(s0 + 0x110) = 0;
            }
        }
    }
    func_L01_00513430(s1);
    st = D_0021DE10;

L3C4:
    if (st != 0xE && st != 0x22) return 0;
    s1[0x31] = 0;
    *(u16 *)(s1 + 0x34) |= 3;
    *(u16 *)(*(u8 **)(s0 + 0x11C) + 0x34) |= 2;
    *(u16 *)(*(u8 **)(s0 + 0x11C) + 0x34) |= 1;
    (*(u8 **)(s0 + 0x11C))[0x31] = 0;
    return 1;
}
