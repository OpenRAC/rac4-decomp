#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void hoverbike_start_ride(void *, void *);
extern void hero_set_anim(s32, s32, s32, s32, f32);
extern void sound_play_moby_pal(s32, s32, void *);
extern void func_00474368(void *, s32, s32);

// Calls `hoverbike_start_ride`(moby, vars), then `hero_set_anim` on the +0x2B8 word of the object at
// vars + 0x170 with 0x24 and 8.0, sets the float at vars + 0x1F8 to 1.0, and calls
// `sound_play_moby_pal`(2, 0, moby) and func_00474368(moby, 4, -1).
void hoverbike_start_first_drive(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 driver = *(s32 *)(*(u8 **)(pvars + 0x170) + 0x2B8);

    hoverbike_start_ride(moby, pvars);
    hero_set_anim(driver, 0x24, 0, 0, 8.0f);
    *(f32 *)(pvars + 0x1F8) = 1.0f;
    sound_play_moby_pal(2, 0, moby);
    func_00474368(moby, 4, -1);
}
