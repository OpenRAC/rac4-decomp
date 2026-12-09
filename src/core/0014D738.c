/* cflags: @divpad */
#include "common.h"

typedef struct Type1 {
    f32 *f0;
    f32 f4;
    s16 f8;
} Type1;

// Damps the float table entry (arg0 & 0xFF) >> 3, then the table tail, and sets f4 to a weighted sum.
void func_0014D738(s32 arg0, Type1 *arg1)
{
    s32 t0;
    s32 i;
    s32 j;
    f32 sum;
    f32 *q;
    f32 *p;

    t0 = (u8)arg0 >> 3;
    q = (f32 *)((t0 << 2) + (u32)arg1->f0);
    i = 0;
    *q = (*q - 1.0f) * 0.96875f + 1.0f;
    sum = *q;
    if (t0 != 0) {
        do {
            arg1->f0[i] *= 0.96875f;
            sum += arg1->f0[i];
            i++;
        } while (i < t0);
    }
    j = t0 + 1;
    if (j < 33) {
        do {
            arg1->f0[j] *= 0.96875f;
            sum += arg1->f0[j];
            j++;
        } while (j < 33);
    }
    arg1->f4 = 0.0f;
    j = 0;
    p = arg1->f0;
    do {
        arg1->f4 = arg1->f4 + ((f32)j * *p) / sum;
        j++;
        p++;
    } while (j < 33);
    arg1->f8 = 0;
    arg1->f4 = arg1->f4 * 8.0f;
}
