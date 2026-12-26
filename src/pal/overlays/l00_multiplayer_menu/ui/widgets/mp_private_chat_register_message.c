#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern s32 mp_message_type_register_pal(s32, s32, s32);
extern void mp_message_type_allow_mode_pal(s32, s32);
extern s32 mp_private_message_show_and_reply(s32, void *, s32);
extern s32 mp_private_chat_message_type;
void mp_private_chat_register_message(void) {
    s32 handle = mp_message_type_register_pal((s32)mp_private_message_show_and_reply, 0, 0);
    mp_private_chat_message_type = handle;
    mp_message_type_allow_mode_pal(handle, 1);
}
