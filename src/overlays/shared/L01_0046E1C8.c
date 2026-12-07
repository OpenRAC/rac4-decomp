#include "common.h"
#include "vu0.h"

extern s32 func_L00_006AA520(s32);
extern s32 func_L00_00702148(s32, s32);
extern s32 D_00220630;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5[7];
    s32 fC;
    f32 f10[3];
    f32 f1C[3];
} Type1;

typedef struct {
    vu0_q f0;
    u8 pad10[0x10];
    vu0_q f20;
    u8 pad30[0x10];
    u8 *f40;
    s32 f44;
} Type2;

/* Unpack vec3 triples and update handle and flag fields on a type-8 entry. */
void func_L01_0046E1C8(u8 *arg0, Type1 *arg1) {
    if (arg1->f3 == 8) {
        Type2 *s1 = *(Type2 **)(arg0 + 0xAC);
        u8 *a2 = s1->f40;
        s32 handle;
        vec_unpack(arg1->f1C, s1->f20);
        arg1->f4 += func_L00_00702148(*(s32 *)(a2 + 0x26E4), 9) * 10;
        handle = s1->f44;
        if (handle != 0) {
            arg1->fC = func_L00_006AA520(handle);
        } else {
            u8 *p = s1->f40;
            if (p != 0 && *(s16 *)(p + 0x2F8) != 0) {
                arg1->f2 |= 0x80;
            }
            arg1->fC = D_00220630;
        }
        vec_unpack(arg1->f10, s1->f0);
    }
}
