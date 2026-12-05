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

extern s32 func_00453CE8(void *);
extern void func_0046C6B0(void *);
extern s32 func_00472E40(s32);
extern void func_004E2F98(s32 a, s32 b, Moby *m, s32 c);
extern u128 func_00475FC0(u128, u128, f32);
extern s32 func_00472E70(s32, s32);
extern void func_0044E7A8(void *, u128 *, u128 *, s32, s32, s32, void *, s32, s32, s32);
extern f32 D_0022260C;
extern s32 D_002225A0;
extern u8 D_0039C9F0[];

void func_L11_00408E58(Moby *m) {
    Vars *v = m->xAC;
    u128 a;
    u128 b;

    if (func_00453CE8(v)) {
        func_0046C6B0(m);
        return;
    }
    if (*(s32 *)v % 10 != 0) {
        return;
    }
    if ((D_0022260C < 0.95f && func_00472E40(3) == 0) || (D_0022260C > 0.95f && func_00472E40(3) == 0)) {
        func_004E2F98(1, 4, m, 0x275C);
        a = func_00475FC0((*(Node **)((u8 *)v + 4))->x10, (*(Node **)((u8 *)v + 4))->x20, (f32)*(s32 *)v / 180.0f);
        b = func_00475FC0((*(Node **)((u8 *)v + 8))->x10, (*(Node **)((u8 *)v + 8))->x20, (f32)*(s32 *)v / 180.0f);
        func_0044E7A8(&D_002225A0, &a, &b, func_00472E70(0x32, 0x4B), 2, 1, D_0039C9F0, 0, 0, -0x5556);
    }
}
