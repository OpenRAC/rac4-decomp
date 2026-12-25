/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00222B14;
extern s32 D_0021E694;
extern s32 D_0021E698;
extern s8 *match_rules;
extern s32 D_003A2D34[];

extern void func_L05_0046B420(void);
extern void func_L00_006A96C0(u8 *, s32);
extern void func_L04_0065F480(u8 *, u128 *, f32);
extern u8 *func_L01_006ACC90(s32, u8 *);
extern void func_L01_006ACE20(u8 *, f32, f32, f32);
extern void func_L05_00465258(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Sets up a moby and its vars: flags its eighteen linked mobies, sets defaults, creates and
   configures an object, then sets the moby state to 2 if one of the two flags asks for it. */
void func_L05_004699A8(u8 *moby) {
    u8 *vars;
    u8 *m;
    s32 i;

    vars = *(u8 **)(moby + 0xAC);
    func_L05_0046B420();
    for (i = 0; i < 18; i++) {
        if (((s32 *)(vars + 0x188))[i] != -1) {
            m = D_00222B14 + (((s32 *)(vars + 0x188))[i] << 8);
            *(u16 *)(m + 0x34) |= 0x41;
            *(s32 *)(m + 0x98) = 0;
        }
    }
    *(s16 *)(moby + 0x32) = 0x1FF;
    *(u8 *)(moby + 0x30) = 0xFF;
    if (D_0021E694 != 1) {
        *(s32 *)(vars + 0x10) = 0;
    }
    *(u8 *)(vars + 0x8C) = 3;
    *(u8 *)(vars + 0x80) = 0x1E;
    *(u8 *)(vars + 0x82) = 0x20;
    *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    func_L04_0065F480(moby, (u128 *)(moby + 0x10), 2.5f);
    *(vu0_q *)(moby + 0x10) = vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_const_x(0x3F800000));
    *(u8 **)(vars + 0x0) = vars + 0x50;
    *(u16 *)(moby + 0x34) |= 0x5020;
    *(u8 **)(vars + 0x170) = func_L01_006ACC90(0x20AE, moby);
    if (D_0021E694 == 1) {
        func_L01_006ACE20(*(u8 **)(vars + 0x170), 150.0f, 15.0f, 20.0f);
    } else {
        func_L01_006ACE20(*(u8 **)(vars + 0x170), 150.0f, 10.0f, 20.0f);
    }
    *(u8 *)(moby + 0xBE) &= 0xE7;
    func_L00_006A96C0(moby, -1);
    func_L05_00465258(moby);
    if (D_0021E694 == 1 && *(u8 *)(vars + 0x1D4) != 0 && match_rules[1] == 0) {
        *(u8 *)(vars + 0x1D4) = 0;
    }
    if (*(u8 *)(vars + 0x1D4) == 0) {
        *(u8 *)(moby + 0x67) = 8;
    }
    *(s16 *)(vars + 0x224) = -1;
    *(s16 *)(vars + 0x220) = -1;
    *(s16 *)(vars + 0x222) = -1;
    *(s16 *)(vars + 0x226) = -1;
    *(s16 *)(vars + 0x26C) = -1;
    *(u8 *)(vars + 0x1FB) = 2;
    *(s32 *)(vars + 0x228) = 0;
    *(u8 *)(vars + 0x1F2) = 0;
    if (D_0021E694 == 0 && D_0021E698 == 0) {
        D_003A2D34[0] = 0;
    }
    *(u8 *)(vars + 0x1DE) = 1;
    *(u8 *)(vars + 0x1DF) = 0;
    if (*(u8 *)(vars + 0x1DC) != 0 || *(u8 *)(vars + 0x1D5) != 0) {
        moby_set_state(moby, 2, -1);
    }
}
