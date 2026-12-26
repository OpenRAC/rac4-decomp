/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

typedef struct LevelHistogram {
    f32 *bins;
    f32 mean_level;
    s16 age;
} LevelHistogram;

/* Raises the histogram bin of level `level` toward 1, decays the others by 1/32 and recomputes the
   weighted mean. */
void voice_add_level(s32 level, LevelHistogram *histogram)
{
    s32 bin;
    s32 i;
    s32 j;
    f32 sum;
    f32 *q;
    f32 *p;

    bin = (u8)level >> 3;
    q = (f32 *)((bin << 2) + (u32)histogram->bins);
    i = 0;
    *q = (*q - 1.0f) * 0.96875f + 1.0f;
    sum = *q;
    if (bin != 0) {
        do {
            histogram->bins[i] *= 0.96875f;
            sum += histogram->bins[i];
            i++;
        } while (i < bin);
    }
    j = bin + 1;
    if (j < 33) {
        do {
            histogram->bins[j] *= 0.96875f;
            sum += histogram->bins[j];
            j++;
        } while (j < 33);
    }
    histogram->mean_level = 0.0f;
    j = 0;
    p = histogram->bins;
    do {
        histogram->mean_level = histogram->mean_level + ((f32)j * *p) / sum;
        j++;
        p++;
    } while (j < 33);
    histogram->age = 0;
    histogram->mean_level = histogram->mean_level * 8.0f;
}
