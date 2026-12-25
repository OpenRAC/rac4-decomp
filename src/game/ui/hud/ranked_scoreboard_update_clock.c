#include "common.h"
#include "names/core.h"
#include "names/game.h"
extern s32 func_00498DC8(void), libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset(s32 *, s32), gui_element_set_text(u32, const char *), gui_element_set_visible(u32, s32);
extern s32 D_00221728;
extern char D_00309664[];
extern const char D_0021F790[], D_0021F7A0[], D_0021F7A8[];
/* Writes the match time from milliseconds as minutes and seconds into element 25, hiding it when
   the time is -1. */
void ranked_scoreboard_update_clock(void)
{
    s32 milliseconds = func_00498DC8();
    s32 minutes = milliseconds / 60000;
    s32 seconds = (milliseconds % 60000) / 1000;
    libc_sprintf(D_00309664, D_0021F790, minutes < 10 ? D_0021F7A0 : D_0021F7A8, minutes, seconds < 10 ? D_0021F7A0 : D_0021F7A8, seconds);
    gui_element_set_text(ui_id_offset(&D_00221728, 25), D_00309664);
    gui_element_set_visible(ui_id_offset(&D_00221728, 25), milliseconds != -1);
}
