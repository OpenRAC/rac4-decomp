/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"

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
    u8 pad8[0x0C];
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
} Sub200;

typedef struct {
    u8 pad0[0x11];
    u8 x11;
} Sub290;

typedef struct {
    u8 pad0[4];
    f32 x4;
    s32 x8;
} Sub3A0;

typedef struct {
    u8 pad0[0x3F8];
    u8 f3F8;
    u8 f3F9;
    u8 pad3FA[2];
    s32 path;
    u8 pad400[0x30];
    vu0_q goal;
    u8 pad440[4];
    s32 direction;
    u8 pad448[4];
    s32 f44C;
} PathShipVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 group;
    u8 pad22[0xE];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[2];
    u16 flags;
    u8 pad38[0x2C];
    u8 f64;
    u8 pad65[0x47];
    PathShipVars *vars;
    u8 padB0[0xC];
    s16 cls;
    u8 padBE[0x42];
} Moby;

extern s32 is_multiplayer;
extern s32 D_0021E718;
extern u8 path_ship_anim_sets[];
extern Moby *level_splines[];
extern Moby *moby_array;
s32 moby_group_max = 0;
extern s16 *moby_group_lists[];

extern void func_00484A60(Moby *);
extern void moby_motion_set_collision_size(Moby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(Moby *, f32, f32, f32);
extern void func_00489290(Moby *, s32);
extern void moby_motion_set_anim_sets_pal(Moby *, void *, s32);
extern void moby_reaction_vars_setup(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0056CA60(u8 *);
extern s32 rand_below_pal(s32);
extern void path_store_segment_lengths_l10(Moby *);
extern f32 path_find_nearest_position_l10(Moby *, vu0_q);
extern void func_00474368(Moby *, s32, s32);
extern void path_ship_reset_l10(Moby *, s32);

/* Sets up a ship that flies along a path: fills its movement, damage and weapon blocks, places
   its goal on its path, picks a direction of 1 or -1 (or takes a group mate's) and sets its
   first state. */
void path_ship_init_l10(Moby *moby) {
    PathShipVars *vars = moby->vars;
    Sub50 *s50;
    Sub310 *s310;
    Sub200 *s200;
    Sub290 *s290;
    Sub3A0 *s3A0;
    Moby *path;
    s16 *p;
    f32 progress;
    s32 value;

    if (is_multiplayer == 0 && (value = D_0021E718) == 1) {
        moby->f64 = 0;
    }
    value = 0x96;
    moby->f32 = value;
    moby->f30 = 0xFF;
    func_00484A60(moby);
    moby_motion_set_collision_size(moby, 1.0f, 0.5f, 2.0f, 6.0f);
    moby_motion_set_speed_params(moby, 0.040000003f, 0.040000003f, 0.14000002f, 0.14000002f, 0.080000006f, 0.080000006f, vars->f44C * 0.01f * 0.020000001f);
    moby_motion_set_turn_rates(moby, 0.041887905f, 0.041887905f, 3.4906588f);
    s50 = (Sub50 *)((u8 *)vars + 0x50);
    s50->x10 = 0.5f;
    s50->x14 = 0.5f;
    *(s32 *)((u8 *)vars + 0x50) |= 0x302;
    func_00489290(moby, 0);
    moby_motion_set_anim_sets_pal(moby, path_ship_anim_sets, 0);
    s310 = (Sub310 *)((u8 *)vars + 0x310);
    s310->x1C = 0x403;
    s310->x1A = 1;
    s310->x44 = 0;
    s200 = (Sub200 *)((u8 *)vars + 0x200);
    s200->x2C = 8;
    s200->x30 = 20;
    s200->x32 = 0;
    s200->x14 = 0;
    s200->x36 = 0;
    s200->x3C = 1;
    if (s200->max_health < 2) {
        s200->max_health = 20;
        *(f32 *)((u8 *)vars + 0x200) = (f32)*(s32 *)((u8 *)vars + 0x204);
    }
    s290 = (Sub290 *)((u8 *)vars + 0x290);
    moby_reaction_vars_setup(moby, 5, 3, 2, 4, 0xFFFF, 0xFFFF, -1, -1);
    s290->x11 = 1;
    s3A0 = (Sub3A0 *)((u8 *)vars + 0x3A0);
    s3A0->x4 = 1.0f;
    s3A0->x8 |= 4;
    moby->flags |= 0x10;
    func_L01_0056CA60((u8 *)vars + 0x3D8);
    if (!(vars->direction = rand_below_pal(2))) {
        vars->direction = -1;
    }
    path = level_splines[vars->path];
    if (path != 0) {
        path_store_segment_lengths_l10(path);
        progress = path_find_nearest_position_l10(path, moby->position);
        vars->goal = vu0_set_w(vars->goal, vu0_w_float(progress));
        for (p = moby_group_lists[moby->group];
             moby->group != 0xFF && moby->group <= moby_group_max && p != 0 && (p[-1] >= 0 || p == moby_group_lists[moby->group]);
             p++) {
            Moby *mate = (Moby *)((s32)moby_array + ((*p & 0x7FFF) << 8));

            if (mate == 0) {
                break;
            }
            if (mate->cls == 0x209A && mate->state != 0 && mate != moby && moby->vars->direction != 0) {
                vars->direction = moby->vars->direction;
            }
        }
    }
    if (vars->f3F8 != 0 && vars->f3F9 != 0) {
        func_00474368(moby, 2, 1);
    } else {
        path_ship_reset_l10(moby, 1);
    }
}
