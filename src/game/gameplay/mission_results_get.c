#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct {
    s32 words[29];
} State;
extern State mission_stats;
extern s32 D_0021F19C, game_frame_count;
extern void fill_words(void *, s32, u32);
extern s32 current_level_challenge_count(void);
/* Fills a 116-byte record from the current mission statistics, then sets word 0 to whether
   D_0021F19C is 1, word 1 to the frame count divided by 60 (seconds) and word 7 to the completed
   challenge count of the current level. */
void mission_results_get(void *results)
{
    fill_words(results, 0, sizeof(State));
    *(State *)results = mission_stats;
    ((s32 *)results)[0] = D_0021F19C == 1;
    ((s32 *)results)[1] = game_frame_count / 60;
    ((s32 *)results)[7] = current_level_challenge_count();
}
