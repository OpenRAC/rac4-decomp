#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 hover_moby_anim_sets[];

extern void hover_moby_init_drift_angles(u8 *);
extern void func_00484098(u8 *);
extern void moby_motion_set_collision_size(u8 *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(u8 *, f32, f32, f32);
extern void moby_motion_set_anim_sets(u8 *, void *, s32);
extern void moby_reaction_vars_setup(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00569EA0(u8 *);
extern void flying_enemy_respawn(u8 *);
extern void flying_enemy_retire(u8 *, s32);

typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
} Sub50;

typedef struct {
    u8 pad0[0x1A];
    s16 x1A;
    s16 x1C;
    u8 pad1E[0x26];
    s32 x44;
} Sub310;

typedef struct {
    f32 health;
    s32 max_health;
    u8 x8[4];
    u8 pad0C[8];
    s32 x14;
    u8 pad18[0x14];
    s16 x2C;
    u8 pad2E[2];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[3];
    u8 x36;
    u8 pad37[5];
    u8 x3C;
} HealthVars;

typedef struct {
    u8 pad0[0x11];
    u8 x11;
} Sub200;

typedef struct {
    u8 pad0[4];
    f32 x4;
    s32 x8;
} Sub3A0;

/* Sets up the pvars of a moving, damageable moby: motion limits, animation sets, health from its
   maximum and targeting values, then picks its starting behavior. */
void hover_moby_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Sub50 *s50;
    Sub310 *s310;
    HealthVars *s280;
    Sub200 *s200;
    Sub3A0 *s3A0;

    *(s32 *)(vars + 0x610) = 0;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        moby[0x64] = 0;
    }
    hover_moby_init_drift_angles(moby);
    func_00484098(moby);
    moby_motion_set_collision_size(moby, 1.0f, 0.5f, 2.0f, 6.0f);
    moby_motion_set_speed_params(moby, 0.0013888889f, 0.0013888889f, 0.083333336f, 0.116666675f, 0.06666667f, 0.06666667f, 0.23333335f);
    moby_motion_set_turn_rates(moby, 0.0034906587f, 0.0034906587f, 0.20943953f);
    s50 = (Sub50 *)(vars + 0x50);
    s50->x10 = 3.0f;
    s50->x14 = 3.0f;
    *(s32 *)(vars + 0x50) |= 0x302;
    moby_motion_set_anim_sets(moby, hover_moby_anim_sets, 0);
    s310 = (Sub310 *)(vars + 0x310);
    s310->x1C = 0x403;
    s310->x1A = 7;
    s310->x44 = 0;
    s280 = (HealthVars *)(vars + 0x280);
    s280->x2C = 8;
    s280->x30 = 20;
    s280->x32 = 0;
    s280->x14 = 0;
    s280->x36 = 0;
    s280->x3C = 1;
    if (s280->max_health < 2) {
        s280->max_health = 20;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    if (s280->x8[0] < 2) {
        s280->x8[3] = 1;
        s280->x8[0] = 1;
        s280->x8[2] = 1;
        s280->x8[1] = 2;
    }
    s200 = (Sub200 *)(vars + 0x200);
    moby_reaction_vars_setup(moby, 9, 4, 5, -1, 0xFFFF, 0xFFFF, 10, -1);
    s200->x11 = 1;
    s3A0 = (Sub3A0 *)(vars + 0x3A0);
    s3A0->x4 = 25.0f;
    s3A0->x8 |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_00569EA0(vars + 0x3E8);
    if (vars[0x408] != 0 && vars[0x409] != 0) {
        flying_enemy_respawn(moby);
    } else {
        flying_enemy_retire(moby, 1);
    }
}
