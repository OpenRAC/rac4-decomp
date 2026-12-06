/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/frontbin/38DBD8.c (func_0038DE18). */
typedef struct { u32 f0; u32 f4; } Type1;
typedef struct { s32 n; Type1 e[1]; } Type2;
extern s32 D_0021DE98[2];
extern Type1 *D_0021DEA8[2];
extern u8 *D_0021DEB8[2];
void func_00453FA8(s32 i, s32 a1, Type2 *p) {
    s32 n = p->n;
    s32 j;
    D_0021DE98[i] = a1;
    D_0021DEA8[i] = p->e;
    D_0021DEB8[i] = (u8 *)p + n * 8 + 4;
    for (j = 0; j < n; j++) {
        Type1 *e = &D_0021DEA8[i][j];
        u8 *q = D_0021DEB8[i] + ((e->f0 >> 2) & 0x3FFC);
        if (q != 0 && q[3] != 0) {
            e->f0 &= 0xFFFF000F;
        }
    }
}
