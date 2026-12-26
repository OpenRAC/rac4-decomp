#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 level_progress_short[];
extern u8 results_listed_completion_ids[];
typedef struct { u64 q0; u64 q1; } __attribute__((packed)) Type2;

// Copies the 16-byte block at `results_listed_completion_ids` to the stack and counts its four words whose record in `level_progress_short` has a nonzero flag.
s32 results_count_four_listed_completions(void) {
    Type2 copy;
    int *p;
    int n;
    int w;
    int count;
    int next;
    int stride;

    copy = *(Type2 *)results_listed_completion_ids;
    stride = 12;
    count = 0;
    p = (int *)&copy;
    n = 3;
    do {
        w = *p;
        next = count + 1;
        p++;
        n--;
        count = (level_progress_short[w * stride + 9] != 0) ? next : count;
    } while (n >= 0);
    return count;
}
