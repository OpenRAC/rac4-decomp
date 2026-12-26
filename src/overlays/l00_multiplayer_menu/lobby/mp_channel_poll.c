#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006DA958 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

extern long timer_get_ticks(void);
extern long func_0012FEB0(long, long);
typedef struct {
    s32 world_id;
    u8 pad4[0x158];
    u8 players_enabled, players_pending;
    u8 pad15E[2];
    s32 players_time;
    u8 pad164[4];
    u8 players_refresh;
    u8 pad169[3];
    s32 players_interval;
    u8 pad170[0x28];
    u8 list_enabled, list_pending;
    u8 pad19A[2];
    s32 list_time;
    u8 pad1A0[4];
    u8 list_refresh;
    u8 pad1A5[3];
    s32 list_interval;
} ChannelLists;
s32 mp_channel_request_players(ChannelLists *);
s32 mp_channel_request_list();
/* Refreshes the player list and the channel list on their own intervals and resends a request
   that has waited more than 15000 ms. Returns the last request result, 1 if nothing was sent. */
s32 mp_channel_poll(ChannelLists *channels) {
    s32 result = 1;
    if (channels->players_enabled) {
        if (channels->players_pending == 0) {
            if (channels->players_refresh && channels->world_id >= 0) {
                s32 t = func_0012FEB0(timer_get_ticks(), 0x24000);
                s32 ok = 1;
                if (channels->players_time >= 0 && t - channels->players_time < channels->players_interval) {
                    ok = 0;
                }
                if (ok) {
                    result = mp_channel_request_players(channels);
                }
            }
        } else if (channels->world_id >= 0) {
            if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - channels->players_time > 15000) {
                channels->players_pending = 0;
                mp_channel_request_players(channels);
                result = 0;
            }
        }
    }
    if (channels->list_enabled) {
        if (channels->list_pending == 0) {
            if (channels->list_refresh) {
                s32 t = func_0012FEB0(timer_get_ticks(), 0x24000);
                s32 ok = 1;
                if (channels->list_time >= 0) {
                    if (t - channels->list_time < channels->list_interval) {
                        ok = 0;
                    }
                }
                if (ok) {
                    result = mp_channel_request_list(channels);
                }
            }
        } else {
            if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - channels->list_time > 15000) {
                channels->list_pending = 0;
                mp_channel_request_list(channels);
                result = 0;
            }
        }
    }
    return result;
}
