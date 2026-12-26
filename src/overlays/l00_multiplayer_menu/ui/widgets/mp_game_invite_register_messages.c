/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_game_invite_message_handlers = 0;
extern s32 D_00223410[];
extern s32 mp_message_type_register(s32 arg0, s32 arg1, s32 arg2);
extern void mp_message_type_allow_mode(s32 arg0, s32 arg1);

/* Creates one object from each id in the one-entry table `mp_game_invite_message_handlers`, stores it in D_00223410 and
   calls `mp_message_type_allow_mode` on it for indices 0 and 1. */
void mp_game_invite_register_messages(void) {
    s32 i;
    s32 j;
    s32 *ids = &mp_game_invite_message_handlers;
    s32 *handles = D_00223410;

    for (i = 0; i <= 0; i++) {
        handles[i] = mp_message_type_register(ids[i], 0, 0);
        for (j = 0; j < 2; j++)
            mp_message_type_allow_mode(handles[i], j);
    }
}
