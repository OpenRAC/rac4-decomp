#include "common.h"
#include "names/core.h"
#include "names/game.h"

/* Formats a time value (seconds) into the string buffer at row + 8 as hours, minutes and seconds. */
extern void libc_sprintf();
extern u8 D_003D1BF8[];

/* Formats a record's value, a time in seconds, as hours, minutes and seconds into its text
   buffer. */
void results_screen_format_time(s32 *row) {
    s32 seconds;

    seconds = *row;
    libc_sprintf((u8 *)row + 8, D_003D1BF8, seconds / 3600, (seconds % 3600) / 60, seconds % 60);
}
