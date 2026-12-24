#include "common.h"

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
} BossPvar;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x48];
    u8 f69;
    u8 pad6A[0x42];
    void *fAC;
} Moby4EC;

typedef struct {
    Moby4EC *f0;
    s32 f4[10];
} Pvar4EC;

typedef struct {
    u8 pad0[0x2E20];
    f32 f2E20;
    u8 pad2E24[0x100];
    f32 f2F24;
} Player4EC;

typedef struct {
    u8 pad0[0x1C38];
    s16 f1C38;
    u8 pad1C3A[0xA];
    s16 f1C44;
    u8 pad1C46[0xA];
    s16 f1C50;
    u8 pad1C52[0xA];
    s16 f1C5C;
    u8 pad1C5E[0xA];
    s16 f1C68;
    u8 pad1C6A[0x16];
    s16 f1C80;
    u8 pad1C82[0xA];
    s16 f1C8C;
    u8 pad1C8E[0xA];
    s16 f1C98;
    u8 pad1C9A[0xA];
    s16 f1CA4;
    u8 pad1CA6[0xA];
    s16 f1CB0;
    u8 pad1CB2[0xA];
    s16 f1CBC;
    u8 pad1CBE[0xA];
    s16 f1CC8;
    u8 pad1CCA[0x1CE4A];
    u32 f1EB14;
} Data1F1400;

extern Data1F1400 D_001F1400;
extern u32 D_0021DA70;
extern Player4EC *D_00362C38[10];
extern s32 D_0021DDB8;

extern Moby4EC *func_L00_005DB7B0(void);
extern void func_00473A88(Moby4EC *, s32, s32);
extern void func_L00_005C98F0(s32, s32, s32, s32);
extern s32 func_0045D950(s32, s32, s32);

void func_L15_004EC6A0(Moby4EC *a0) {
    Pvar4EC *s7 = (Pvar4EC *)a0->fAC;
    Moby4EC *boss;
    BossPvar *s1;
    s32 i;

    if (s7->f0 == NULL) {
        s7->f0 = func_L00_005DB7B0();
        return;
    }

    if (a0->f20 == 0) {
        D_001F1400.f1CB0 = 0;
        D_001F1400.f1CBC = 0;
        D_001F1400.f1CC8 = 0;
        D_001F1400.f1C68 = 0;
        D_001F1400.f1C38 = 0;
        D_001F1400.f1C44 = 0;
        D_001F1400.f1C8C = 0;
        D_001F1400.f1C98 = 0;
        D_001F1400.f1CA4 = 0;
        D_001F1400.f1C50 = 0;
        D_001F1400.f1C5C = 0;
        D_001F1400.f1C80 = 0;
        func_00473A88(a0, 1, -1);
    }

    boss = s7->f0;
    s1 = (BossPvar *)boss->fAC;
    if (boss->f69 == 2) {
        func_L00_005C98F0(0x28E9, 0x261, 0x8CA0, 2);
        func_L00_005C98F0(0x28EA, 0x262, 0x8EF8, 2);
        func_L00_005C98F0(0x28EB, 0x263, 0x9150, 2);
    }

    switch (s7->f0->f20) {
        case 2:
            if (func_0045D950(0x28EC, 0x264, 2) != 0) {
                func_0045D950(0x28ED, 0x265, 2);
                func_0045D950(0x28EE, 0x266, 2);
            } else if (D_0021DA70 - D_001F1400.f1EB14 >= 0x1771U) {
                func_L00_005C98F0(0x28E6, 0x25E, 0x8CA0, 2);
            }
            break;
        case 8:
        case 9:
        case 10:
            func_0045D950(0x28E2, 0x25A, 2);
            func_0045D950(0x28E3, 0x25B, 2);
            break;
        case 5:
            func_L00_005C98F0(0x28E9, 0x261, 0x8CA0, 2);
            func_L00_005C98F0(0x28EA, 0x262, 0x8EF8, 2);
            func_L00_005C98F0(0x28EB, 0x263, 0x9150, 2);
            break;
    }

    if (s1->f50 / (f32)s1->f54 < 0.25f) {
        func_L00_005C98F0(0x28E4, 0x25C, 0x1A5E0, 2);
        func_L00_005C98F0(0x28E5, 0x25D, 0x1A838, 2);
    }

    {
        Player4EC *p = D_00362C38[0];
        Player4EC **pp = D_00362C38;
        i = 0;
        do {
            if (p != NULL) {
                if ((f32)s7->f4[i] - p->f2E20 > p->f2F24 / 5.0f && p->f2E20 < p->f2F24 * 0.5f) {
                    func_L00_005C98F0(0x28E8, 0x260, 0x8CA0, 2);
                }
                if (D_0021DDB8 % 300 != 0) {
                    s7->f4[i] = (s32)p->f2E20;
                }
            }
            i++;
            p = *++pp;
        } while (i < 10);
    }
}
