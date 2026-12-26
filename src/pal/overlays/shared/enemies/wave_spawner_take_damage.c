#include "pal/moby_hit_lookup.h"
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target damage_queue[];

extern void moby_update_tint(u8 *, u8 *);
extern s32 timer_tick_short(s16 *);
extern void moby_set_tint(u8 *, s32, s32, s32);
extern void sound_play_moby_pal(s32, s32, u8 *);
extern void func_00474368(u8 *, s32, s32);

// Per-frame update of a target that can be hit: when the moby in slot +0x2C of `damage_queue` is
// this one and `moby_damage_get` reports a hit (and the cooldown at vars+0x7A is over), it restarts the
// cooldown at 8 frames, takes the hit's +0x2C (as a whole number) from the health at vars+0x50 and
// plays its reactions. When the health reaches 0 it goes to state 5. Returns 0.
s32 wave_spawner_take_damage(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    s32 damage;

    moby_update_tint(moby, vars + 0xE0);
    timer_tick_short((s16 *)(vars + 0x7A));
    if (moby[0x2C] == 0xFF || (&damage_queue[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x1800, 0);
    }
    if (hit != NULL && *(s16 *)(vars + 0x7A) == 0) {
        damage = *(f32 *)(hit + 0x2C);
        *(s16 *)(vars + 0x7A) = 8;
        *(f32 *)(vars + 0x50) -= damage;
        moby_set_tint(moby, 1, 0, 0);
        sound_play_moby_pal(1, 0, moby);
    }
    moby[0x2C] = 0xFF;
    if (*(f32 *)(vars + 0x50) <= 0.0f) {
        func_00474368(moby, 5, -1);
    }
    return 0;
}
