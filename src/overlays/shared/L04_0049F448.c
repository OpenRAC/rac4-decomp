#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_222714;
extern s32 D_0021E694;
extern s32 D_0021E698;
extern s8 *match_rules;
extern s32 D_003A4864[];

extern void func_L00_006A96C0(u8 *, s32);
extern void func_L04_0065F480(u8 *, u128 *, f32);
extern u8 *func_L01_006ACC90(s32, u8 *);
extern void func_L01_006ACE20(u8 *, f32, f32, f32);
extern void func_L04_00498770(u8 *);
extern void func_L04_0049F2C8(u8 *);
extern void func_0046C718(u8 *, s32, u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Sets up a moby and its vars: flags its seven linked mobies, sets defaults, creates and configures an object with func_L01_006ACC90/func_L01_006ACE20, then sets the moby state to 2 or 1. */
void func_L04_0049F448(u8 *moby, u8 *vars)
{
    s32 i;
    u8 *m;

    for (i = 0; i < 7; i++) {
        if (((s32 *)(vars + 0x354))[i] != -1) {
            m = D_222714 + (((s32 *)(vars + 0x354))[i] << 8);
            *(u16 *)(m + 0x34) |= 0x41;
            *(s32 *)(m + 0x98) = 0;
        }
    }
    *(u8 **)(vars + 0x0) = *(u8 **)(moby + 0xAC) + 0x50;
    *(u16 *)(moby + 0x34) |= 0x5020;
    *(f32 *)(vars + 0x64) = 0.95f;
    *(u8 *)(vars + 0x8C) = 3;
    *(s16 *)(moby + 0x32) = 0x1FF;
    *(u8 *)(moby + 0x30) = 0xFF;
    *(u8 *)(moby + 0xBE) &= 0xE7;
    func_L00_006A96C0(moby, -1);
    func_L04_0065F480(moby, (u128 *)(moby + 0x10), 1.5f);
    *(u8 **)(vars + 0x2D0) = func_L01_006ACC90(0x2064, moby);
    if (D_0021E694 == 1) {
        func_L01_006ACE20(*(u8 **)(vars + 0x2D0), 200.0f, 5.0f, 20.0f);
    } else {
        func_L01_006ACE20(*(u8 **)(vars + 0x2D0), 200.0f, 1.0f, 30.0f);
    }
    ((s16 *)(vars + 0x348))[0] = -1;
    ((s16 *)(vars + 0x348))[1] = -1;
    ((s16 *)(vars + 0x348))[2] = -1;
    ((s16 *)(vars + 0x348))[3] = -1;
    *(s16 *)(vars + 0x72A) = -1;
    *(u8 *)(vars + 0x32D) = 2;
    for (i = 3; i >= 0; i--) {
        ((s32 *)(vars + 0x410))[i] = 0;
    }
    *(s32 *)(vars + 0x2F0) = 0;
    *(s32 *)(vars + 0x2F4) = 0;
    func_L04_00498770(moby);
    func_L04_0049F2C8(moby);
    *(u128 *)(*(u8 **)(vars + 0x2D0) + 0x270) = *(u128 *)(moby + 0x10);
    *(u128 *)(*(u8 **)(vars + 0x2D0) + 0x280) = *(u128 *)(moby + 0xF0);
    *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    for (i = 0; i < 12; i++) {
        if (*(vars + 0x421 + i * 0x40) == 0) {
            func_0046C718(moby, i, vars + 0x420 + i * 0x40);
        }
    }
    *(s32 *)(vars + 0x338) = 0;
    *(s32 *)(vars + 0x33C) = 0;
    if (D_0021E694 == 0 && D_0021E698 == 0) {
        D_003A4864[0] = 0;
    }
    if (*(u8 *)(vars + 0x334) != 0) {
        moby_set_state(moby, 2, -1);
    } else {
        moby_set_state(moby, 1, -1);
    }
    if (D_0021E694 == 1 && *(u8 *)(vars + 0x2D4) != 0 && *match_rules == 0) {
        *(u8 *)(vars + 0x2D4) = 0;
    }
    if (*(u8 *)(vars + 0x2D4) == 0) {
        *(u8 *)(moby + 0x67) = 8;
    }
    *(s16 *)(vars + 0x332) = -1;
    *(u8 *)(vars + 0x32F) = 0;
    *(s16 *)(vars + 0x330) = 0;
    *(u8 *)(vars + 0x725) = 0;
    *(u8 *)(vars + 0x726) = 0;
}
