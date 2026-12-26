#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

s32 libc_sprintf(void *, void *, s32, s32);
extern s32 results_number_with_total_format_view[];
extern s32 results_screen_stat_total_short_view[];
#define D_0021F7C0 (D_0021F7C0_[0])
#define D_3096D0 (D_3096D0_[0])

/* Formats a stat row's value together with the word in D_003096D0 into its text buffer. */
void results_screen_format_number_with_total(u8 *row) {
    libc_sprintf(row + 8, &results_number_with_total_format, *(s32 *)row, results_screen_stat_total);
}
