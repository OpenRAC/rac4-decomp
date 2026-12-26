#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 vehicle_count = 0;
extern u8 vehicle_list_short[];

// Returns the table entry for arg0 when arg0 is below `vehicle_count`, otherwise NULL.
void *vehicle_get(s32 arg0) {
    void *var_v1;

    var_v1 = NULL;
    if (arg0 < vehicle_count) {
        var_v1 = vehicle_list_short + arg0 * 0x340;
    }
    return var_v1;
}
