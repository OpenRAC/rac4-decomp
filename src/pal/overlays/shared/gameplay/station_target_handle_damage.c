#include "pal/moby_hit_lookup.h"
#include "dreadzone_station_target.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern void moby_update_tint(u8 *, u8 *);
extern s32 timer_tick_short(s16 *);
extern void moby_set_tint(u8 *, s32, s32, s32);

// Like `wave_spawner_take_damage` for a target that can be switched off: unless `station_target_is_destroyed` says so
// or the byte at vars+0xF4 is 0 (then flag 0x1000 is cleared), it sets flag 0x1000 and, on a hit
// from the moby in slot +0x2C of `hit_records`, restarts a 4-frame cooldown and takes the hit's +0x2C
// (as a whole number) from the health at vars+0x50. Returns 0.
s32 station_target_handle_damage(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *damage_record;
    s32 damage;

    moby_update_tint(moby, vars + 0xE0);
    if (station_target_is_destroyed((DreadzoneTarget *)moby) != 0 || vars[0xF4] == 0) {
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        return 0;
    }
    *(u16 *)(moby + 0x34) |= 0x1000;
    timer_tick_short((s16 *)(vars + 0x7A));
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        damage_record = NULL;
    } else {
        damage_record = moby_damage_get(moby, 0x1800, 0);
    }
    if (damage_record != NULL && *(s16 *)(vars + 0x7A) == 0) {
        damage = *(f32 *)(damage_record + 0x2C);
        *(s16 *)(vars + 0x7A) = 4;
        *(f32 *)(vars + 0x50) -= damage;
        moby_set_tint(moby, 1, 0, 0);
    }
    moby[0x2C] = 0xFF;
    return 0;
}
