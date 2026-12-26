#include "common.h"
#include "names/resident_data.h"
typedef struct MusicState {
    char p[0x50];
    short channel0_control, channel0_pause_timer;
    char q[0x74];
    short channel3_control, channel3_pause_timer;
} MusicState;
extern MusicState music_state[];
/* Reset both limits and their counters. */
void func_00489458(void)
{
    music_state[0].channel0_control = -32768;
    music_state[0].channel0_pause_timer = 0;
    music_state[0].channel3_control = -32768;
    music_state[0].channel3_pause_timer = 0;
}
