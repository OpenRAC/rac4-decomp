/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q m[4];
    u8 pad40[0x40];
} Type2;

typedef struct {
    void *f0;
    Type2 *f4;
    void *f8;
    void *fC;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 f18;
} Type1;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Type3;

/* Small-data globals shared with L00_00598560.c, which holds the strong definitions. */
u8 D_0021E284 __attribute__((weak)) = 0;
s32 D_0021E288 __attribute__((weak)) = 0;
Type2 *D_0021E28C __attribute__((weak)) = 0;
extern Type3 *D_002221AC;
extern vu0_q D_0022C710[4];
extern Type1 D_0022C790[];

// Stores arg1 in D_002221AC, the entry count of D_0022C790[0] in D_0021E288 and flag in D_0021E284, copies 4
// quadwords from src to D_0022C710 setting each w to 1.0, then points D_0021E28C at the extra matrices of
// D_0022C790[0] when it has more than one entry and flag is set, else clears it.
void func_L00_00598498(vu0_q *src, Type3 *arg1, s32 flag)
{
    s32 i;
    vu0_q *dst = D_0022C710;

    D_002221AC = arg1;
    D_0021E288 = D_0022C790[0].f18;
    D_0021E284 = flag;
    for (i = 0; i < 4; i++) {
        vu0_q row = *src++;
        *dst = row;
        __asm__("vmove.w %0, $vf0" : "=j"(row) : "0"(row)); /* w = 1.0 */
        *dst++ = row;
    }
    if (D_0022C790[0].f18 >= 2 && flag != 0) {
        D_0021E28C = D_0022C790[0].f4;
    } else {
        D_0021E28C = 0;
    }
}
