#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 ui_ranked_list_get_time(void), libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset(s32 *, s32), gui_element_set_text(u32, const char *), gui_element_set_visible(u32, s32);
extern s32 ranked_scoreboard_widgets;
extern char ranked_scoreboard_clock_text[];
extern const char ranked_scoreboard_clock_format[], ranked_scoreboard_clock_zero_pad[], ranked_scoreboard_clock_no_pad[];
/* Writes the match time from milliseconds as minutes and seconds into element 25, hiding it when
   the time is -1. */
void ranked_scoreboard_update_clock(void)
{
    s32 milliseconds = ui_ranked_list_get_time();
    s32 minutes = milliseconds / 60000;
    s32 seconds = (milliseconds % 60000) / 1000;
    libc_sprintf(ranked_scoreboard_clock_text, ranked_scoreboard_clock_format, minutes < 10 ? ranked_scoreboard_clock_zero_pad : ranked_scoreboard_clock_no_pad, minutes, seconds < 10 ? ranked_scoreboard_clock_zero_pad : ranked_scoreboard_clock_no_pad, seconds);
    gui_element_set_text(ui_id_offset(&ranked_scoreboard_widgets, 25), ranked_scoreboard_clock_text);
    gui_element_set_visible(ui_id_offset(&ranked_scoreboard_widgets, 25), milliseconds != -1);
}
