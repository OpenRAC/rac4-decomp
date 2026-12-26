#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Text2 {
    char c[2];
} Text2;

typedef struct Msg {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 padC[0xF];
    char text[0x185];
    s32 value;
} Msg;

typedef struct Profile {
    u8 pad0[0xC];
    s32 xC;
    u8 pad10[0x4];
    s32 x14;
} Profile;

extern Profile online_session_state_pal;
extern s32 mp_lobby_state_reply_message_type[];
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_id = -1;
extern char mp_lobby_state_accept_format[];
extern char mp_lobby_state_refusal_text[];
extern void dme_my_index(s32 *, s32);
extern s32 voice_headset_is_open_pal(void);
extern s32 libc_sprintf(char *, const char *, ...);
extern void mp_message_send(Msg *);

// Builds a message for id and passes it to `mp_message_send`: with full set,
// its text is formatted from `mp_lobby_state_accept_format` with two mode letters and two values;
// otherwise it is the two-byte text at `mp_lobby_state_refusal_text`.
void mp_lobby_send_state_reply(s32 id, s32 full)
{
    Msg m;

    m.x0 = mp_lobby_state_reply_message_type[0];
    m.x4 = 1;
    m.x8 = id;
    if (full) {
        m.value = -1;
        if (mp_lobby_destination_kind == 1) {
            dme_my_index(&m.value, online_session_state_pal.xC);
        }
        libc_sprintf(m.text, mp_lobby_state_accept_format, voice_headset_is_open_pal() ? 0x2B : 0x2D,
                      online_session_state_pal.x14 == 1 ? 0x31 : 0x32, mp_lobby_id, m.value);
    } else {
        *(Text2 *)m.text = *(Text2 *)mp_lobby_state_refusal_text;
    }
    mp_message_send(&m);
}
