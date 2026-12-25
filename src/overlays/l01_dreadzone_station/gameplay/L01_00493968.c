/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type3 {
    u8 pad0[0x10];
    vu0_q f10;
} Type3;

typedef struct Type2 {
    u8 pad0[0x60];
    Type3 *part;
    f32 progress;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x8B];
    Type2 *fAC;
} Type1;

/* In every mode but 5, copies the object's f10 vector into its fAC->f60 record
   and lowers that vector's z by twice the remaining fraction 1 - fAC->f64. */
void func_L01_00493968(Type1 *moby) {
    Type2 *vars = moby->fAC;
    vu0_q v;
    vu0_q scale;
    f32 drop;

    if (moby->f20 == 5) {
        return;
    }
    vars->part->f10 = moby->f10;
    drop = 1.0f - vars->progress;
    drop = drop + drop;
    v = vars->part->f10;
    /* qmtc2 takes a 64-bit GPR: widen the bits of drop to 64 bits. */
    __asm__("qmtc2 %2, %1\n\tvsubx.z %0, %0, %1x"
            : "+j"(v), "=&j"(scale)
            : "r"((s64)*(s32 *)&drop));
    vars->part->f10 = v;
}
