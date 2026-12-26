#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char pad[0x10]; s32 error; s32 first_error; } MpLobby;
typedef struct {
    char pad0[0x199];
    u8 list_pending;
    char pad19A[0x19C - 0x19A];
    s32 list_time;
    char pad1A0[0x1B0 - 0x1A0];
    u16 list_capacity;
} Obj;

extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_send_request_4_1f();
void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern u16 default_message_header[];
extern char mp_channel_list_reply[];
MpLobby *mp_session = 0;

/* Requests the channel list, up to the list capacity, unless a request is pending. Returns 0 and
   records a menu error if the send fails. */
s32 mp_channel_request_list(Obj *channels) {
    u16 request[16];
    s32 result = 1;
    MpLobby *lobby;

    lobby = mp_session;
    if (channels->list_pending == 0) {
        request[0] = default_message_header[0];
        request[11] = 1;
        request[12] = channels->list_capacity;
        channels->list_pending = 1;
        channels->list_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_4_1f(request, mp_channel_list_reply, 0));
        if (net_get_last_result() != 0) {
            lobby->error = 0x52;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x52;
            }
            result = 0;
        }
    }
    return result;
}
