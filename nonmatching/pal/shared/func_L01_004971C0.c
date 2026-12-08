/* Not matched: PAL SCES_532.85.
 * BYTES 5/132 (2 words differ).
 * Before the second call retail issues lui $a1 before lwc1 $f12; sched2 picks the lwc1 first because
 * the epilogue ld $s1 also depends on it (same-cycle tie, no plain-C form flips it).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004971C0 nonmatching/pal/shared/func_L01_004971C0.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct Vec3Obj Vec3Obj;

typedef struct Type2 {
    u8 pad0[0x482];
    u8 f482;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    union {
        vu0_q q;
        f32 f[4];
    } f10;
    u8 pad20[0x8C];
    Type2 *fAC;
} Type1;

extern Vec3Obj D_L01_0024B180;
extern u8 D_L01_0024B0A0[];

extern s32 func_L01_00573B80(Vec3Obj *o, f32 x, f32 y, f32 z);
extern s32 func_L01_00572B30(u8 *arg0, u8 *arg1, f32 arg3, s32 arg2);

void func_L01_004971C0(Type1 *obj, s32 arg1)
{
    obj->fAC->f482 = 1;
    func_L01_00573B80(&D_L01_0024B180, vec_x(obj->f10.q), vec_y(obj->f10.q), 2.5f);
    func_L01_00572B30((u8 *)&D_L01_0024B180, D_L01_0024B0A0, obj->f10.f[2], arg1);
}
