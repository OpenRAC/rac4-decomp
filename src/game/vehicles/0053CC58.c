#include "common.h"
#include "names/game_data.h"

s32 vehicle_count = 0;
extern u8 D_345CC0[];

// Returns the table entry for arg0 when arg0 is below `vehicle_count`, otherwise NULL.
void *func_0053CC58(s32 arg0) {
    void *var_v1;

    var_v1 = NULL;
    if (arg0 < vehicle_count) {
        var_v1 = D_345CC0 + arg0 * 0x340;
    }
    return var_v1;
}
