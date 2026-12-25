/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q x10;
    u8 pad20[3];
    u8 x23;
    u8 pad24[0x31 - 0x24];
    u8 x31;
    u8 pad32[2];
    u16 x34;
} Moby;

typedef struct Vars {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[0x1FC - 0x78];
    Moby *x1FC;
    Moby *x200;
    Moby *x204;
} Vars;

extern Vars D_0023C280;
extern f32 D_002225E0;
s32 D_0021E354 = 0;

extern void func_L02_004E5388(Moby *, vu0_q);
extern void func_L01_003DA7B8(vu0_q, f32);
extern void func_L02_004E5870(vu0_q, f32);
extern s32 func_00453CE8(s32 *);

/* Runs func_L02_004E5388 above the third object at 0x749, starts a 50-step countdown at 0x813, hides two objects
 * while it runs with effects at the second, and shows them again at its end. */
void func_L02_004E5C40(void)
{
    s32 i;

    if (D_0023C280.x74 == 0x749) {
        func_L02_004E5388(D_0023C280.x204, vu0_add_xyz(D_0023C280.x204->x10,
                                                       vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x40000000, 0))));
    }
    if (D_0023C280.x74 == 0x813) {
        D_0021E354 = 0x32;
    }
    if (D_002225E0 >= 0.0f) {
        D_002225E0 -= 0.05f;
    }
    if (D_0021E354 == 0) {
        if (D_0023C280.x200->x23 != 0x7F) {
            D_0023C280.x200->x23 += 4;
        }
        D_0023C280.x1FC->x23 = D_0023C280.x200->x23;
    }
    if (D_0021E354 > 0) {
        D_0023C280.x200->x31 = 0;
        D_0023C280.x200->x23 = 0;
        D_0023C280.x1FC->x31 = 0;
        D_0023C280.x1FC->x23 = 0;
        if (D_0023C280.x74 % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_L01_003DA7B8(D_0023C280.x200->x10, 1.0f);
            }
        }
        for (i = 0; i < ((75 - D_0021E354) / 8) * 0.5f; i++) {
            func_L02_004E5870(D_0023C280.x200->x10, 1.0f);
        }
        if (func_00453CE8(&D_0021E354) != 0) {
            D_002225E0 = 0.6f;
            D_0023C280.x200->x31 = 1;
            D_0023C280.x200->x23 = 3;
            D_0023C280.x1FC->x31 = 1;
            D_0023C280.x1FC->x23 = 3;
        }
    }
}
