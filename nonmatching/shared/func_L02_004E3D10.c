/* Not matching yet: BYTES 218/668 (tools/try_func.py func_L02_004E3D10 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));


typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[3];
    u8 x23;
    u8 pad24[0x31 - 0x24];
    u8 x31;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[0x1FC - 0x78];
    Moby *x1FC;
    Moby *x200;
    Moby *x204;
} Arena;

extern Arena D_0023C180;
extern f32 D_002224E0;
s32 D_0021E2D4 = 0;

extern void func_L02_004E3470(Moby *, u128);
extern void func_L01_003DA310(u128, f32);
extern void func_L02_004E3940(u128, f32);
extern s32 func_004534D0(s32 *);
static __inline__ vu0_q quad(s32 x, s32 y, s32 z, s32 w) {
    return (vu0_q)__builtin_pcpyld((u128)__builtin_pextlw((u128)w, (u128)z), (u128)__builtin_pextlw((u128)y, (u128)x));
}
void func_L02_004E3D10(void) {
    s32 i;

    if (D_0023C180.x74 == 0x8BE) {
        func_L02_004E3470(D_0023C180.x204, vu0_add_xyz(D_0023C180.x204->x10, quad(0, 0, 0x40000000, 0)));
    }
    if (D_0023C180.x74 == 0x9B0) {
        D_0021E2D4 = 0x3C;
    }
    if (D_002224E0 >= 0.0f) {
        D_002224E0 = D_002224E0 - 0.05f;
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
            for (i = 0; i < 200; i++) {
                func_L01_003DA310(D_0023C180.x200->x10, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((0x5A - D_0021E2D4) / 8) * 0.5f; i++) {
            func_L02_004E3940(D_0023C180.x200->x10, 1.0f);
        }
        if (func_004534D0(&D_0021E2D4)) {
            D_002224E0 = 0.6f;
            D_0023C180.x200->x31 = 1;
            D_0023C180.x200->x23 = 3;
            D_0023C180.x1FC->x31 = 1;
            D_0023C180.x1FC->x23 = 3;
        }
    }
}
