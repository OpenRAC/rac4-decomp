/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/core.h"

extern f32 voice_fast_log2(f32 value);

/* Takes the log level of spectrum at every step entries (at most 80 points plus the last) and
   rebuilds spectrum by linear interpolation between them. */
void voice_interpolate_log_spectrum(f32 *spectrum, s32 length, f32 step) {
    f32 buf[328];
    f32 *a;
    f32 *b;
    s32 *c;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    f32 t;

    count = (s32)((f32)(length - 1) / step);
    a = buf;
    t = 0.0f;
    if (++count > 80) {
        count = 80;
    }
    b = buf + count + 4;
    c = (s32 *)(buf + (count + 4) * 2);
    for (i = 0; i < count; i++) {
        k = (s32)(t + 0.5f);
        a[i] = voice_fast_log2(spectrum[k]);
        c[i] = k;
        b[i] = t;
        t += step;
    }
    a[count] = voice_fast_log2(spectrum[length - 1]);
    c[count] = length;
    b[count] = (f32)(length - 1);
    for (i = 1; i < count + 1; i++) {
        for (j = c[i - 1]; j < c[i]; j++) {
            spectrum[j] = a[i - 1] + (a[i] - a[i - 1]) * ((f32)j - b[i - 1]) / (b[i] - b[i - 1]);
        }
    }
}
