/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void func_00778C30(void *);
extern s32 mp_channel_create(void *, void *, s32 *);
extern s32 mp_channel_join(void *, s32, s32, s32);
extern void mp_channel_settings_init(void *, s32, s32, s32);
extern s32 mp_channel_request_list(void *p);
extern s32 mp_channel_filter_game_chat(void *arg0);
extern s32 mp_channel_name_parse(void *unused, u8 *text, s32 *out1, s32 *out2);
extern s32 mp_session[];

/* Joins a game chat channel: filters to type 6, lists the channels and joins the first with
   fewer than 0xAE players, or creates and joins the next numbered one. Returns 0 on failure. */
s32 mp_channel_join_game_chat(u8 *channels, s32 *world_out) {
    s32 settings[35];
    u8 *lobby;
    u8 *net_wait;
    u8 *channel;
    u8 *page;
    s32 *tp;
    s32 t0;
    s32 i;
    s32 next_number;
    s32 success;
    s32 create_number;
    s32 v1;
    s32 off;

    lobby = (u8 *)mp_session[0];
    success = 1;
    lobby[0] = 1;
    net_wait = *(u8 **)(lobby + 0x44);
    *(s32 *)(lobby + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    t0 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    while (channels[0x199] != 0 && net_wait[0x20] != 0 && channels[0x15D] != 0) {
        net_run_wait_update_callback();
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - t0 >= 0x3A99) {
            success = 0;
            goto waited;
        }
    }
waited:
    if (success != 0) {
        success = mp_channel_filter_game_chat(channels);
        if (success != 0) {
            success = mp_channel_request_list(channels);
            if (success != 0) {
                t0 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
                while (channels[0x199] != 0) {
                    net_run_wait_update_callback();
                    if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - t0 >= 0x3A99) {
                        success = 0;
                        break;
                    }
                }
                create_number = 0;
                if (success != 0) {
                    v1 = *(s32 *)(channels + 0x1AC);
                    next_number = 1;
                    page = NULL;
                    if (v1 >= 0) {
                        off = v1 * 0xC + 0x1B4;
                        page = channels + off;
                    }
                    if (page != NULL && *(s32 *)(page + 4) > 0) {
                        success = 0;
                        if (*(s32 *)(page + 4) > 0) {
                            for (i = 0; i < *(s32 *)(page + 4); i++) {
                                channel = (*(u8 ***)(page + 8))[i];
                                mp_channel_name_parse(channels, channel + 0x40, &settings[32], &settings[33]);
                                if (settings[32] >= next_number) {
                                    next_number = settings[32] + 1;
                                }
                                if (*(u16 *)(channel + 0x20) < 0xAE) {
                                    success = mp_channel_join(channels, *(s32 *)(channel + 0x1C), 0, 0);
                                    break;
                                }
                            }
                        }
                        if (success == 0) {
                            create_number = next_number;
                            success = 1;
                        }
                    } else {
                        create_number = 1;
                    }
                    if (create_number != 0) {
                        mp_channel_settings_init(settings, 6, create_number, 0);
                        tp = (world_out != NULL) ? world_out : &settings[34];
                        if (mp_channel_create(channels, settings, tp) != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
                            mp_channel_join(channels, *tp, 0, 0);
                        }
                    }
                }
            }
        }
    }
    func_00778C30(channels);
    lobby[0] = 0;
    return success;
}
