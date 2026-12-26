/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct StationScreenMoby {
    char pad0[0x20];
    u8 state;
} StationScreenMoby;

extern StationScreenMoby *D_0021EBD0[];
#define D_0021EBD0 (D_0021EBD0[0])

/* Returns whether the moby at D_0021EBD0 is in state 0x10. */
s32 station_screen_is_mission_chosen(void) {
    return D_0021EBD0->state == 0x10;
}
