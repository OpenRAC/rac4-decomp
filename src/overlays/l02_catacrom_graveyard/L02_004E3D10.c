/* cflags: -G16 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern f32 D_002224E0[4];

typedef struct Moby {
    u8 _p0[0x10];
    vu0_q x10;
    u8 _p20[3];
    u8 x23;
    u8 _p24[0x31 - 0x24];
    u8 x31;
} Moby;

typedef struct Vars {
    u8 _p0[0x74];
    s32 x74;
    u8 _p78[0x1FC - 0x78];
    Moby *x1FC;
    Moby *x200;
    Moby *x204;
} Vars;

extern Vars D_0023C180;
s32 D_0021E2D4 = 0xffffffff;

extern void func_L02_004E3470(Moby *, vu0_q);
extern void func_L01_003DA310(vu0_q, f32);
extern void func_L02_004E3940(vu0_q, f32);
extern s32 func_004534D0(s32 *);

void func_L02_004E3D10(void)
{
    s32 i;

    if (D_0023C180.x74 == 0x8BE) {
        func_L02_004E3470(D_0023C180.x204, vu0_add_xyz(D_0023C180.x204->x10, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x40000000, 0))));
    }
    if (D_0023C180.x74 == 0x9B0) {
        D_0021E2D4 = 0x3C;
    }
    if (D_002224E0[0] >= 0.0f) {
        D_002224E0[0] -= 0.05f;
    }
    if (D_0021E2D4 == 0) {
        if (D_0023C180.x200->x23 != 0x7F) {
            D_0023C180.x200->x23 += 4;
        }
        D_0023C180.x1FC->x23 = D_0023C180.x200->x23;
    }
    if (D_0021E2D4 > 0) {
        D_0023C180.x200->x31 = 0;
        D_0023C180.x200->x23 = 0;
        D_0023C180.x1FC->x31 = 0;
        D_0023C180.x1FC->x23 = 0;
        if (D_0023C180.x74 % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_L01_003DA310(D_0023C180.x200->x10, 1.0f);
            }
        }
        for (i = 0; i < ((90 - D_0021E2D4) / 8) * 0.5f; i++) {
            func_L02_004E3940(D_0023C180.x200->x10, 1.0f);
        }
        if (func_004534D0(&D_0021E2D4) != 0) {
            D_002224E0[0] = 0.6f;
            D_0023C180.x200->x31 = 1;
            D_0023C180.x200->x23 = 3;
            D_0023C180.x1FC->x31 = 1;
            D_0023C180.x1FC->x23 = 3;
        }
    }
}
