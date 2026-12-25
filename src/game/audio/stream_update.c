/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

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

extern Track D_0020698C[];
extern Playback D_00206948[];
extern s32 is_online_game;
f32 D_0021F340 = 1.0f;
s32 D_0021F348 = 0;
s32 D_0021F34C = 6;

extern s32 rand_int(s32, s32);
extern void music_restart_track(s32, s32, s32);
extern void music_queue_next_part(s32, s32, s32);
extern s32 timer_tick(s32 *);
extern s32 music_start_transition(s32, s32, s32, s32);
extern void snd_queue_command_21(s32, s32, s32, s32, s32, s32, s32, s64);
extern void music_start_track(s32, s32, s32);
extern void func_00159308(s32);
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

    if (D_00206948[0].disabled) {
        return;
    }
    if (!(D_00206948[0].current.pending & 0x8000) && !(D_00206948[0].current.state & 0x8000)) {
        if (!D_00206948[0].current.handle && (D_00206948[0].current.flags & 1) && D_00206948[0].next == -1) {
            if (is_online_game == 1) {
                delta = rand_int(1, D_0021F34C - 2);
                index = (D_00206948[0].current.index - D_0021F348 * 2 + delta * 2) % (D_0021F34C * 2) + D_0021F348 * 2;
            } else {
                index = D_00206948[0].current.index;
            }
            music_restart_track(index, D_00206948[0].current.flags, D_00206948[0].current.volume);
        } else if (!is_online_game && D_00206948[0].current.handle && D_00206948[0].current.handle != 0xFFFFFFFF && D_00206948[0].current.state == 8) {
            music_queue_next_part(D_00206948[0].current.index, D_00206948[0].current.flags, D_00206948[0].current.volume);
        }
    }
    if (timer_tick(&D_00206948[0].wait) && D_00206948[0].next != -1 && D_00206948[0].phase == 0) {
        if (D_00206948[0].current.index != D_00206948[0].next) {
            if (D_00206948[0].queued == -1) {
                if (D_00206948[0].current.state & 0x8000) {
                    D_00206948[0].phase = 3;
                    D_00206948[0].current.state = 5;
                } else {
                    D_00206948[0].other.timer = D_00206948[0].fade = 15;
                    D_00206948[0].phase = 6;
                }
                D_00206948[0].wait = 300;
            } else if (music_start_transition(D_00206948[0].next, D_00206948[0].queued, D_00206948[0].current.flags, D_00206948[0].current.volume)) {
                D_00206948[0].wait = 420;
            }
        } else {
            D_00206948[0].next = -1;
        }
    }
    if (D_00206948[0].current.state != 9 && D_00206948[0].current.handle != 0xFFFFFFFF &&
        !(D_00206948[0].current.pending & 0x8000) && !(D_00206948[0].current.state & 0x8000) &&
        (D_00206948[0].queued == -1 || (!(D_00206948[0].other.pending & 0x8000) && !(D_00206948[0].other.state & 0x8000)))) {
        switch (D_00206948[0].phase) {
        case 6: {
            s32 amount;

            amount = D_00206948[0].current.volume;
            amount *= D_00206948[0].other.timer;
            amount /= D_00206948[0].fade;
            track = &D_00206948[0].current;
            handle = track->handle;
            track->handle = 0xFFFFFFFF;
            snd_queue_command_21(handle, 5, amount, 0, 0, 0, (s32)stream_poll_callback, (s32)track);
            if (timer_tick(&D_00206948[0].other.timer)) {
                D_00206948[0].phase = 3;
                D_00206948[0].current.state = 5;
            }
            break;
        }
        case 2:
            volume = D_00206948[0].current.volume * (D_00206948[0].fade - (D_00206948[0].duration - D_00206948[0].other.timer)) / D_00206948[0].fade;
            if (volume <= 0 || ((D_00206948[0].other.state != 4 || D_00206948[0].other.ready == 0) && !D_00206948[0].other.handle) ||
                !D_00206948[0].current.handle) {
                D_00206948[0].phase = 3;
                D_00206948[0].current.state = 5;
            } else if (D_00206948[0].current.state != 9) {
                track = &D_00206948[0].current;
                handle = track->handle;
                track->handle = 0xFFFFFFFF;
                snd_queue_command_21(handle, 5, volume, 0, 0, 0, (s32)stream_poll_callback, (s32)track);
            }
            break;
        case 3:
            if (!D_00206948[0].current.state && (D_00206948[0].other.ready || !D_00206948[0].other.handle)) {
                music_start_track(D_00206948[0].next, D_00206948[0].current.flags, D_00206948[0].current.volume);
                D_00206948[0].next = -1;
                D_00206948[0].phase = 4;
            }
            break;
        case 4:
            if (D_00206948[0].current.state == 3 && (D_00206948[0].other.timer < D_00206948[0].fade || D_00206948[0].other.state != 4 ||
                                          (!D_00206948[0].other.ready && !D_00206948[0].other.handle))) {
                func_00159308(D_00206948[0].current.handle);
                D_00206948[0].current.state = 4;
                D_00206948[0].phase = 5;
            }
            break;
        case 5:
            if (D_00206948[0].other.state != 4 || !D_00206948[0].other.ready) {
                D_00206948[0].phase = 0;
            }
            break;
        }
    }
    volume = (s32)(D_0021F340 * 1024.0f);
    if (D_0020698C[0].state == 4 && D_0020698C[0].handle != 0xFFFFFFFF) {
        snd_queue_command_21_no_callback(D_0020698C[0].handle, 1, volume, 0, 0, 0);
    }
    stream_channel_update(D_0020698C);
    stream_channel_update(D_0020698C + 1);
}
