#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u32 f0;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    u8 fE[2];
} Type0;

extern void func_001587E0(s32 arg0);
extern void snd_queue_command_19(s32 arg0, void *arg1, u64 arg2);
extern void func_001592D8(s32 arg0);
extern void func_00159308(s32 arg0);
extern void snd_queue_command_30(s32 arg0, void *arg1, u64 arg2);
extern void snd_queue_command_32(s32 arg0, void *arg1, u64 arg2);
extern void snd_queue_command_4f(s32 arg0, void *arg1, u64 arg2);
extern s32 timer_tick_short(void *arg0);
extern s32 is_online_game;
extern char func_00489C88[];
extern void stream_poll_callback(void);
extern void func_00489E68(void);
extern void music_remaining_time_callback(void);

/* Per-frame update of one stream channel: stops it, pauses or resumes it, and asks the sound
   driver for its state and position. */
void stream_channel_update(Type0 *channel) {
    s16 status;
    u32 handle;
    u32 a;
    u64 p;

    status = channel->fA;
    if (status != 9 && (handle = channel->f0) != 0 && handle != 0xFFFFFFFF) {
        if (status == 5) {
            if (handle == 0) {
                channel->fA = 0;
            } else {
                func_001587E0(handle);
                channel->fA = 6;
            }
        } else if (status == 6) {
            if (handle == 0) {
                channel->fA = 0;
            } else {
                func_001587E0(handle);
            }
        }
        if (channel->f0 != 0) {
            if (channel->fC & 0x8000) {
                if (!(channel->fA & 0x8000)) {
                    func_001592D8(channel->f0);
                    channel->fA |= 0x8000;
                }
                if (timer_tick_short(channel->fE) == 2) {
                    channel->fC = 4;
                }
            } else if (channel->fA & 0x8000) {
                func_00159308(channel->f0);
                channel->fA ^= 0x8000;
            }
            if (!(channel->fA & 0x8000) && channel->fA != 1 && channel->fA != 8 && channel->fA != 9) {
                if ((u16)(channel->fA - 2) >= 2) {
                    a = channel->f0;
                    channel->f0 = 0xFFFFFFFF;
                    p = (u32)channel;
                    snd_queue_command_30(a, func_00489E68, p);
                    snd_queue_command_32(a, music_remaining_time_callback, p);
                    snd_queue_command_19(a, stream_poll_callback, p);
                } else if (channel->f0 != 0xFFFFFFFF && channel->fA == 2) {
                    snd_queue_command_4f(channel->f0, func_00489C88 + 8, (u32)channel);
                }
            } else if (is_online_game == 1 && channel->fA == 8) {
                u32 b = channel->f0;
                channel->f0 = 0xFFFFFFFF;
                snd_queue_command_19(b, stream_poll_callback, (u32)channel);
            }
        }
    } else if (status == 7 || channel->f0 == 0) {
        channel->fA = 0;
    }
    if (channel->fA == 0) {
        channel->f4 = -1;
    }
}
