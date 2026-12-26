#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void walker_reset_weapons(void *object);
extern void func_L01_00520C50(s32, s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

// Resets the state byte at 0x2F3 to 0x40 and calls the state change; the first call runs only if the state was not 0x40 or 0x7F
void ridden_vehicle_end_driver_camera(void *arg0, u8 *arg1) {
    if (arg1[0x2F3] != 0x40 && arg1[0x2F3] != 0x7F) {
        func_L01_00520C50(arg1[0x2F3], 0);
    }
    *(s32 *)(arg1 + 0x308) = 0;
    arg1[0x2F3] = 0x40;
    if (multiplayer_match_mode == 0) {
        if (coop_campaign_active == 0) {
            walker_reset_weapons(arg0);
        }
    }
    moby_set_state_level(arg0, 4, -1);
}
