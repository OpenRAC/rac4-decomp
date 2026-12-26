#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* Address-only markers: retail reaches both through $gp. */
s32 station_target_activation_interface = 0;
s32 station_target_progress_interface = 0;

/* PAL: from rac3-decomp's func_L01_003A4938 */
s32 *station_target_get_interface(s32 a0, s32 query, s32 *size_out) {
    switch (query) {
    case 20:
        *size_out = 8;
        return &station_target_progress_interface;
    case 19:
        *size_out = 12;
        return &station_target_activation_interface;
    }
    return 0;
}
