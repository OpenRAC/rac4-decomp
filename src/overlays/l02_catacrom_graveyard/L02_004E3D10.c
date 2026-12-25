/* cflags: -G16 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 D_002224E0[4];

typedef struct Moby {
    u8 _p0[0x10];
    vu0_q position;
    u8 _p20[3];
    u8 opacity;
    u8 _p24[0x31 - 0x24];
    u8 visible;
} Moby;

typedef struct ScriptedScene {
    u8 _p0[0x74];
    s32 clock;
    u8 _p78[0x1FC - 0x78];
    Moby *x1FC;
    Moby *x200;
    Moby *x204;
} ScriptedScene;

extern ScriptedScene D_0023C180;
s32 D_0021E2D4 = 0xffffffff;

extern void func_L02_004E3470(Moby *, vu0_q);
extern void func_L01_003DA310(vu0_q, f32);
extern void func_L02_004E3940(vu0_q, f32);
extern s32 timer_tick(s32 *);

/* Scripted scene step: fires one shot at clock 0x8BE, then from clock 0x9B0 hides two of the
   scene's mobys for about 60 frames behind spawned sparks and specks. */
void func_L02_004E3D10(void)
{
    s32 i;

    if (D_0023C180.clock == 0x8BE) {
        func_L02_004E3470(D_0023C180.x204, vu0_add_xyz(D_0023C180.x204->position, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x40000000, 0))));
    }
    if (D_0023C180.clock == 0x9B0) {
        D_0021E2D4 = 0x3C;
    }
    if (D_002224E0[0] >= 0.0f) {
        D_002224E0[0] -= 0.05f;
    }
    if (D_0021E2D4 == 0) {
        if (D_0023C180.x200->opacity != 0x7F) {
            D_0023C180.x200->opacity += 4;
        }
        D_0023C180.x1FC->opacity = D_0023C180.x200->opacity;
    }
    if (D_0021E2D4 > 0) {
        D_0023C180.x200->visible = 0;
        D_0023C180.x200->opacity = 0;
        D_0023C180.x1FC->visible = 0;
        D_0023C180.x1FC->opacity = 0;
        if (D_0023C180.clock % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_L01_003DA310(D_0023C180.x200->position, 1.0f);
            }
        }
        for (i = 0; i < ((90 - D_0021E2D4) / 8) * 0.5f; i++) {
            func_L02_004E3940(D_0023C180.x200->position, 1.0f);
        }
        if (timer_tick(&D_0021E2D4) != 0) {
            D_002224E0[0] = 0.6f;
            D_0023C180.x200->visible = 1;
            D_0023C180.x200->opacity = 3;
            D_0023C180.x1FC->visible = 1;
            D_0023C180.x1FC->opacity = 3;
        }
    }
}
