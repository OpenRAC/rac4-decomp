#include "common.h"
#include "names/levels.h"



s32 turret_fire_lead_shot();


/* Action handler: on event 2 calls `turret_fire_lead_shot`. Always returns 1. */
s32 bot_lead_shot_action(s32 moby, s32 event) {
    if (event == 2) {
        turret_fire_lead_shot();
    }
    return 1;
}
