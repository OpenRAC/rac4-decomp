#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x48];
    s16 channel0_track;
    s16 channel0_volume;
    s16 channel0_flags;
} MusicState;

extern void music_start_track(s16 a, s16 b, s16 c);
extern MusicState music_state_short[];
s32 music_stop_in_progress = 0;

// Stores arg0 into the record arg1 and updates its state byte at +0xA; when arg0 is 0 and the flag is clear, passes the `music_state_short` triple to `music_start_track`.
void music_started_callback(s32 arg0, s64 arg1) {
    u8 *arg1p = (u8 *)(s32)arg1;

    if (arg1p != 0) {
        *(s32 *)arg1p = arg0;
        if (arg0 != 0) {
            if (*(s16 *)(arg1p + 0xA) == 1) {
                *(s16 *)(arg1p + 0xA) = 2;
            }
        } else if (music_stop_in_progress == 0) {
            music_start_track(music_state_short[0].channel0_track, music_state_short[0].channel0_flags, music_state_short[0].channel0_volume);
        } else {
            *(s16 *)(arg1p + 0xA) = 0;
        }
    }
}
