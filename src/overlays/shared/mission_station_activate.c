/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MissionStationMoby MissionStationMoby;
struct MissionStationMoby {
    char _p0[0x20];
    u8 state;
};

s32 moby_set_mode_level(s32, s32);

/* Sets animation 1 when the moby is in state 1, 4 or 8. */
void mission_station_activate(MissionStationMoby *moby) {
    u8 state;

    state = moby->state;
    if ((state == 1) || (state == 4) || (state == 8)) {
        moby_set_mode_level(moby, 1);
    }
}
