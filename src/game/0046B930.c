#include "common.h"

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x7F];
    u32 fA0;
    u8 padA4[8];
    s32 fAC;
    u8 padB0[0x50];
} O_0046B930;

__asm__(".extern D_22140C, 16");
__asm__(".extern D_221410, 16");
__asm__(".extern D_0021DDB8, 16");
__asm__(".extern D_2213F0, 16");
volatile u8 D_0021F1E8[1] = { 0 };
extern O_0046B930 *D_22140C;
extern O_0046B930 *D_221410;
extern u32 D_0021DDB8;
extern s32 D_2213F0;
extern s32 func_004700F0(s32);
extern void func_0046BA60(O_0046B930 *, s32, s32);
extern void func_00453608(s32, s32, s32);
extern void func_0046D5C0(void);
extern void func_0046D600(void);

O_0046B930 *func_0046B930(s32 a, s32 b) {
    O_0046B930 *p;
    s32 r;

    p = D_22140C;
    if (p < D_221410) do {
        if (p->f20 < 0xFE) continue;
        if (D_0021DDB8 < p->fA0) continue;
        r = 0;
        if (b) r = func_004700F0(b);
        if (r == 0 && b) break;
        if (p->f20 == 0xFF) *((u8 *)p + 0x120) = p->f20;
        func_0046BA60(p, a, 1);
        p->fAC = r;
        if (b) func_00453608(r, 0, b);
        if (D_2213F0) D_2213F0 = D_2213F0 - 1;
        return p;
    } while (++p < D_221410);
    if (D_0021F1E8[0]) {
        func_0046D5C0();
        func_0046D600();
    }
    return 0;
}
