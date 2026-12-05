#include "common.h"

extern s32 D_002233A4;
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(u8 *);
extern void func_005C17B0(void *, void *, s32);
extern s32 func_L00_0076B4E8(void *, u8, s32);
extern s32 func_L00_0076C1F0(void *, s32, s32);

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    u8 pad24[0x19C];
    s32 f1C0;
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    Type4 **f8;
} Type5;

typedef struct {
    s32 f0;
    u8 pad4[0x4F4];
    u8 f4F8;
    u8 pad4F9[3];
    s32 f4FC;
    u8 f500;
    u8 pad501[7];
    s32 f508;
    u8 pad50C[4];
    Type5 f510[1];
} Type3;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x50];
    s32 *f58;
} Type6;

typedef struct {
    u8 pad0[0xBC];
    Type6 *fBC;
    u8 padC0[0x1A5];
    u8 f265;
    u8 pad266[0x146];
    s32 f3AC;
    u8 f3B0;
    u8 f3B1;
    u8 pad3B2[2];
    s32 f3B4;
    s32 f3B8[16];
    char f3F8[16][16];
    u8 pad4F8[5];
    u8 f4FD;
} Type2;

// Rebuilds the name list of arg0 from the state of the global object, then hands it to arg0->fBC.
void func_L00_00720060(Type2 *arg0) {
    char *sp[16];
    char buf[16][0x50];
    Type3 *s0;
    Type5 *s6;
    Type4 *obj2;
    s32 s1;
    s32 s4;
    s32 s5;
    s32 s7;
    s32 j;
    s32 r;

    s0 = *(Type3 **)(D_002233A4 + 0x3C);
    if (arg0->f3B0 == 1) {
        if (s0->f500 != 0) {
            return;
        }
        if (arg0->f265 == 0 && arg0->f3B1 == 0 && arg0->f4FD == 0) {
            func_L00_0076B4E8(s0, 0, 0);
            arg0->f3B1 = 1;
            arg0->f3AC = s0->f508;
            arg0->f3B0 = 0;
        }
    }
    if (s0->f500 != 0 || arg0->f3B1 == 0) {
        return;
    }
    if (s0->f508 == arg0->f3AC) {
        return;
    }
    s6 = 0;
    if (s0->f4F8 != 0 && s0->f4FC >= 0) {
        s6 = &s0->f510[s0->f4FC];
    }
    arg0->f3B1 = 0;
    if (s6 == 0) {
        return;
    }
    if (s0->f508 == arg0->f3AC) {
        return;
    }
    s5 = -1;
    arg0->f3AC = s0->f508;
    s4 = s6->f4;
    arg0->f3B4 = 0;
    s7 = 0;
    r = ((s32 (*)(Type6 *))arg0->fBC->f58[0xA8 / 4])(arg0->fBC);
    if (r != s5) {
        s5 = arg0->f3B8[r];
    }
    for (s1 = 0; s1 < s4 && arg0->f3B4 < 16; s1++) {
        obj2 = s6->f8[s1];
        if (obj2->f20 == s0->f0) {
            s32 n;

            arg0->f3B8[arg0->f3B4] = obj2->f1C0;
            r = func_L00_0076C1F0(s0, obj2->f1C, obj2->f1C);
            func_0011A9EC(arg0->f3F8[arg0->f3B4], (char *)(r + 0x20));
            n = arg0->f3B4;
            sp[n] = arg0->f3F8[n];
            if ((s5 ^ arg0->f3B8[n]) == 0) {
                s7 = n;
            }
            arg0->f3B4 = n + 1;
        }
    }
    for (j = 0; j < arg0->f3B4; j++) {
        func_005C17B0(buf[j], sp[j], func_0011AB04((u8 *)sp[j]));
        sp[j] = buf[j];
    }
    ((void (*)(Type6 *, s32, char **))arg0->fBC->f58[0x80 / 4])(arg0->fBC, arg0->f3B4, sp);
    ((void (*)(Type6 *, s32))arg0->fBC->f58[0xA4 / 4])(arg0->fBC, s7);
    if (arg0->f3B4 > 0) {
        if (arg0->fBC->f4 < 4) {
            ((void (*)(Type6 *, s32, s32))arg0->fBC->f58[0x20 / 4])(arg0->fBC, 4, 0);
        }
    } else if (arg0->fBC->f4 >= 4) {
        ((void (*)(Type6 *, s32, s32))arg0->fBC->f58[0x20 / 4])(arg0->fBC, 3, 0);
    }
}
