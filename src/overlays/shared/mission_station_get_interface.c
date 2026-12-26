#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 D_00222788 = 0;
s32 mission_station_progress_interface = 0;

/* Returns the data for id 19 or 20 (probably a moby class interface) and stores its size in
   bytes, or returns 0. From rac3-decomp's func_L04_00313D88. */
s32 *mission_station_get_interface(s32 a0, s32 id, s32 *size) {
    switch (id) {
    case 19:
        *size = 12;
        return &D_00222788;
    case 20:
        *size = 8;
        return &mission_station_progress_interface;
    }
    return 0;
}
