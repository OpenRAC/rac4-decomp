/* cflags:  */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"
extern u64 timer_get_ticks(void);
extern long func_0012FEB0(u64, long);
extern long net_send_request_1_dc(void *, void *, int);
extern void net_set_last_result(long);
extern long net_get_last_result(void);
extern u16 default_message_header[];
extern int mp_session;
extern char mp_channel_players_reply[];
/* Requests the players of the current channel unless a request is already pending. Returns 0 and
   records a menu error if outside a channel or the send fails. */
int mp_channel_request_players(int *channels)
{
    int result = 1;
    int lobby = mp_session;
    int error;
    u16 x;
    int value = *channels;
    struct { u16 x; char pad[22]; int value; } local;
    if (value >= 0) {
        if (!*((u8 *)channels + 349)) {
            local.value = value;
            x = default_message_header[0];
            *((u8 *)channels + 349) = result;
            local.x = x;
            channels[88] = func_0012FEB0(timer_get_ticks(), 147456);
            net_set_last_result(net_send_request_1_dc(&local, mp_channel_players_reply, 0));
            if (net_get_last_result()) {
                error = 78;
                goto fail;
            }
        }
    } else {
        error = 79;
fail:
        *(int *)(lobby + 16) = error;
        if (!*(int *)(lobby + 20)) *(int *)(lobby + 20) = error;
        result = 0;
    }
    return result;
}
