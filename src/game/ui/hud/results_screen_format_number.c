#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern char results_number_format[];
extern void libc_sprintf(void *dst, void *fmt, s32 v);

/* Formats a stat row's value as a number into its text buffer. */
void results_screen_format_number(u8 *row) {
    libc_sprintf(row + 8, results_number_format, *(s32 *)row);
}
