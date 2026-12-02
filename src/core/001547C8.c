/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 unk0[5];
    s32 f14;
    s32 unk18;
    s32 f1C;
    char pad[0xF0];
} EntryA;

typedef struct {
    s32 unk0[5];
    s32 f14;
    s32 unk18;
    s32 f1C;
    char pad[0x48];
} EntryB;

typedef struct {
    char pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    char pad3C[4];
    s32 countA;
    s32 countB;
    char pad48[8];
    s32 f50;
    s32 f54;
    char pad58[0x30];
    EntryA a[4];
    EntryB b[4];
} Big;

extern Big D_1BCC28;
extern void func_0011A518(void *, s32, s32);
extern s32 func_001269B0(s32);
extern s32 func_001269F0(s32);
extern void func_00126B10(s32);
extern int func_00126BB0();
extern void func_00126BC0(s32);
extern s32 func_00154D20(s32);
extern s32 func_00154F70(s32);

s32 func_001547C8(void)
{
    s32 i;

    i = 0;
    for (i = 0; i < D_1BCC28.countA; i++) {
        EntryA *e = &D_1BCC28.a[i];
        if (e->f1C == 4)
            func_00154D20(e->f14);
    }
    i = 0;
    for (i = 0; i < D_1BCC28.countB; i++) {
        EntryB *e = &D_1BCC28.b[i];
        if (e->f1C == 4)
            func_00154F70(e->f14);
    }
    D_1BCC28.f38 = 1;
    if (D_1BCC28.f30 != 0) {
        func_00126B10(D_1BCC28.f30);
        func_00126BC0(D_1BCC28.f28);
        func_001269F0(D_1BCC28.f30);
        func_001269B0(D_1BCC28.f30);
        D_1BCC28.f30 = 0;
    }
    if (D_1BCC28.f2C != 0) {
        func_00126BB0(D_1BCC28.f2C);
        D_1BCC28.f2C = 0;
    }
    if (D_1BCC28.f28 != 0) {
        func_00126BB0(D_1BCC28.f28);
        D_1BCC28.f28 = 0;
    }
    func_0011A518(D_1BCC28.a, 0, 0x440);
    func_0011A518(D_1BCC28.b, 0, 0x1A0);
    D_1BCC28.f50 = 0;
    D_1BCC28.f54 = 0;
    D_1BCC28.f34 = 0;
    return 0;
}
