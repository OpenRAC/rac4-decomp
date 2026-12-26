#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    f32 x10, x14;
} Sub50;

typedef struct {
    u8 pad0[0x1A];
    s16 x1A, x1C;
    u8 pad1E[0x26];
    f32 x44;
} Sub310;

typedef struct {
    f32 current;
    s32 maximum;
    u8 values[6];
    u8 pad0E[6];
    f32 x14;
    u8 pad18[0x14];
    s16 x2C;
    u8 pad2E[2];
    u8 x30, pad31, x32;
    u8 pad33[3];
    u8 x36;
    u8 pad37[5];
    u8 x3C, x3D;
} Sub280;

typedef struct {
    u8 pad0[4];
    f32 x4;
    s32 flags;
} Sub3F0;

extern u64 bot_anim_sets[], D_L01_00398420[];
extern s32 current_level, current_mission;
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern s32 rand_below(s32);
/* The callers pass the object in a0 to the empty callback and
 * to the lookup routines that also accept floating-point inputs. */
extern void func_L00_00710C48(u8 *);
extern void func_00484098(u8 *);
extern s32 moby_motion_attach_partner(u8 *, u8 *, s32, f32);
extern s32 moby_motion_set_collision_size(u8 *, f32, f32, f32, f32);
extern s32 moby_motion_set_speed_params(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_motion_set_turn_rates(u8 *, f32, f32, f32);
extern void moby_motion_set_anim_sets(u8 *, u64 *, u64 *);
extern void moby_reaction_vars_setup(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00569EA0(void *);
extern void bot_respawn(u8 *);
extern void bot_die(u8 *, s32);

/* Sets up a bot: creates and places its second moby, sets up its movement, animation, health and
   collision data, and spawns it or puts it in the dead state. */
void bot_init(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 **held_slot = (u8 **)(vars + 0x5F0);
    Sub50 *s50;
    Sub310 *s310;
    Sub280 *health;
    Sub3F0 *s3F0;
    s32 i;
    u8 *s200;
    u8 *s438;
    f32 half, two;

    *held_slot = moby_spawn(*(s16 *)(moby + 0xBC) == 0x246D ? 0x246A : 0x2133, 0);
    if (!*held_slot) return;
    *(vu0_q *)(*held_slot + 0x10) = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(*held_slot + 0xF0) = *(vu0_q *)(moby + 0xF0);
    *(u16 *)(*held_slot + 0x32) = *(u16 *)(moby + 0x32);
    moby_update_bounds(*held_slot);
    *(s32 *)(vars + 0x620) = -1;
    if (rand_below(2)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
        *(u16 *)(*held_slot + 0x34) |= 0x8000;
    }
    half = 0.5f;
    func_L00_00710C48(moby);
    two = 2.0f;
    func_L00_00710C48(*held_slot);
    func_00484098(moby);
    moby_motion_attach_partner(moby, *held_slot, 0, 3.1415927f);
    moby_motion_set_collision_size(moby, 1.0f, half, two, 6.0f);
    moby_motion_set_speed_params(moby, 0.00166666671f, 0.00555555569f, 0.0500000045f, 0.116666675f, 0.0666666701f, 0.0666666701f, 0.183333337f);
    moby_motion_set_turn_rates(moby, 0.00349065871f, 0.00349065871f, 0.209439531f);
    s50 = (Sub50 *)(vars + 0x50);
    s50->x10 = half;
    s50->x14 = half;
    *(s32 *)(vars + 0x50) |= 0x302;
    moby_motion_set_anim_sets(moby, bot_anim_sets, D_L01_00398420);
    s310 = (Sub310 *)(vars + 0x310);
    s310->x44 = 2.25f;
    s310->x1C = 0x403;
    s310->x1A = 7;
    health = (Sub280 *)(vars + 0x280);
    health->x2C = 8;
    health->x30 = 20;
    health->x32 = 14;
    health->x14 = two;
    health->x3C = 1;
    health->x3D = 7;
    health->x36 = 0;
    if (health->maximum < 2) {
        health->maximum = 10;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    s200 = vars + 0x200;
    s3F0 = (Sub3F0 *)(vars + 0x3F0);
    s438 = vars + 0x438;
    for (i = 0; i < 6; i++) {
        if (health->values[i] == 0) health->values[i] = 4;
    }
    moby_reaction_vars_setup(moby, 28, 8, 2, 4, 0xFFFF, 0xFFFF, -1, 9);
    s200[0x11] = 1;
    s3F0->x4 = 1.0f;
    s3F0->flags |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_00569EA0(s438);
    if (vars[0x458] && vars[0x459]) bot_respawn(moby);
    else bot_die(moby, 1);
    if ((current_level == 1 || current_level == 21) && current_mission == 20)
        *(u16 *)(moby + 0x32) = 0x100;
}
