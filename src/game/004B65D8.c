#include "common.h"

typedef void (*MenuCallback)(s32);

typedef struct {
    u8 pad00[8];
    s32 selection;
    u8 pad0C[0x1F8 - 0xC];
} MenuState;

extern MenuState D_003098F0[];
extern s32 D_0021DE10;
extern char *func_0045E038(s32);
extern void func_004A01F0(s32, s32);
extern void func_004B5DF8(s32);
extern void func_004B5E18(s32, const char *, MenuCallback, s32);
extern void func_004B5E70(s32, MenuCallback, const char *);
extern void func_004B6C00(s32);
extern void func_004B7290(s32);
extern void func_004B7398(s32);
extern void func_004B73F0(s32);
extern void func_004B7448(s32);
extern void func_004B74A0(s32);
extern void func_004B74F8(s32);

static __inline__ s32 menuFlag(u8 enabled)
{
    return enabled != 0;
}

/* Fills the pause menu of player 'index'. */
void func_004B65D8(s32 index)
{
    const char *label;

    func_004A01F0(index, D_003098F0[index].selection);
    func_004B5DF8(index);
    label = func_0045E038(0x2383);
    func_004B5E18(index, label, func_004B73F0, menuFlag(D_0021DE10 != 15 && D_0021DE10 != 35));
    func_004B5E18(index, func_0045E038(0x3469), func_004B7290, 1);
    func_004B5E18(index, func_0045E038(0x31CE), func_004B74A0, 1);
    func_004B5E18(index, func_0045E038(0x01C1), func_004B7398, 1);
    func_004B5E18(index, func_0045E038(0x139E), func_004B7448, 1);
    func_004B5E18(index, func_0045E038(0x31CF), func_004B74F8, 1);
    func_004B5E18(index, func_0045E038(0x362D), func_004B6C00, 1);
    func_004B5E70(index, func_004B6C00, func_0045E038(0x237C));
}
