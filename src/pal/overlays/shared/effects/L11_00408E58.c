#include "common.h"
#include "names/pal/game.h"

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
extern u128 vector_lerp(u128, u128, f32);
extern s32 func_00472E70(s32, s32);
extern void func_0044E7A8(void *, u128 *, u128 *, s32, s32, s32, void *, s32, s32, s32);
extern f32 D_0022260C;
extern s32 D_002225A0;
extern u8 D_0039C9F0[];

/* Update of the sweeping arc: deletes itself when the timer ends. Every 10th frame it may, by
   chance, play a sound and add a beam between points interpolated along its two records. */
void func_L11_00408E58(Moby *moby) {
    Vars *vars = moby->xAC;
    u128 start;
    u128 end;

    if (func_00453CE8(vars)) {
        func_0046C6B0(moby);
        return;
    }
    if (*(s32 *)vars % 10 != 0) {
        return;
    }
    if ((D_0022260C < 0.95f && func_00472E40(3) == 0) || (D_0022260C > 0.95f && func_00472E40(3) == 0)) {
        func_004E2F98(1, 4, moby, 0x275C);
        start = vector_lerp((*(Node **)((u8 *)vars + 4))->x10, (*(Node **)((u8 *)vars + 4))->x20, (f32)*(s32 *)vars / 180.0f);
        end = vector_lerp((*(Node **)((u8 *)vars + 8))->x10, (*(Node **)((u8 *)vars + 8))->x20, (f32)*(s32 *)vars / 180.0f);
        func_0044E7A8(&D_002225A0, &start, &end, func_00472E70(0x32, 0x4B), 2, 1, D_0039C9F0, 0, 0, -0x5556);
    }
}
