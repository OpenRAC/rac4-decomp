#include "common.h"
#include "names/levels.h"
void turret_throw_projectile(void);
void turret_fire_lead_shot(void);
/* Action handler: on event 2 lobs a projectile when a record is linked at pvars +0x410,
   otherwise calls `turret_fire_lead_shot`. Always returns 1. */
s32 bot_throw_projectile_action(u8 *moby, s32 event) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    if (event == 2) {
        if (*(s32 *)(pvars + 0x410) != 0) turret_throw_projectile();
        else turret_fire_lead_shot();
    }
    return 1;
}
