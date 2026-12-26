#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void mp_message_send();
extern char mp_lobby_id_format[];
extern s32 mp_lobby_slots[];
extern s32 mp_lobby_destination_request_message_type[];
s32 mp_lobby_id = 0;

typedef struct {
    s32 message_type;
    s32 f4;
    s32 target_id;
    char fC[0xF];
    char body[0x185];
} NetMessage;

/* Asks the leader of the lobby for the destination: sends it the id of the lobby. */
void mp_lobby_send_destination_request(void) {
    NetMessage rec;

    rec.message_type = mp_lobby_destination_request_message_type[0];
    rec.f4 = 1;
    rec.target_id = mp_lobby_slots[0];
    libc_sprintf(rec.body, mp_lobby_id_format, mp_lobby_id);
    mp_message_send(&rec);
}
