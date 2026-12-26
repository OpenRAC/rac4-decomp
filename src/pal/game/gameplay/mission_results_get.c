#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 words[29];
} State;
extern State mission_stats;
extern s32 D_0021F21C, game_frame_count;
extern void fill_words(void *, s32, u32);
extern s32 current_level_challenge_count(void);
void mission_results_get(void *results)
{
    fill_words(results, 0, sizeof(State));
    *(State *)results = mission_stats;
    ((s32 *)results)[0] = D_0021F21C == 1;
    ((s32 *)results)[1] = game_frame_count / 50;
    ((s32 *)results)[7] = current_level_challenge_count();
}
