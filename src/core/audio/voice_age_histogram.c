#include "common.h"
#include "names/core.h"
typedef struct {
    f32 *values;
    u32 unknown4;
    s16 counter;
    u16 unknownA;
} DampingState;
/* Decays every histogram bin slightly until the age counter reaches 85. */
void voice_age_histogram(DampingState *histogram)
{
    if (histogram->counter < 85) {
        s16 i;
        for (i = 0; i < 33; i++)
            histogram->values[i] *= 0.9919999837875366f;
    } else {
        histogram->counter = 84;
    }
    histogram->counter = (s16)((u32)(u16)histogram->counter + 1u);
}
