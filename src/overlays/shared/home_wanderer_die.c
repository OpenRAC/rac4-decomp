/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x320];
    s32 f320;
    s32 f324;
    u8 pad328[0x34];
    f32 burst_height;
    u8 pad360[0x12B];
    u8 f48B;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern PalEffectQuad D_00222B50;
extern void moby_destroy_reward(Moby *);
extern void sound_play_moby(s32, s32, Moby *);
extern void spawn_link_release_order(s32, Moby *);
extern void spawn_link_clear(Moby *);
extern void moby_unit_disable(Moby *);
extern void moby_pool_release(Moby *);
extern void moby_set_state(Moby *, s32, s32);

/* Bursts in an effect a little above the object, releases what it holds and switches it to state 3. */
s32 home_wanderer_die(Moby *moby) {
    Vars *vars = moby->vars;

    moby_destroy_reward(moby);
    
    explosion_spawn(vu0_add_z(moby->position, vu0_load_x(vars->burst_height)), 0, 15, 15, 15, 15, 30, 3, 0.4f, 0.0f, 0.0f, 2.0f,
        0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
        0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
        D_00222B50);
    sound_play_moby(1, 0, moby);
    if (vars->f324 && vars->f320) {
        spawn_link_release_order(vars->f324, moby);
    }
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    vars->f48B = 0;
    moby_pool_release(moby);
    moby_set_state(moby, 3, -1);
    return 0;
}
