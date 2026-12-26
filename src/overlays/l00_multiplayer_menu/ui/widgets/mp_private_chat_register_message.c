#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_message_type_register(s32 arg0, s32 arg1, s32 arg2);
extern void mp_message_type_allow_mode(s32 arg0, s32 arg1);
extern void mp_private_message_show_and_reply(void);
extern s32 mp_private_chat_message_type;

// Registers `mp_private_message_show_and_reply` with `mp_message_type_register` and stores the handle it returns.
void mp_private_chat_register_message(void) {
    s32 temp_v0;

    temp_v0 = mp_message_type_register(mp_private_message_show_and_reply, 0, 0);
    mp_private_chat_message_type = temp_v0;
    mp_message_type_allow_mode(temp_v0, 1);
}
