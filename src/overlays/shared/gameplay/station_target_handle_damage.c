#include "dreadzone_station_target.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target hit_records[];

extern void moby_update_tint(u8 *, u8 *);
extern s32 timer_tick_short(s16 *);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern void moby_set_tint(u8 *, s32, s32, s32);

/* Updates the target's tint and hit handling: while it is active and not destroyed, takes a
   hit's damage from its health at pvars+0x50, with a 5 frame cooldown between hits. Always
   returns 0. */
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
        *(s16 *)(vars + 0x7A) = 0x5;
        *(f32 *)(vars + 0x50) -= damage;
        moby_set_tint(moby, 1, 0, 0);
    }
    moby[0x2C] = 0xFF;
    return 0;
}
