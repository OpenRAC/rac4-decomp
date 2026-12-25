/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern const f32 voice_period_table[];
extern void voice_find_peak(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);

/* When the last chosen period is 30 samples or less and the scores near two or three times it
   are weak, replaces a lone candidate with the best later one or drops it. */
void voice_reject_short_period(f32 *scores, s32 *indices, s32 *count_ptr, s32 *chosen_ptr) {
    s32 count;
    s32 i;
    s32 last;
    s32 found;
    f32 base;
    f32 limit;
    f32 target;
    s32 idx;
    f32 val;

    count = *count_ptr;
    i = indices[count - 1];
    base = voice_period_table[i];
    last = *chosen_ptr;
    if (base <= 30.0f) {
        limit = scores[i] * 0.2f;
        found = 0;
        target = base * 2.0f;
        do {
            i++;
        } while (voice_period_table[i] < target);
        if (scores[i - 1] < limit && scores[i] < limit) {
            found = 1;
        }
        target = base * 3.0f;
        do {
            i++;
        } while (voice_period_table[i] < target);
        if (scores[i - 1] < limit && scores[i] < limit) {
            found = 1;
        }
        if (found == 1) {
            if (count == 1) {
                voice_find_peak(&scores[i], 0x4A - i, &idx, &val);
                *indices = idx + i;
            } else {
                count--;
                if (last == count) {
                    last = 0;
                }
            }
        }
    }
    *chosen_ptr = last;
    *count_ptr = count;
}
