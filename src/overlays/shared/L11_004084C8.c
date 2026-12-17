#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u128 x20;
} Node;

typedef struct {
    s32 x0;
    Node *x4;
    Node *x8;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
} Moby;

extern s32 func_004534D0(void *);
extern void func_0046BDD0(void *);
extern s32 func_00472560(s32);
extern void func_004E2038(s32 a, s32 b, Moby *m, s32 c);
extern u128 func_004756E0(u128, u128, f32);
extern s32 func_00472590(s32, s32);
extern void func_0044E100(void *, u128 *, u128 *, s32, s32, s32, void *, s32, s32, s32);
extern f32 D_0022258C;
extern s32 D_00222520;
extern u8 D_0039CA70[];

void func_L11_004084C8(Moby *m) {
    Vars *v = m->xAC;
    u128 a;
    u128 b;

    if (func_004534D0(v)) {
        func_0046BDD0(m);
        return;
    }
    if (*(s32 *)v % 10 != 0) {
        return;
    }
    if ((D_0022258C < 0.95f && func_00472560(3) == 0) || (D_0022258C > 0.95f && func_00472560(3) == 0)) {
        func_004E2038(1, 4, m, 0x275C);
        a = func_004756E0((*(Node **)((u8 *)v + 4))->x10, (*(Node **)((u8 *)v + 4))->x20, (f32)*(s32 *)v / 180.0f);
        b = func_004756E0((*(Node **)((u8 *)v + 8))->x10, (*(Node **)((u8 *)v + 8))->x20, (f32)*(s32 *)v / 180.0f);
        func_0044E100(&D_00222520, &a, &b, func_00472590(0x3C, 0x5A), 2, 1, D_0039CA70, 0, 0, -0x5556);
    }
}
