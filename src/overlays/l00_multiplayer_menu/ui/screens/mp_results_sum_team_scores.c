#include "common.h"
#include "pal/l00_roster_001E0DF8.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern Roster match_results;

extern void libc_memset(void *, s32, s32);
extern s32 D_003D3C08[10];

// Sum the fractional parts of each roster slot's named entries into D_003D3C08.
void mp_results_sum_team_scores(void)
{
    f32 acc[10];
    s32 i;

    libc_memset(acc, 0, sizeof(acc));
    for (i = 0; i < 10; i++) {
        s32 j;
        for (j = 0; j < match_results.slots[i].count; j++) {
            s32 id = match_results.slots[i].ids[j];
            if (match_results.names[id][0] != 0) {
                f32 v = match_results.f758[id];
                acc[i] += v - (f32)(s32)v;
            }
        }
        D_003D3C08[i] = (s32)acc[i];
    }
}
