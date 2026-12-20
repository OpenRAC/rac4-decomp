#include "common.h"

extern void func_L01_00514BD8(u8 *, s32, u8 *);
extern void func_L00_00629EA0(u8 *, s32, s32);
extern s32 func_L00_005A00F8(void);
extern void func_0046BDD0(void *);
extern s32 func_0047B7F8(s32, s32, s32);
extern s32 func_0053F550(void *);
extern void func_00473A88(u8 *, s32, s32);
extern s32 D_0021DDB4, D_0021DDB8;
s32 D_0021E814 = 0, D_0021E824 = 0, D_0021E828 = 0;
extern u8 D_003B6F78[];
extern u8 *D_003660F8[];
typedef struct { u8 pad[0x4C]; s32 (*f4C)(u8 *); } Type1;

/* Process state transitions and check the active object table. */
void func_L01_005148C0(u8 *a0) {
    s32 i, id, type, seen;
    u8 *p, *q;
    if (func_L00_005A00F8() != 0 || D_0021DDB4 == 2 || D_0021E814 == 2) return;
    if (a0[0x20] != 0)
        func_L00_00629EA0(a0, 14, -1);
    switch (a0[0x20]) {
    case 0:
        if ((D_0021E824 == 0 && D_0021E828 == 1) || D_0021E824 == 1) {
            func_0046BDD0(a0);
            return;
        }
        a0[0x30] = 0xFF;
        *(f32 *)(a0 + 0x70) = *(f32 *)(*(u8 **)(a0 + 0x24) + 0x24) * 1.25f;
        func_00473A88(a0, 1, -1);
        break;
    case 1:
        if ((D_0021DDB8 & 3) == (((s32)a0 >> 8) & 3)) {
            for (i = 0, q = D_003660F8[0]; i < 10; i++, q = D_003660F8[i]) {
                if (q != 0 && *(u8 **)(q + 0x2EC) == a0)
                    func_00473A88(a0, 2, -1);
            }
        }
        break;
    case 2: {
        s32 c0, c1, c2;
        f32 zero;
        seen = 0;
        i = 0;
        p = D_003660F8[0];
        zero = 0.0f;
        c0 = 0x39; c1 = 0x68; c2 = 0x6A;
        for (; i < 10; i++, p = D_003660F8[i]) {
            if (p == 0 || *(f32 *)(p + 0x2E20) <= zero) continue;
            type = *(s32 *)(p + 0x25CC);
            if (type == c0 || type == c1 || type == c2 || type == 0x76 ||
                type == 0x7A || type == 0x7B || type == 0x7E || type == 0x7F ||
                type == 0x94 || type == 0x99) continue;
            if (func_0053F550(p) != 0 || *(u8 **)(p + 0x2EC) != a0) continue;
            seen = 1;
            func_0047B7F8((*(Type1 **)(p + 0x14))->f4C(p), 15, 0x856);
            id = (*(Type1 **)(p + 0x14))->f4C(p);
            if (*(s32 *)(D_003B6F78 + id * 0x1C) != 15) continue;
            if (*(s32 *)(*(u8 **)(p + 0x2F00) + 0x1A4) & 0x10) {
                func_L01_00514BD8(a0, i, p);
                func_00473A88(a0, 1, -1);
            }
        }
        if (!seen) func_00473A88(a0, 1, -1);
        break;
    }
    }
    ++*(u16 *)(a0 + 0x6A);
}