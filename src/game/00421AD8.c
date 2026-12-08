/* cflags: -fno-schedule-insns */
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x10];
    u32 f30;
    u32 f34;
    s16 f38;
    s16 f3A;
    u8 pad3C[2];
    s8 f3E;
} Type1;

/* Clear the selected fields and set the signed fields to their sentinel. */
void func_00421AD8(Type1 *arg0)
{
    s32 marker = -1;

    qzero(&arg0->f0);
    arg0->f3E = marker;
    qzero(&arg0->f10);
    arg0->f30 = 0;
    arg0->f34 = 0;
    arg0->f38 = marker;
    arg0->f3A = marker;
}
