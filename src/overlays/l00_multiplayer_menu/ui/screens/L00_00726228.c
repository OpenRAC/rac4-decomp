#include "common.h"
#include "names/game.h"

typedef struct { s32 a; s32 b; } P;
extern void func_L00_0071BE28(u8 *, s32, u32);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, u32);
extern s32 text_get(s32);
extern void func_L00_0071B3C8(u8 *);
extern void func_L00_0070A0C8(s32);
extern s32 func_L00_0070A138(s32);
extern u8 D_00171DF5[];
extern u8 D_00220EC0[];
extern u8 D_00220A20;
extern u8 D_00220A21;

#define VT(o, off) (*(u8 **)((o) + 0x58) + (off))
#define SHOW(off, n) (*(s32 (**)(u8 *, s32, s32))VT(*(u8 **)(arg0 + (off)), 0x20))(*(u8 **)(arg0 + (off)), n, 0)
#define HIDE(off) (*(s32 (**)(u8 *, s32))VT(*(u8 **)(arg0 + (off)), 0x54))(*(u8 **)(arg0 + (off)), 0)
#define SET80(off, p) (*(s32 (**)(u8 *, s32, P *))VT(*(u8 **)(arg0 + (off)), 0x80))(*(u8 **)(arg0 + (off)), 2, p)
#define SETA0(off) (*(s32 (**)(u8 *, s32))VT(*(u8 **)(arg0 + (off)), 0xA0))(*(u8 **)(arg0 + (off)), 1)

/* Sets up the invitation screen: fills the headings of its two lists, registers the header
   widgets and asks for a new list of sent invitations. */
void func_L00_00726228(u8 *arg0) {
    P tmp;
    P p1;
    P p2;
    u8 *s0;
    f32 f = 0.89999998f;

    func_L00_0071BE28(arg0, 0x2E, 0xFFFFFFFF);
    func_L00_0071BEB8(arg0, 6, 1, 0x2B, 0x2A);
    func_L00_0071BEB8(arg0, 7, 2, 3, 0xFFFFFFFF);
    s0 = D_00220EC0;
    p1.a = (s32)s0;
    p1.b = text_get(0x100F);
    tmp = p1;
    SET80(0xC0, &tmp);
    SHOW(0xC0, 3);
    SETA0(0xC0);
    HIDE(0xC0);
    if (D_00171DF5[0] == 4) {
        (*(s32 (**)(u8 *, f32, f32))VT(*(u8 **)(arg0 + 0xC0), 0x48))(*(u8 **)(arg0 + 0xC0), f, f);
    }
    p2.a = (s32)s0;
    p2.b = text_get(0x100C);
    p1 = p2;
    SET80(0xC4, &p1);
    SHOW(0xC4, 3);
    SETA0(0xC4);
    HIDE(0xC4);
    func_L00_0071B3C8(arg0);
    SHOW(0xB4, 1);
    SHOW(0xB0, 1);
    D_00220A20 = 1;
    D_00220A21 = 1;
    func_L00_0070A0C8(*(s32 *)(arg0 + 0xB0));
    func_L00_0070A138(*(s32 *)(arg0 + 0xB4));
    arg0[0x260] = 1;
    *(s32 *)(arg0 + 0x36C) = -1;
}
