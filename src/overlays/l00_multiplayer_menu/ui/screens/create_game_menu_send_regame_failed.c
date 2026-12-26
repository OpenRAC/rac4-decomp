#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void mp_message_send();
extern s32 match_results_destination_message_type;
extern s8 str_regame_not_created[];

typedef struct {
    s32 message_type;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char text[0x185];
} RegameFailedMessage;

// Formats a message into a stack record and submits it.
void create_game_menu_send_regame_failed(s32 arg0) {
    RegameFailedMessage rec;

    rec.message_type = match_results_destination_message_type;
    rec.f4 = 1;
    libc_sprintf(rec.text, str_regame_not_created);
    rec.f8 = arg0;
    mp_message_send(&rec);
}
