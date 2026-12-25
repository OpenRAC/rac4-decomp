#include "common.h"
#include "names/game.h"

/* Moves an index by step within a list of count entries, wrapping around when wrap is set and
   stopping at the ends otherwise. Returns the new index. */
s32 step_index(s32 *count, s32 index, s32 step, s32 wrap)
{
    if (wrap != 0) {
        index = (index + step + *count) % *count;
    } else {
        index += step;
        if (step < 0) {
            if (index < 0) {
                index = 0;
            }
        } else {
            s32 last = *count - 1;
            if (last < index) {
                index = last;
            }
        }
    }
    return index;
}
