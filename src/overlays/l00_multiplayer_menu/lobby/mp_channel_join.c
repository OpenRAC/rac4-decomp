#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strcpy(void *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_25(void *, void (*)(void), s32);
extern void net_forward_channel_join_reply(void);
extern void text_to_utf8_n_mp(void *, void *, s32);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern s32 mp_session_disconnect(char *);
extern s32 mp_session_connect_world(char *, void *, s32);
extern u16 default_message_header[];
extern s32 mp_session;
typedef struct { u8 pad0[0x128]; s32 channel; u8 pad12C[0x2C4 - 0x12C]; s32 dead; } MpChannelJoinNetState;
extern MpChannelJoinNetState online_session_state;

typedef struct {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 channel_id;
    char password[0x20];
    u8 pad4C[4];
} MpChannelJoinRequest;

typedef struct {
    s32 channel;
    u8 pending;
    u8 pad5[0x1B];
    s32 status;
    u8 info[4];
} Channel;

/* Asks to join a channel with an optional password and reconnects through the returned address. Returns 1 on success, else 0 with the channel id invalidated. */
s32 mp_channel_join(Channel *channel, s32 id, void *password, s32 extra) {
    MpChannelJoinRequest request;
    u8 *ctx;
    char *name;
    s32 ok;

    ctx = (u8 *)mp_session;
    name = *(char **)(ctx + 0x64);
    request.header = default_message_header[0];
    libc_strcpy(request.session_key, name);
    request.channel_id = id;
    if (password) {
        text_to_utf8_n_mp(request.password, password, 0x20);
    } else {
        request.password[0] = 0;
    }
    channel->pending = 1;
    ctx[0] = 1;
    *(s32 *)(ctx + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_25(&request, net_forward_channel_join_reply, 0));
    ok = 1;
    while (channel->pending != 0) {
        if (net_get_last_result() != 0 || online_session_state.dead != 0) {
            *(s32 *)(ctx + 0x10) = 0x4C;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4C;
            }
            ok = 0;
            break;
        }
        ctx[0x1C] = 1;
        net_run_wait_update_callback();
        ctx[0x1C] = 0;
        if (net_request_check_timeout(ctx, 1) == 0) {
            ok = 0;
            break;
        }
    }
    ctx[0] = 0;
    channel->pending = 0;
    if (ok != 0) {
        if (channel->status == -0x3DD || channel->status == -0x3D9) {
            *(s32 *)(ctx + 0x10) = 0x4D;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4D;
            }
            ok = 0;
        } else if (channel->status != 0) {
            *(s32 *)(ctx + 0x10) = 0x4C;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4C;
            }
            ok = 0;
        }
    }
    if (ok != 0 && (ok = mp_session_disconnect(name)) != 0
        && (ok = mp_session_connect_world(name, channel->info, extra)) != 0) {
        channel->channel = id;
    } else {
        channel->channel = -1;
    }
    online_session_state.channel = channel->channel;
    return ok;
}
