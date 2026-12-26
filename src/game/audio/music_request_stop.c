#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x50];
    u16 channel0_control;
    u8 pad52[0x26];
    u16 channel1_control;
    u8 pad7A[0x4E];
    u16 channel3_control;
} MusicState;

extern MusicState music_state_short;

// Loads the 0x4 marker into three u16 fields of `music_state_short`. The stores are written
// in the order the compiler emits them from (it emits the last one first).
void music_request_stop(void) {
    music_state_short.channel0_control = 4;
    music_state_short.channel3_control = 4;
    music_state_short.channel1_control = 4;
}
