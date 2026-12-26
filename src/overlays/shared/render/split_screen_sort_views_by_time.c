/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern f32 view_time_left[];

/* Writes the indices of the first view_count views into out, ordered by ascending leftover time. It
   overwrites each taken time with 1000000. */
void split_screen_sort_views_by_time(s32 view_count, s32 *order) {
    s32 i, j, best;
    f32 best_time;
    for (i = 0; i < view_count; i++) {
        best = -1;
        best_time = 1000000.0f;
        for (j = 0; j < view_count; j++) {
            f32 time = view_time_left[j];
            if (time < best_time) {
                best_time = time;
                best = j;
            }
        }
        order[i] = best;
        view_time_left[best] = 1000000.0f;
    }
}
