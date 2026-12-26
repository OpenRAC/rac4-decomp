#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct MusicState {
    char p0[0x2C];
    s16 crossfade_state;
    char p2E[0x3C - 0x2E];
    s16 f3C;
    s16 f3E;
    char p40[0x44 - 0x40];
    s32 channel0_handle;
    s16 channel0_track;
    char p4A[0x4C - 0x4A];
    s16 channel0_flags;
    s16 channel0_state;
    char p50[0x6C - 0x50];
    s32 channel1_handle;
    char p70[0x74 - 0x70];
    s16 channel1_flags;
    s16 channel1_state;
    char p78[0xBC - 0x78];
    s32 channel3_handle;
    char pC0[0xC4 - 0xC0];
    s16 channel3_flags;
    s16 channel3_state;
} MusicState;

extern s32 snd_dispatch_callbacks(void);
extern void spin_wait(s32);
extern void music_request_stop(void);
extern void stream_channel_update(void *);
extern void sound_update(void);
extern MusicState music_state[];
extern s32 music_stream_channels[];
extern s32 music_stop_spin_count;
s32 music_stop_in_progress = 0;

/* Run the wait loops until the state clears, then reset the state block. */
void music_stop_and_wait(void)
{
    music_stop_in_progress = 1;
    sound_update();
    do {
        spin_wait(music_stop_spin_count);
    } while (snd_dispatch_callbacks() != 0);
    music_state[0].channel0_state = 5;
    music_request_stop();
    while (music_state[0].channel0_state != 0) {
        stream_channel_update(music_stream_channels);
        do {
            spin_wait(music_stop_spin_count);
        } while (snd_dispatch_callbacks() != 0);
    }
    music_state[0].channel0_state = 0;
    music_state[0].channel0_flags = 0;
    music_state[0].channel0_handle = 0;
    if (music_state[0].f3C != -1) {
        music_state[0].channel0_track = music_state[0].f3C;
    }
    music_state[0].channel1_state = 0;
    music_state[0].channel1_flags = 0;
    music_state[0].channel1_handle = 0;
    music_state[0].channel3_state = 0;
    music_state[0].channel3_flags = 0;
    music_state[0].channel3_handle = 0;
    music_state[0].crossfade_state = 0;
    music_state[0].f3C = -1;
    music_state[0].f3E = -1;
    music_stop_in_progress = 0;
}
