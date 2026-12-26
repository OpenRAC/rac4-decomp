/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/screens/match_results_handle_continue_notice.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "pal/request_761c88.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sscanf(void *, const char *, ...);
extern char match_results_destination_format[];

s32 mp_next_game_channel_id_l00 = -1;
s32 mp_next_game_id_l00 = -1;

u8 D_L00_00221109 = 0;
u8 D_L00_002211D0 = 0;


/* Scan a request's text into two words; store -1 in both when the scan does not return 2. */
s32 match_results_handle_destination_notice(s32 unused, PalRequest761C88 *request) {
    s32 count;

    count = libc_sscanf(request->text_1b, match_results_destination_format, &mp_next_game_channel_id_l00, &mp_next_game_id_l00);
    if (count != 2) {
        mp_next_game_channel_id_l00 = -1;
        mp_next_game_id_l00 = -1;
    }
    D_L00_00221109 = 0;
    return 2;
}
