/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0x31 - 0x24];
    u8 visible;
    u8 pad32[2];
    u16 x34;
} Moby;

typedef struct ScriptedScene {
    u8 pad0[0x74];
    s32 clock;
    u8 pad78[0x1FC - 0x78];
    Moby *x1FC;
    Moby *x200;
    Moby *x204;
} ScriptedScene;

extern ScriptedScene D_0023C280;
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

    if (D_0023C280.clock == 0x749) {
        func_L02_004E5388(D_0023C280.x204, vu0_add_xyz(D_0023C280.x204->position,
                                                       vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x40000000, 0))));
    }
    if (D_0023C280.clock == 0x813) {
        D_0021E354 = 0x32;
    }
    if (D_002225E0 >= 0.0f) {
        D_002225E0 -= 0.05f;
    }
    if (D_0021E354 == 0) {
        if (D_0023C280.x200->opacity != 0x7F) {
            D_0023C280.x200->opacity += 4;
        }
        D_0023C280.x1FC->opacity = D_0023C280.x200->opacity;
    }
    if (D_0021E354 > 0) {
        D_0023C280.x200->visible = 0;
        D_0023C280.x200->opacity = 0;
        D_0023C280.x1FC->visible = 0;
        D_0023C280.x1FC->opacity = 0;
        if (D_0023C280.clock % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_L01_003DA7B8(D_0023C280.x200->position, 1.0f);
            }
        }
        for (i = 0; i < ((75 - D_0021E354) / 8) * 0.5f; i++) {
            func_L02_004E5870(D_0023C280.x200->position, 1.0f);
        }
        if (func_00453CE8(&D_0021E354) != 0) {
            D_002225E0 = 0.6f;
            D_0023C280.x200->visible = 1;
            D_0023C280.x200->opacity = 3;
            D_0023C280.x1FC->visible = 1;
            D_0023C280.x1FC->opacity = 3;
        }
    }
}
