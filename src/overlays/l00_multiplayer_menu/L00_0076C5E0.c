#include "common.h"

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_01ED5428(void *, s32, s32);
extern s32 func_L00_00774650(void *, s32);
extern void func_0015CF98(void);
extern u16 D_002217E0[];
extern void *D_002233A4;
extern u8 D_172160[];

/* Starts a request on arg0 and polls it until it completes, returning the result code. */
u8 *func_L00_0076C5E0(u8 *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x28];
    u8 *c;
    u8 *g;
    u8 *ret;
    s32 ok;
    s32 v;
    s32 one;

    v = *(s32 *)arg0;
    c = D_002233A4;
    if (v == -1) {
        return 0;
    }
    *(u16 *)sp = D_002217E0[0];
    *(s32 *)(sp + 0x18) = v;
    *(s32 *)(sp + 0x1C) = arg1;
    *(s32 *)(sp + 0x20) = arg2;
    arg0[0x3A8] = 1;
    c[0] = 1;
    *(s32 *)(c + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED5428(sp, (s32)func_0015CF98, 0));
    g = D_172160;

    ok = 1;
    ret = arg0 + 0x3AC;
    one = 1;
    while (arg0[0x3A8] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            *(s32 *)(c + 0x10) = 0x25;
            if (*(s32 *)(c + 0x14) == 0) {
                *(s32 *)(c + 0x14) = 0x25;
            }
            ok = 0;
            break;
        }
        c[0x1C] = one;
        func_0015A050();
        c[0x1C] = 0;
        if (func_L00_00774650(c, 1) == 0) {
            ok = 0;
            break;
        }
    }
    c[0] = 0;
    arg0[0x3A8] = 0;
    if (ok != 0 && *(s32 *)(arg0 + 0x3CC) != 0) {
        *(s32 *)(c + 0x10) = 0x25;
        if (*(s32 *)(c + 0x14) == 0) {
            *(s32 *)(c + 0x14) = 0x25;
        }
        ok = 0;
    }
    return ok ? ret : 0;
}
