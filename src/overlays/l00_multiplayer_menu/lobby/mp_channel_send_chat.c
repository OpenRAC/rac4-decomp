#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern void libc_strcpy(void *, void *);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_23();
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern u16 default_message_header[];
extern u8 *mp_session;

typedef struct {
    u16 header;
    char f2[0x13];
    char session_key[0x13];
    s32 f28;
    s32 f2C;
    char text[0x40];
} MpChannelChatRequest;

/* Sends a 64-byte chat text to the channel. Returns 0 and records error 0x53 if the send fails. */
s32 mp_channel_send_chat(s32 a0, s32 text) {
    MpChannelChatRequest request;
    s32 ok = 1;
    u8 *lobby = mp_session;
    void *name = *(void **)(lobby + 0x64);
    request.header = default_message_header[0];
    libc_strcpy(request.session_key, name);
    request.f2C = -1;
    request.f28 = 0;
    text_to_utf8_n_mp(request.text, text, 0x40);
    net_set_last_result(net_send_request_4_23(&request));
    if (net_get_last_result() != 0) {
        *(s32 *)(lobby + 0x10) = 0x53;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = 0x53;
        }
        ok = 0;
    }
    return ok;
}
