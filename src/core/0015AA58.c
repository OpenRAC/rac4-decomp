#include "common.h"

/* Front-end state machine: primes the state block D_00172160 and polls the state helpers until it leaves state 9. */
extern char *func_0011AFC8(char *arg0, char *arg1, s32 arg2);
extern void func_0015A028(void);
extern void func_0015A050(void);
extern void func_0015B498();
extern s32 func_0015DA28(void);
extern s32 func_01E9E0C0(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_01E9E3E0(void *arg0);
extern s32 func_01E9E798(void);
extern s32 func_01E9E918(s32 arg0, s32 arg1);
extern s32 func_01E9EB08(void *arg0, void *arg1);
extern void func_0015B2C8(void);
extern void func_0015C2D8(void);
extern void func_0015C6B0(void);
extern u8 D_00172160[];
extern s32 D_0021DE10;
u8 D_0021DFA4 = 0;

s32 func_0015AA58(void) {
    s32 sp[20];
    u8 sp50[0x10];
    s32 *p;
    u8 *d;
    u8 *d2;
    u8 *d3;
    s32 mode;
    s32 var_v1;
    s32 temp_v0;
    s32 a1;
    s32 a2;

    if (*(s32 *)D_00172160 >= 0xA) {
        return 0;
    }
    D_00172160[0x6C8] = 0;
    p = (s32 *)(D_00172160 + 0x7CC);
    D_00172160[0x7F8] = 0;
    var_v1 = 9;
    do {
        *(s32 *)((u8 *)p - 0x12C) = 0;
        var_v1 -= 1;
        *p = 0;
        p++;
    } while (var_v1 >= 0);
    D_0021DFA4 = 0;
    d = D_00172160;
    *(s32 *)(d + 0x7F4) = 0;
    mode = *(s32 *)(d + 0x258);
    if (mode == 1) {
        *(s32 *)D_00172160 = 10;
        if (D_0021DE10 == 0) {
            d[0x265] = mode;
        }
        *(s32 *)(d + 0x10) = 0;
        func_0015B498();
        return 0;
    }
    func_01E9E918(*(s32 *)(d + 8), 0);
    *(s32 *)D_00172160 = 9;
    if (func_01E9E3E0(sp) != 0) {
        return 1;
    }
    sp[1] = *(s32 *)(d + 8);
    func_0011AFC8((char *)sp + 8, d + 0xFE, 0xC);
    sp[5] = 3;
    sp[7] = 2;
    sp[8] = (s32)func_0015B2C8;
    sp[10] = (s32)func_0015C2D8;
    sp[12] = (s32)func_0015C6B0;
    sp[6] = 0;
    if (func_01E9EB08(sp, sp50) != 0) {
        return 1;
    }
    func_0015A028();
    do {
        func_0015A050();
        temp_v0 = func_01E9E798();
        if (temp_v0 != 0 && temp_v0 != 0xC) {
            func_0015DA28();
            return 1;
        }
        var_v1 = *(s32 *)D_00172160;
    } while (var_v1 == 9);
    d2 = D_00172160;
    if (var_v1 != 0xA) {
        return 1;
    }
    func_0015B498();
    if (d2[0x262] != 0) {
        a1 = 0;
        a2 = 0;
    } else if (d2[0x260] != 0) {
        a1 = 0x5A;
        a2 = 0x5A;
    } else {
        a1 = 0;
        a2 = 0x1E;
    }
    d3 = D_00172160;
    return func_01E9E0C0(*(s32 *)(d3 + 8), a1, a2) != 0;
}
