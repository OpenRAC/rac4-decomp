#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern f32 voice_gain_quantize_levels_view[];
#define D_001A0078 (D_001A0078_[0])

/* returns the index of the table entry nearest to the argument, scanning entries 1 to 63 */
s32 voice_quantize_gain(f32 gain) {
    f32 best;
    f32 distance;
    f32 *entry;
    s32 best_index = 0;
    s32 i = 1;

    best = gain - voice_gain_quantize_levels;
    best = best * best;
    entry = &voice_gain_quantize_levels + 1;
    do {
        distance = gain - *entry;
        distance = distance * distance;
        if (distance < best) {
            best = distance;
            best_index = i;
        }
        i++;
        entry++;
    } while (i < 0x40);
    return best_index;
}
