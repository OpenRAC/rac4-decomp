/* cflags: */
/* C from the PAL source src/pal/game/00466388.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern u8 D_001719C8[];
extern s32 D_0021DAC0;
extern s32 D_0021DE98;
s32 D_0021F1EC = 0;
extern s32 func_00138290(void *);
extern void func_00155A98(void *);
extern void func_00469308(s32);

static inline u8 *card(void) {
    return D_001719C8;
}

void func_00465B40(s32 arg0, s32 arg1) {
    u8 *mc;

    func_00138290(&D_0021DAC0);
    func_00155A98(&D_0021DAC0);
    mc = card();
    func_00469308(arg0);
    *(s32 *)(mc + 0x1DC) = arg0;
    *(u16 *)(mc + 0x18) = D_0021F1EC;
    *(s32 *)(mc + 0x1B0) = 0;
    if (arg1 == -1) {
        *(s32 *)(D_001719C8 + 0x34 + D_0021F1EC * 32) = D_0021DE98;
    } else {
        *(s32 *)(D_001719C8 + 0x34 + D_0021F1EC * 32) = arg1;
    }
    if (*(s32 *)(card() + 0x1CC) < 0) {
        *(s32 *)(card() + 0x1D0) = 0;
        *(s32 *)(card() + 0x1CC) = 0x13;
    }
}
