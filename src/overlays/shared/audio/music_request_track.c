#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct MusicTrackState {
    char p0[0x3C];
    s16 pending;
    s16 pending_param;
    char p40[0x48 - 0x40];
    s16 current;
    char p4A[0x4E - 0x4A];
    s16 f4E;
    char p50[0xC6 - 0x50];
    s16 fC6;
} MusicTrackState;

extern MusicTrackState music_state[];

/* Requests a new value for the first record of `music_state`: does nothing if it is already current
   with none pending, sets it at once when +0x4E and +0xC6 are 0, else stores it and the second
   argument as pending. The low-byte mask runs on the first argument in both branches. */
void music_request_track(s32 id, s32 param) {
    if (music_state[0].current == id && music_state[0].pending == -1) {
        return;
    }
    if (id != -1) {
        id &= 0xFF;
    }
    if (param != -1) {
        id &= 0xFF;
    }
    if (music_state[0].f4E == 0 && music_state[0].fC6 == 0) {
        music_state[0].current = id;
        return;
    }
    music_state[0].pending = id;
    music_state[0].pending_param = param;
}
