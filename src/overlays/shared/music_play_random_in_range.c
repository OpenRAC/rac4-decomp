#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct MusicState {
    char p0[0x3C];
    s16 f3C;
    s16 f3E;
    char p40[0x48 - 0x40];
    s16 f48;
    char p4A[0x4E - 0x4A];
    s16 f4E;
    char p50[0xC6 - 0x50];
    s16 fC6;
} MusicState;

extern MusicState music_state[];
extern s32 func_L00_005E60D0(s32, s32);
extern void func_L00_005FEDE8(s32, s32, s32);
extern void music_request_track(s32 arg0, s32 arg1);

s32 music_random_range_start = 0;
s32 music_random_range_count = 0;

// Store a range start and length, then play the looked-up entry through one of two paths.
void music_play_random_in_range(s32 arg0, s32 arg1) {
    s32 id;

    music_random_range_start = arg0;
    music_random_range_count = arg1 - arg0 + 1;
    id = func_L00_005E60D0(arg0, arg1) * 2;
    if (music_state[0].f4E != 0) {
        music_request_track(id, -1);
    } else {
        func_L00_005FEDE8(id, 1, 0x400);
    }
}
