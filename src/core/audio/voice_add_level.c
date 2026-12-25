/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

typedef struct Type1 {
    f32 *f0;
    f32 f4;
    s16 f8;
} Type1;

/* Raises the histogram bin of level `level` toward 1, decays the others by 1/32 and recomputes the
   weighted mean. */
void voice_add_level(s32 level, Type1 *histogram)
{
    s32 bin;
    s32 i;
    s32 j;
    f32 sum;
    f32 *q;
    f32 *p;

    bin = (u8)level >> 3;
    q = (f32 *)((bin << 2) + (u32)histogram->f0);
    i = 0;
    *q = (*q - 1.0f) * 0.96875f + 1.0f;
    sum = *q;
    if (bin != 0) {
        do {
            histogram->f0[i] *= 0.96875f;
            sum += histogram->f0[i];
            i++;
        } while (i < bin);
    }
    j = bin + 1;
    if (j < 33) {
        do {
            histogram->f0[j] *= 0.96875f;
            sum += histogram->f0[j];
            j++;
        } while (j < 33);
    }
    histogram->f4 = 0.0f;
    j = 0;
    p = histogram->f0;
    do {
        histogram->f4 = histogram->f4 + ((f32)j * *p) / sum;
        j++;
        p++;
    } while (j < 33);
    histogram->f8 = 0;
    histogram->f4 = histogram->f4 * 8.0f;
}
