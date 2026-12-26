/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x50];
    u8 f50[0x228 - 0x50];
    f32 height;
    u8 pad22C[0x485 - 0x22C];
    u8 f485;
    u8 pad486[0x610 - 0x486];
    s16 f610;
    u8 pad612[2];
    u8 f614;
    u8 pad615[5];
    u8 f61A;
    u8 f61B;
    u8 f61C;
    u8 pad61D;
    u8 f61E;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern f32 death_height;
extern void bot_reset_mode(Moby *);
extern void bot_update_loadout_flags(Moby *);
extern void bot_set_weapon_variant_parts(Moby *);
extern void moby_update_held_moby(Moby *, void *);
extern void moby_unit_enable(Moby *);
extern void bot_apply_hover_setup(Moby *);
extern void moby_nav_target_init(Moby *, void *, s32, f32, f32);
extern void moby_set_state(Moby *, s32, s32);

/* Reset the object's state, set it up and switch it to animation 2. */
void bot_respawn(Moby *moby) {
    Vars *vars = moby->vars;

    bot_reset_mode(moby);
    vars->f610 = -1;
    vars->f61A = 0;
    vars->f61B = 0;
    vars->f61C = 0;
    vars->f61E = 0;
    vars->f485 = 0;
    if (vars->height == 0.0f) {
        f32 z = vu0_lane_z(moby->position) - 10.0f;

        vars->height = death_height < z ? death_height : z;
    }
    bot_update_loadout_flags(moby);
    bot_set_weapon_variant_parts(moby);
    moby_update_held_moby(moby, vars->f50);
    moby_unit_enable(moby);
    bot_apply_hover_setup(moby);
    moby_nav_target_init(moby, &moby->position, vars->f614 ? 0x8700 : 0x8300, 1.0f, 4.0f);
    moby_set_state(moby, 2, 2);
}
