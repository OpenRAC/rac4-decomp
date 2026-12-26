#include "common.h"
#include "names/levels.h"

extern void moby_set_mode_level(u8 *object, s8 type);

/* Calls `moby_set_mode_level` with type 0 when the moby's state is 1, 4, 5 or 6. */
void mission_station_deactivate(u8 *moby)
{
    u8 state = moby[0x20];
    if (state == 1 || state == 4 || state == 5 || state == 6)
        moby_set_mode_level(moby, 0);
}
