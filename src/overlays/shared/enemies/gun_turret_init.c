/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct TurretMobyClass {
    char _p0[0x24];
    f32 scale;
} TurretMobyClass;

typedef struct GunTurretMoby GunTurretMoby;

typedef struct GunTurretVars {
    char _p0[0x6A];
    s16 f6A;
    s16 f6C;
    char _p6E[0xE0 - 0x6E];
    u8 fE0;
    char _pE1[0xE4 - 0xE1];
    f32 fE4;
    s32 fE8;
    char _pEC[0xF0 - 0xEC];
    f32 health;
    s32 max_health;
    u8 fF8;
    char _pF9[0x104 - 0xF9];
    f32 f104;
    char _p108[0x120 - 0x108];
    u8 f120;
    char _p121;
    u8 f122;
    char _p123[0x126 - 0x123];
    u8 f126;
    char _p127[0x258 - 0x127];
    u8 f258;
    u8 f259;
    char _p25A[0x2A0 - 0x25A];
    u32 sound_handle;
    char _p2A4[0x2A8 - 0x2A4];
    s32 f2A8;
    s32 f2AC;
    s32 f2B0;
    s32 f2B4;
    char _p2B8[0x2C0 - 0x2B8];
    GunTurretMoby *companion;
    char _p2C4[0x2C8 - 0x2C4];
    s32 f2C8;
} GunTurretVars;

struct GunTurretMoby {
    char _p0[0x20];
    u8 state;
    char _p21[0x24 - 0x21];
    TurretMobyClass *moby_class;
    char _p28[0x34 - 0x28];
    u16 mode_bits;
    u16 f36;
    char _p38[0x64 - 0x38];
    u8 f64;
    char _p65[0x70 - 0x65];
    f32 scale;
    s16 f74;
    char _p76[0xAC - 0x76];
    GunTurretVars *vars;
};

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

extern void moby_set_target_flags(s32 arg0, s32 arg1);
extern void spawn_link_clear(void *arg0);
extern void moby_unit_disable(u8 *obj);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern u8 *moby_spawn(s32, s32);
extern void moby_copy_placement(void *arg0, void *arg1);
extern s32 moby_pool_release(void *object);
extern void moby_get_rgb(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void moby_set_rgb(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Sets up a new enemy, probably: only in state 0, it initializes its pvars, raises a very dark
   color to gray, spawns a companion moby 0x2007 for one variant and picks the starting state.
   Returns 1 if it did the setup. */
s32 gun_turret_init(GunTurretMoby *moby) {
    GunTurretVars *vars;
    s32 n;
    s32 color[3];

    if (moby->state != 0) {
        return 0;
    }
    vars = moby->vars;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        moby->f64 = 0;
    }
    vars->f6C = 1;
    vars->f6A = 7;
    moby_set_target_flags((s32)moby, 0x10);
    vars->f120 = 0x14;
    vars->f122 = 0xE;
    vars->f126 = 0;
    n = 10;
    if (vars->max_health >= 2) {
        n = vars->max_health;
    }
    vars->f104 = moby->scale / moby->moby_class->scale * 0.5f;
    vars->max_health = n;
    vars->health = n;
    vars->fF8 = vars->fF8 ? vars->fF8 : 3;
    vars->fE8 = 4;
    vars->fE4 = 1.5f;
    vars->fE0 = 0;
    moby->f36 |= 0x10;
    if (vars->f258 != 0) {
        spawn_link_clear(moby);
        if (vars->f259 == 0) {
            moby_unit_disable((u8 *)moby);
            moby_set_state_level((u8 *)moby, 7, -1);
        } else {
            moby_set_state_level((u8 *)moby, 8, -1);
        }
        if (vars->companion == 0) {
            vars->companion = (GunTurretMoby *)moby_spawn(0x2007, 0x80);
            if (vars->companion != 0) {
                moby_copy_placement(vars->companion, moby);
                vars->companion->scale = vars->companion->moby_class->scale * (moby->scale / moby->moby_class->scale);
            }
        }
    } else {
        spawn_link_clear(moby);
        moby_pool_release(moby);
        moby_unit_disable((u8 *)moby);
        moby_set_state_level((u8 *)moby, 9, -1);
    }
    moby->f74 = 3;
    moby_get_rgb(moby, &color[0], &color[1], &color[2]);
    if (color[0] < 0x20 && color[1] < 0x20 && color[2] < 0x20) {
        moby_set_rgb(moby, 0x60, 0x60, 0x60);
    }
    vars->f2AC = 0;
    vars->sound_handle = 0xFFFFFFFF;
    vars->f2B0 = 0;
    vars->f2B4 = 0;
    vars->f2C8 = 0;
    vars->f2A8 = 0;
    moby->mode_bits &= ~0x1000;
    return 1;
}
