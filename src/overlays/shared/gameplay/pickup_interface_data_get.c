#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

/* Handles the two special message ids: stores 4 to the out-parameter and returns the matching global. */
static char pickup_reset_interface[8] = {0};
static char pickup_respawn_interface[8] = {0};

/* For the data ids 0x4027571 and 0x4027572, returns the address of the matching block and stores
   its size, 4, in the output; otherwise returns 0. */
s32 pickup_interface_data_get(s32 arg0, s32 data_id, s32 *size) {
    s32 data = 0;

    switch (data_id) {
    case 0x4027571:
        data = (s32)pickup_reset_interface;
        *size = 4;
        break;
    case 0x4027572:
        data = (s32)pickup_respawn_interface;
        *size = 4;
        break;
    }
    return data;
}
