#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u32 handle;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 state;
    s16 flags;
    u8 timer[2];
} StreamChannel;

extern void snd_queue_command_15(s32 arg0);
extern void snd_queue_command_19(s32 arg0, void *arg1, u64 arg2);
extern void snd_queue_command_2d(s32 arg0);
extern void snd_queue_command_2e(s32 arg0);
extern void snd_queue_command_30(s32 arg0, void *arg1, u64 arg2);
extern void snd_queue_command_32(s32 arg0, void *arg1, u64 arg2);
extern void snd_queue_command_4f(s32 arg0, void *arg1, u64 arg2);
extern s32 timer_tick_short(void *arg0);
extern s32 is_online_game;
extern char func_00489C90[];
extern char func_00489C88[];
extern void stream_poll_callback(void);
extern void stream_channel_position_callback(void);
extern void music_remaining_time_callback(void);

/* Per-frame update of one stream channel: stops it, pauses or resumes it, and asks the sound
   driver for its state and position. */
void stream_channel_update(StreamChannel *channel) {
    s16 status;
    u32 handle;
    u32 a;
    u64 p;

    status = channel->state;
    if (status != 9 && (handle = channel->handle) != 0 && handle != 0xFFFFFFFF) {
        if (status == 5) {
            if (handle == 0) {
                channel->state = 0;
            } else {
                snd_queue_command_15(handle);
                channel->state = 6;
            }
        } else if (status == 6) {
            if (handle == 0) {
                channel->state = 0;
            } else {
                snd_queue_command_15(handle);
            }
        }
        if (channel->handle != 0) {
            if (channel->flags & 0x8000) {
                if (!(channel->state & 0x8000)) {
                    snd_queue_command_2d(channel->handle);
                    channel->state |= 0x8000;
                }
                if (timer_tick_short(channel->timer) == 2) {
                    channel->flags = 4;
                }
            } else if (channel->state & 0x8000) {
                snd_queue_command_2e(channel->handle);
                channel->state ^= 0x8000;
            }
            if (!(channel->state & 0x8000) && channel->state != 1 && channel->state != 8 && channel->state != 9) {
                if ((u16)(channel->state - 2) >= 2) {
                    a = channel->handle;
                    channel->handle = 0xFFFFFFFF;
                    p = (u32)channel;
                    snd_queue_command_30(a, stream_channel_position_callback, p);
                    snd_queue_command_32(a, music_remaining_time_callback, p);
                    snd_queue_command_19(a, stream_poll_callback, p);
                } else if (channel->handle != 0xFFFFFFFF && channel->state == 2) {
                    snd_queue_command_4f(channel->handle, func_00489C90, (u32)channel);
                }
            } else if (is_online_game == 1 && channel->state == 8) {
                u32 b = channel->handle;
                channel->handle = 0xFFFFFFFF;
                snd_queue_command_19(b, stream_poll_callback, (u32)channel);
            }
        }
    } else if (status == 7 || channel->handle == 0) {
        channel->state = 0;
    }
    if (channel->state == 0) {
        channel->f4 = -1;
    }
}
