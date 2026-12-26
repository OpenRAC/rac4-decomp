#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void mp_message_send();
extern char mp_lobby_id_format[];
extern s32 mp_lobby_channel_id_message_type[];
s32 mp_lobby_channel_id = 0;

typedef struct {
    s32 message_type;
    s32 f4;
    s32 target_id;
    char fC[0xF];
    char body[0x185];
} NetMessage;

// Formats a message into a stack record and submits it.
void mp_lobby_send_channel_id(s32 arg0) {
    NetMessage rec;

    rec.message_type = mp_lobby_channel_id_message_type[0];
    rec.f4 = 1;
    rec.target_id = arg0;
    libc_sprintf(rec.body, mp_lobby_id_format, mp_lobby_channel_id);
    mp_message_send(&rec);
}
