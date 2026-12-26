/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/request_761c88.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern int mp_message_send(PalRequest761C88 *);
extern int match_results_destination_message_type;
extern char str_regame_not_created[];
/* Submit a formatted request. */
int create_game_menu_send_regame_failed(int a1)
{
    PalRequest761C88 request;
    request.word_00 = match_results_destination_message_type;
    request.word_04 = 1;
    libc_sprintf((s8 *)request.text_1b, (s8 *)str_regame_not_created);
    request.word_08 = a1;
    return mp_message_send(&request);
}
