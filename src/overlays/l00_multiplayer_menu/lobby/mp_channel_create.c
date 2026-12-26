#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char name[0x40];
    char password[0x20];
    s32 max_players;
    s32 channel_type;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpChannelSettings;

typedef struct {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x47];
    char *connection;
} MpChannelCreateLobby;

typedef struct {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 x28;
    s32 max_players;
    char name[0x40];
    char password[0x20];
    s32 channel_type;
    s32 x94;
    s32 x98;
    s32 x9C;
    s32 xA0;
} MpChannelCreateRequest;

extern MpChannelCreateLobby *mp_session;
extern u16 default_message_header[];
extern u8 mp_channel_create_callback[];
extern u8 online_session_state_short[];

void *libc_memset(void *, s32, unsigned int);
char *libc_strcpy(void *, void *);
s32 func_00146D10(void);
void text_to_utf8_n_mp(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_4_14(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback(void);
s32 net_request_check_timeout(MpChannelCreateLobby *c, s32 a);

/* Sends a request to create a channel from the given settings and waits for the reply, returning
   0 and recording a menu error on failure. Stores the new world id, or -1, in out; reply status
   -0x3CE still supplies an id. */
s32 mp_channel_create(u8 *channels, MpChannelSettings *settings, s32 *world_out) {
    MpChannelCreateRequest request;
    MpChannelCreateLobby *lobby;
    char *name;
    u8 *net;
    s32 success;
    s32 status;
    s32 error;

    lobby = mp_session;
    name = lobby->connection;
    libc_memset(&request, 0, 0xA4);
    request.header = default_message_header[0];
    libc_strcpy(request.session_key, name);
    request.x28 = func_00146D10();
    request.max_players = settings->max_players;
    request.channel_type = settings->channel_type;
    request.x94 = settings->f68;
    request.x98 = settings->f6C;
    request.x9C = settings->f70;
    request.xA0 = settings->f74;
    text_to_utf8_n_mp(request.name, settings->name, 0x40);
    text_to_utf8_n_mp(request.password, settings->password, 0x20);
    channels[0xC0] = 1;
    lobby->busy = 1;
    lobby->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_14(&request, mp_channel_create_callback, 0));
    net = online_session_state_short;
    success = 1;
    while (channels[0xC0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            lobby->error = 0x4A;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x4A;
            }
            success = 0;
            break;
        }
        lobby->in_wait_update = 1;
        net_run_wait_update_callback();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby->busy = 0;
    channels[0xC0] = 0;
    if (success != 0) {
        status = *(s32 *)(channels + 0xDC);
        if (status == -0x3DD) {
            error = 0x4B;
        } else if (status == 3 || status == 0) {
            goto skip;
        } else {
            if (settings->channel_type == 6 && status == -0x3CE) {
                goto skip;
            }
            error = 0x4A;
        }
        lobby->error = error;
        if (lobby->first_error == 0) {
            lobby->first_error = error;
        }
        success = 0;
    }
skip:
    if (world_out != 0) {
        if (success != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
            *world_out = *(s32 *)(channels + 0xE0);
        } else {
            *world_out = -1;
        }
    }
    return success;
}
