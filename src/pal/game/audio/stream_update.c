/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 handle;
    s16 index, volume, flags, state, pending;
    u8 padE[2];
    s16 ready;
    u8 pad12[6];
    s32 timer;
    u8 pad1C[0x5C];
} Track;

typedef struct {
    u8 pad0[7];
    u8 disabled;
    u8 pad8[0x24];
    s16 phase;
    s16 pad2E;
    s32 duration;
    s32 fade;
    s32 wait;
    s16 next;
    s16 queued;
    u8 pad40[4];
    Track current;
    Track other;
} Playback;

extern Track music_stream_channels[];
extern Playback music_state[];
extern s32 is_online_game;
f32 music_volume_scale = 1.0f;
s32 online_music_first_song = 0;
s32 online_music_song_count = 6;

extern s32 rand_int(s32, s32);
extern void music_restart_track(s32, s32, s32);
extern void music_queue_next_part(s32, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 music_start_transition(s32, s32, s32, s32);
extern void snd_queue_command_21(s32, s32, s32, s32, s32, s32, s32, s64);
extern void music_start_track(s32, s32, s32);
extern void snd_queue_command_2e(s32);
extern void snd_queue_command_21_no_callback(s32, s32, s32, s32, s32, s32);
extern void stream_channel_update(Track *);
extern void stream_poll_callback(s32, long);

/* Per-frame update of the music streams: loops or queues the current track, runs the fade and
   transition into a newly requested one, and updates both channels. */
void stream_update(void)
{
    s32 index, delta, volume;
    u32 handle;
    Track *track;

    if (music_state[0].disabled) {
        return;
    }
    if (!(music_state[0].current.pending & 0x8000) && !(music_state[0].current.state & 0x8000)) {
        if (!music_state[0].current.handle && (music_state[0].current.flags & 1) && music_state[0].next == -1) {
            if (is_online_game == 1) {
                delta = rand_int(1, online_music_song_count - 2);
                index = (music_state[0].current.index - online_music_first_song * 2 + delta * 2) % (online_music_song_count * 2) + online_music_first_song * 2;
            } else {
                index = music_state[0].current.index;
            }
            music_restart_track(index, music_state[0].current.flags, music_state[0].current.volume);
        } else if (!is_online_game && music_state[0].current.handle && music_state[0].current.handle != 0xFFFFFFFF && music_state[0].current.state == 8) {
            music_queue_next_part(music_state[0].current.index, music_state[0].current.flags, music_state[0].current.volume);
        }
    }
    if (timer_tick_pal(&music_state[0].wait) && music_state[0].next != -1 && music_state[0].phase == 0) {
        if (music_state[0].current.index != music_state[0].next) {
            if (music_state[0].queued == -1) {
                if (music_state[0].current.state & 0x8000) {
                    music_state[0].phase = 3;
                    music_state[0].current.state = 5;
                } else {
                    music_state[0].other.timer = music_state[0].fade = 12;
                    music_state[0].phase = 6;
                }
                music_state[0].wait = 250;
            } else if (music_start_transition(music_state[0].next, music_state[0].queued, music_state[0].current.flags, music_state[0].current.volume)) {
                music_state[0].wait = 350;
            }
        } else {
            music_state[0].next = -1;
        }
    }
    if (music_state[0].current.state != 9 && music_state[0].current.handle != 0xFFFFFFFF &&
        !(music_state[0].current.pending & 0x8000) && !(music_state[0].current.state & 0x8000) &&
        (music_state[0].queued == -1 || (!(music_state[0].other.pending & 0x8000) && !(music_state[0].other.state & 0x8000)))) {
        switch (music_state[0].phase) {
        case 6: {
            s32 amount;

            amount = music_state[0].current.volume;
            amount *= music_state[0].other.timer;
            amount /= music_state[0].fade;
            track = &music_state[0].current;
            handle = track->handle;
            track->handle = 0xFFFFFFFF;
            snd_queue_command_21(handle, 5, amount, 0, 0, 0, (s32)stream_poll_callback, (s32)track);
            if (timer_tick_pal(&music_state[0].other.timer)) {
                music_state[0].phase = 3;
                music_state[0].current.state = 5;
            }
            break;
        }
        case 2:
            volume = music_state[0].current.volume * (music_state[0].fade - (music_state[0].duration - music_state[0].other.timer)) / music_state[0].fade;
            if (volume <= 0 || ((music_state[0].other.state != 4 || music_state[0].other.ready == 0) && !music_state[0].other.handle) ||
                !music_state[0].current.handle) {
                music_state[0].phase = 3;
                music_state[0].current.state = 5;
            } else if (music_state[0].current.state != 9) {
                track = &music_state[0].current;
                handle = track->handle;
                track->handle = 0xFFFFFFFF;
                snd_queue_command_21(handle, 5, volume, 0, 0, 0, (s32)stream_poll_callback, (s32)track);
            }
            break;
        case 3:
            if (!music_state[0].current.state && (music_state[0].other.ready || !music_state[0].other.handle)) {
                music_start_track(music_state[0].next, music_state[0].current.flags, music_state[0].current.volume);
                music_state[0].next = -1;
                music_state[0].phase = 4;
            }
            break;
        case 4:
            if (music_state[0].current.state == 3 && (music_state[0].other.timer < music_state[0].fade || music_state[0].other.state != 4 ||
                                          (!music_state[0].other.ready && !music_state[0].other.handle))) {
                snd_queue_command_2e(music_state[0].current.handle);
                music_state[0].current.state = 4;
                music_state[0].phase = 5;
            }
            break;
        case 5:
            if (music_state[0].other.state != 4 || !music_state[0].other.ready) {
                music_state[0].phase = 0;
            }
            break;
        }
    }
    volume = (s32)(music_volume_scale * 1024.0f);
    if (music_stream_channels[0].state == 4 && music_stream_channels[0].handle != 0xFFFFFFFF) {
        snd_queue_command_21_no_callback(music_stream_channels[0].handle, 1, volume, 0, 0, 0);
    }
    stream_channel_update(music_stream_channels);
    stream_channel_update(music_stream_channels + 1);
}
