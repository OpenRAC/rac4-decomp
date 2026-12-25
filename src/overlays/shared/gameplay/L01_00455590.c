#include "common.h"

extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_006068B0();
typedef struct {
    u8 pad0[0x18];
    s32 f18[3][4];
    s32 f48[3][4];
} Type1;
extern s32 D_1711D0[];
extern Type1 D_171D38[];
extern s32 D_171E00[][10];
extern s32 D_171E78[][10];
typedef int u128 __attribute__((mode(TI)));

/* Gives the lesson's player its own pad data, control layout and camera invert options back,
   clears the pad's input state, and zeroes the 16 bytes at +0x120 and the byte at +0x2ED3 of the
   player. */
void func_L01_00455590(u8 *moby)
{
    u8 *vars;
    Type1 *options;

    vars = *(u8 **)(moby + 0xAC);
    options = D_171D38;
    *(s32 *)(*(u8 **)(vars + 0x48) + 0x2F00) = *(s32 *)(vars + 0x4C);
    D_1711D0[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)] = vars[0x3E];
    D_171E78[D_1711D0[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][vars[0x3C]] =
        (u32)*(s32 *)(vars + 0x68) >> 31;
    options->f48[D_1711D0[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][vars[0x3C]] =
        (u32)*(s32 *)(vars + 0x68) >> 31;
    D_171E00[D_1711D0[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][vars[0x3C]] =
        (u32)*(s32 *)(vars + 0x6C) >> 31;
    options->f18[D_1711D0[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][vars[0x3C]] =
        (u32)*(s32 *)(vars + 0x6C) >> 31;
    func_L00_006068B0(*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F00));
    func_L00_005BCAE0((void *)(*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F00) + 0x354), 0, 0x1C);
    func_L00_005BCAE0((void *)(*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F00) + 0x1E0), 0, 0x78);
    *(u128 *)(*(u8 **)(vars + 0x48) + 0x120) = 0;
    *(u8 *)(*(u8 **)(vars + 0x48) + 0x2ED3) = 0;
}
