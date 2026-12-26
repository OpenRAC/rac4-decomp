#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 match_results[];

/* Turns the sign of `match_results` round. */
void match_results_on_score_posted(void) {
    match_results[0] = -match_results[0];
}
