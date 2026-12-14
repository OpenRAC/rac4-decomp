/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad0[0xBC];
    s16 fBC;
    u8 padBE[0x42];
} Type1;

extern Type1 *D_00222D14;
extern Type1 *D_00222D2C;
extern void func_L01_005154E0(Type1 *, void *);

/* Visits entries whose type is 0x26CA. */
void func_L01_00515730(void *arg)
{
    Type1 *p;
    for (p = D_00222D14; p < D_00222D2C; p++) {
        if (p->fBC == 0x26CA)
            func_L01_005154E0(p, arg);
    }
}
