/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    void *f10;
    s16 f14;
    u8 pad16[2];
    void *f18;
    s16 f1C;
    s16 f1E;
    u8 f20;
    u8 pad21;
    s16 f22;
    u8 f24;
    u8 pad25[3];
    void *f28;
    u8 pad2C[4];
    void *f30;
    s16 f34;
    s16 f36;
    u8 f38;
    u8 pad39;
    s16 f3A;
    u8 f3C;
    u8 pad3D[3];
    void *f40;
    u8 pad44[4];
    void *f48;
    s16 f4C;
    s16 f4E;
    u8 f50;
    u8 pad51;
    s16 f52;
    u8 f54;
    u8 pad55[3];
    void *f58;
    u8 pad5C[4];
    void *f60;
    s16 f64;
    s16 f66;
    u8 f68;
    u8 pad69;
    s16 f6A;
    u8 f6C;
    u8 pad6D[3];
} NellyState;

typedef struct {
    u8 pad0[0x3C];
    u16 f3C;
    u8 pad3E[0x60 - 0x3E];
    s64 f60;
    u8 pad68[8];
} Sp0_1629A0;

typedef struct {
    u8 data[0x800];
} Buf800;

extern NellyState D_0021D8B0;
extern u8 D_0021D610[];
extern u8 D_0021DC28;
extern u8 D_0021D390[];
extern u8 D_0021D890[3][10];
extern Buf800 D_0021BB90[3];
extern u8 D_0021DC18[];

void *func_0011A518(void *, s32, s32);
s32 func_001510E8(Sp0_1629A0 *);
void func_0011EAA0(const char *, s32, const char *);
void func_00147AB8(s32);
void func_001514F0(s32 *, s32 *, s32 *);
void func_0014ECA8(NellyState *);
void func_0014D210(s32);
void func_001630A0(s32);

NellyState *func_001629A0(void) {
    NellyState *s0 = &D_0021D8B0;
    Sp0_1629A0 sp0;
    s32 s1;
    s32 i;

    if (s0 != NULL) {
        func_0011A518(s0, 0, 0x70);
        s0->f0 = 0;
        s0->f4 = 0;
        s0->f8 = 0;
        s0->fC = 0;
        func_001510E8(&sp0);
        s1 = (s32)(sp0.f60 >> 3);
        if ((sp0.f60 & 7) != 0) {
            s1++;
        }
        s0->f10 = D_0021D610;
        if (s0->f10 == NULL) {
            func_0011EAA0("network/nellymoser_wrapper.cpp", 0x1DB, "pNMS->IOBlockEncode.pPCMBuffer");
        }
        func_0011A518(s0->f10, 0, sp0.f3C * 2);
        s0->f14 = sp0.f3C;
        s0->f18 = &D_0021DC28;
        if (s0->f18 == NULL) {
            func_0011EAA0("network/nellymoser_wrapper.cpp", 0x1E1, "pNMS->IOBlockEncode.pNellyBuffer");
        }
        s1 += 2;
        func_0011A518(s0->f18, 0, s1);
        s0->f1C = s1;
        s0->f1E = 0;
        s0->f20 = 0;
        s0->f22 = 0;
        s0->f24 = 0;
        s0->f28 = D_0021D390;
        if (s0->f28 == NULL) {
            func_0011EAA0("network/nellymoser_wrapper.cpp", 0x1EF, "pNMS->IOBlockDecode[0].pPCMBuffer");
        }
        func_0011A518(s0->f28, 0, sp0.f3C * 2);
        s0->f30 = D_0021D890[0];
        if (s0->f30 == NULL) {
            func_0011EAA0("network/nellymoser_wrapper.cpp", 0x1F5, "pNMS->IOBlockDecode[0].pNellyBuffer");
        }
        func_0011A518(s0->f30, 0, s1);
        s0->f34 = s1;
        s0->f40 = s0->f28;
        s0->f36 = 0;
        s0->f38 = 0;
        s0->f3A = 0;
        s0->f3C = 0;
        s0->f48 = D_0021D890[1];
        if (s0->f48 == NULL) {
            func_0011EAA0("network/nellymoser_wrapper.cpp", 0x207, "pNMS->IOBlockDecode[1].pNellyBuffer");
        }
        func_0011A518(s0->f48, 0, s1);
        s0->f4C = s1;
        s0->f58 = s0->f28;
        s0->f4E = 0;
        s0->f50 = 0;
        s0->f52 = 0;
        s0->f54 = 0;
        s0->f60 = D_0021D890[2];
        if (s0->f60 == NULL) {
            func_0011EAA0("network/nellymoser_wrapper.cpp", 0x217, "pNMS->IOBlockDecode[2].pNellyBuffer");
        }
        func_0011A518(s0->f60, 0, s1);
        s0->f64 = s1;
        s0->f66 = 0;
        s0->f68 = 0;
        s0->f6A = 0;
        s0->f6C = 0;
        func_00147AB8(4);
        func_001514F0(&s0->f4, &s0->f8, &s0->fC);
        func_0014ECA8(s0);
        for (i = 0; i < 3; i++) {
            func_0011A518(&D_0021BB90[i], 0, 0x800);
            D_0021DC18[i] = 0;
        }
        func_0014D210(s0->f0);
        func_001630A0(s0->f0);
    }
    return s0;
}
