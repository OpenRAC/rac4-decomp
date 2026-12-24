#include "common.h"

typedef struct {
    u8 pad0[0xB0];
    s32 fB0;
} Obj4EF608;

extern s32 D_00221EBC;
extern s32 D_00221EA8;
extern s32 D_00221EE8;
extern Obj4EF608 *D_00221ED4;
extern s32 D_00221ED8;
extern s32 D_00221ED0;
extern u8 D_001599A8[];

extern void func_004F0990(s32);
extern void func_004F22C0(s32);
extern void func_001269F0(s32);
extern void func_001269B0(s32);
extern s32 func_001276D0(s32);
extern void func_001268D0(s32, s32);
extern void func_00139940(u8 *);
extern void func_004F1C58(Obj4EF608 *);
extern void func_004EF768(s32);
extern void func_004F0A88(s32);

void func_004EF608(void) {
    func_004F0990(D_00221EBC);
    func_004F22C0(D_00221EA8);
    func_001269F0(D_00221EE8);
    func_001269B0(D_00221EE8);
    func_001276D0(2);
    func_001268D0(2, D_00221ED4->fB0);
    func_00139940(D_001599A8);
    func_004F1C58(D_00221ED4);
    func_004EF768(D_00221ED8);
    func_004F0A88(D_00221ED0);
    *(u32 *)0x1000E000u &= ~2;
}
