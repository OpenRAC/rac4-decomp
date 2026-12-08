/* Not matched: PAL SCES_532.85.
 * SIZE ours 200 / disc 204.
 * Retail leaves the last jal delay slot empty (only a volatile read of z does that), allocates s0/s1 the
 * other way round, and orders lui $a1 / lwc1 $f12 and prot3w / mtc1 $f12 differently around the calls.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_0043D530 nonmatching/pal/shared/func_L01_0043D530.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct Type1 {
    u8 pad0[0x14];
    f32 f14;
} Type1;

typedef struct Type2 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Type2;

typedef struct Type3 {
    u8 pad0[0x10];
    Type2 f10;
    u8 pad20[0x8C];
    u8 *fAC;
} Type3;

extern u8 D_L01_0024B180[];
extern u8 D_L01_0024B0C0[];
extern Type1 D_L01_0024B040;
extern s32 func_L01_00573B80(void *o, f32 x, f32 y, f32 z);
extern s32 func_L01_00572B30(u8 *arg0, u8 *arg1, f32 arg3, s32 arg2);

/* Test the moby position against two shapes sized from its state radii. */
void func_L01_0043D530(Type3 *moby)
{
    u8 *state = moby->fAC;

    func_L01_00573B80(D_L01_0024B180, vec_x(*(vu0_q *)&moby->f10),
                      vec_y(*(vu0_q *)&moby->f10), *(f32 *)(state + 0x1D0));
    func_L01_00572B30(D_L01_0024B180, D_L01_0024B0C0, moby->f10.z, 0);
    func_L01_00573B80(D_L01_0024B180, vec_x(*(vu0_q *)&moby->f10),
                      vec_y(*(vu0_q *)&moby->f10), *(f32 *)(state + 0x1C4));
    D_L01_0024B040.f14 = *(f32 *)(state + 0x1D0) * 0.9f;
    func_L01_00572B30(D_L01_0024B180, (u8 *)&D_L01_0024B040, moby->f10.z, 0);
}
