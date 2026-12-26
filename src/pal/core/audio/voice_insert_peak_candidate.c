#include "common.h"
#include "names/pal/core.h"

/* Insert a candidate in descending bin order if it meets the peak threshold. */
void voice_insert_peak_candidate(f32 *spectrum, s32 candidate, s32 *peaks, s32 *count, s32 *best)
{
    s32 index = candidate;
    s32 n = *count;
    s32 top = *best;
    s32 found = 0;
    s32 i;
    s32 pos;
    f32 low;
    f32 high;
    f32 level;

    for (i = 0; i < n; ++i) {
        if (index == peaks[i])
            found = 1;
        if (peaks[i] < index)
            break;
    }
    pos = i;
    if (!found) {
        level = spectrum[index];
        low = spectrum[peaks[0]] * 0.72f;
        high = spectrum[peaks[top]] * 0.84f;
        if ((pos == n && low <= level) || (top < pos && high <= level)) {
            for (i = n; i > pos; --i)
                peaks[i] = peaks[i - 1];
            peaks[pos] = index;
            if (high <= level)
                top = pos;
            n++;
        }
    }
    *best = top;
    *count = n;
}
