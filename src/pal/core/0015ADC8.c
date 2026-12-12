#include "common.h"

extern void func_0015A0A8(void *);
extern void func_0015AC60();
extern void func_0015ADA0(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_0015B578(s32 arg0, void *arg1);
extern s32 func_0015B970(s32 value);
extern void func_0015BC70(void *arg0, s32 arg1);
extern void func_0015C730(void);
extern void func_0015F298(void);
extern s32 func_00161128(void);
extern u8 func_00161270(void);
extern s32 func_00161280(void);
extern u8 func_00161320(void);
extern u8 func_00161340(void);
extern void func_00161E70(void);
extern void func_00162720(void);
extern void func_00162740(void);
extern s32 func_01E9E798(void);
extern s32 func_01E9E7E8(s32 arg0);
extern s32 func_01ED5D30(s8 *arg0);
extern s32 func_01ED6098(void);
extern s32 func_01ED6120(void);
extern s32 func_01ED6218__pal(void);
extern s32 func_01ED7948(u8 *obj, s32 arg1, s32 arg2);
extern void func_0015CAF8();
extern s32 D_0010F1E0[];
extern s32 D_001170D0[];
extern s32 D_0021E298;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_0021E074__pal;
extern u8 D_0021DFA4;

struct Ent {
    s32 key;
    s32 val;
};

struct Info {
    s32 size;
    struct Ent e[4];
    s32 last;
};

struct S {
    s32 f0;
    u8 p0[4];
    s32 f8;
    s32 fC;
    u8 p1[0xC];
    s32 f1C;
    u8 p2[0x140];
    u8 f160[0xB8];
    s32 f218;
    s32 f21C;
    u8 p3[5];
    u8 f225;
    u8 p4[0x2A];
    u8 f250;
    u8 p5[3];
    s32 f254;
    s32 f258;
    s32 f25C;
    u8 p6[5];
    u8 f265;
    u8 p7[0x5E];
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    u8 f2D4;
    u8 p8;
    u8 f2D6;
    u8 p9[0x1A9];
    u8 f480;
    u8 p10[3];
    s32 f484;
    u8 f488;
    u8 p11[3];
    s32 f48C;
    u8 p12[0x1B0];
    s32 f640;
    u8 p13[0x5C];
    s32 f6A0[8];
    u8 p14[8];
    u8 f6C8;
    u8 f6C9[0x12B];
    s32 f7F4;
    u8 p15[0xE88];
    u8 f1680;
};
extern struct S D_00172160;

s32 D_0021E024__pal = 0;
s32 D_0021E034__pal = 0;

/* Per-frame update of the state at D_00172160: slot bookkeeping, the 0x640 and 0x218 timers, and the 0x225 flush. Always returns 0. */
s32 func_0015ADC8(void) {
    struct Info info;
    s32 i;
    s32 s2;
    s32 v1;
    s32 a1;
    s32 cnt;
    s32 last;

    if (D_00172160.f0 < 5) {
        return 0;
    }
    {
        if (D_00172160.f1680 != 0) {
            func_0015ADA0();
            return 0;
        } else {
            if (D_0021E074__pal != 0) {
                func_0015F298();
            }
            if (D_0021E024__pal != 0) {
                D_0021E024__pal = 0;
            }
            s2 = D_00172160.f218;
            if (D_00172160.f2D4 != 0) {
                func_0015AC60();
                if (D_00172160.f2D6 != 0) {
                    func_0015B548(func_01ED6120());
                    func_0015B558();
                } else {
                    if (func_00161340() != 0) {
                        func_0015B548(func_01ED6218__pal());
                    } else {
                        func_0015B548(func_01ED6098());
                    }
                    func_0015B558();
                }
                if ((func_00161270() != 0) && (func_00161128() != -1)) {
                    if ((D_00172160.f218 >= (D_00172160.f484 + 0x3A98)) || (D_00172160.f480 != 0)) {
                        func_0015B578(D_00172160.f218, D_00172160.f160);
                    }
                    if ((func_00161320() != 0) && (D_00172160.f0 >= 7) && ((D_00172160.f218 >= (D_00172160.f48C + 0x3A98)) || (D_00172160.f488 != 0))) {
                        func_0015B970(D_00172160.f218);
                    }
                } else {
                    if (D_00172160.f480 != 0) {
                        func_0015BC70(D_00172160.f160, 0);
                        D_00172160.f480 = 0;
                    }
                    func_0015C730();
                }
                if (func_00161340() != 0) {
                    func_00162720();
                    func_00161280();
                    D_00172160.f2C4 = 0;
                    info.size = 0x28;
                    func_01E9E7E8((s32)&info);
                    for (i = 0; i < 4; i++) {
                        v1 = info.e[i].val;
                        a1 = info.e[i].key;
                        if (v1 != 0) {
                            if (D_00172160.f8 == a1) {
                                D_00172160.f2C4 = v1;
                                D_00172160.f2CC = v1;
                            } else if (D_00172160.fC == a1) {
                                D_00172160.f2C4 = v1;
                                D_00172160.f2C8 = v1;
                            }
                            D_00172160.f2D0 = D_00172160.f2D0 + 1;
                        }
                    }
                    last = info.last;
                    if (last != 0) {
                        D_00172160.f2C4 = last;
                    }
                    if (D_00172160.f2C4 == 0) {
                        D_00172160.f2D0 = 0;
                    }
                    func_00162740();
                }
            } else {
                func_0015AC60();
                func_00162720();
                if ((D_0021EE54 != 0) || (D_0021EE58 != 0)) {
                    if ((D_00172160.f25C == 0) && ((D_0021E298 <= 0) || ((u32)(D_0021E298 - 0x29) < 0x28) || (D_0021E298 == 0x1A0A) || (D_0021E298 == 0x25EC))) {
                        func_01E9E798();
                    }
                }
                func_00162740();
            }
            if ((D_00172160.f258 == 0) && (D_00172160.f218 <= D_00172160.f21C)) {
                if (D_00172160.f640 < 0xF0) {
                    D_00172160.f640 = D_00172160.f640 + 1;
                }
            } else {
                D_00172160.f640 = D_00172160.f640 - 1;
                if (D_00172160.f640 < 0) {
                    D_00172160.f640 = 0;
                }
            }
            D_00172160.f21C = D_00172160.f218;
            if ((D_00172160.f258 != 0) || (D_00172160.f640 >= 0x79)) {
                cnt = D_0021E034__pal + 1;
                D_0021E034__pal = cnt;
                D_00172160.f218 = s2 + 20;
            }
            if (D_00172160.f8 != 0) {
                if (D_00172160.f0 >= 0xA) {
                    if ((D_00172160.f258 == 0) && (D_00172160.f1C >= 2) && (D_00172160.f250 == 0) &&
                        ((D_00172160.f218 - D_00172160.f6A0[*((u8 *)&D_00172160 + D_00172160.f254 + 0x6C9)]) >= 0x4B1)) {
                        D_00172160.f6C8 = 1;
                    } else {
                        D_00172160.f6C8 = 0;
                    }
                    if ((D_00172160.f258 == 0) && (D_00172160.f1C >= 2) && (D_0021E298 != 0) &&
                        (D_00172160.f7F4 < (D_00172160.f218 - 0x3E8))) {
                        if (D_0021DFA4 == 0) {
                            *(u8 *)&info = 0;
                            func_01ED5D30((s8 *)&info + 0x15);
                            if (func_01ED7948((u8 *)&info, (s32)func_0015CAF8, 0) == 0) {
                                D_0021DFA4 = 1;
                            }
                        } else {
                            goto blk79;
                        }
                    } else {
blk79:
                        if ((D_00172160.f218 - 0x3E8) < D_00172160.f7F4) {
                            D_0021DFA4 = 0;
                        }
                    }
                }
            }
            if (D_00172160.f265 != 0) {
                func_00161E70();
            }
            if (D_00172160.f225 != 0) {
                func_0015A0A8(D_0010F1E0);
                func_0015A0A8(D_001170D0);
                D_00172160.f225 = 0;
            }
        }
    }
    return 0;
}
