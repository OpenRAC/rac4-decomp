/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[8];
    vu0_q f20;
    u8 pad30[0x3EC - 0x30];
    f32 weapon_cooldown;
    u8 pad3F0[0x5F0 - 0x3F0];
    Moby *auto_aim_target;
    u8 pad5F4[0x1848 - 0x5F4];
    Moby *gun_target;
    u8 pad184C[0x25CC - 0x184C];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 is_firing;
    u8 pad265B[0x266D - 0x265B];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    void *inventory;
    u8 pad26E8[0x2F00 - 0x26E8];
    void *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
};

typedef struct {
    vu0_q muzzle_positions[6];
    vu0_q aim_direction;
    vu0_q f70;
    f32 fire_interval_timer;
    u8 pad84[4];
    Hero *owner;
    u8 pad8C[4];
    s32 f90;
    u8 pad94[4];
    s16 f98;
    s16 f9A;
    u8 pad9C[4];
    s32 fA0;
    s32 fA4;
    s32 rumble_handle;
    u8 fAC;
    u8 loaded_shots;
    u8 padAE;
    u8 shot_delay;
} MultiLauncherVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x55 - 0x21];
    u8 anim_flags;
    u8 pad56[0x74 - 0x56];
    u16 f74;
    u8 pad76[0xAC - 0x76];
    MultiLauncherVars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
};

typedef struct {
    u8 pad0[0x210];
    u16 shots_fired[8][9];
} Counts;

extern Counts match_stats;
extern u8 multi_launcher_fire_rumble[];
extern void hero_find_moby_owner(Moby *, Hero **);
extern s32 multi_launcher_get_owner(Moby *);
extern void hero_sync_remote_target(Hero *);
extern void multi_launcher_update_flare_light(Moby *);
extern s32 weapon_get_level_pal(void *, s32);
extern void weapon_set_upgraded_appearance(Moby *, s32, s32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 hero_take_weapon_message(Hero *, s32, s32, u8 *);
extern void func_00474368(Moby *, s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 timer_tick_seconds(f32 *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void rumble_stop_hero(s32, void *);
extern s32 multi_launcher_set_target_points(Moby *, vu0_q, vu0_q *);
extern void weapon_add_ammo(void *, s32, s32);
extern s32 weapon_get_stat_column(s32);
extern f32 weapon_get_fire_interval(s32);
extern s32 rumble_start(void *, void *);
extern void hero_equip_item_mobys(Hero *, s32);
extern void multi_launcher_find_aim_target(vu0_q, vu0_q);
extern s32 timer_tick_byte(u8 *);
extern void multi_launcher_fire_shot(Moby *, u8 *);

static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ vu0_q upward(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Runs a hero's six-barrel launcher: shows the loaded barrels, waits for the fire button, fires them one after the other and loads again. */
void multi_launcher_update(Moby *moby) {
    u8 shot[0x50];
    vu0_q axes[3];
    vu0_q muzzle;
    MultiLauncherVars *vars = moby->pvars;
    s32 action;
    s32 i;

    if (moby->state == 0) {
        hero_find_moby_owner(moby, &vars->owner);
    }
    if (!multi_launcher_get_owner(moby)) {
        return;
    }
    if (vars->owner->is_local == 0) {
        hero_sync_remote_target(vars->owner);
    }
    multi_launcher_update_flare_light(moby);
    weapon_set_upgraded_appearance(moby, 10, weapon_get_level_pal(vars->owner->inventory, 10));
    moby->f74 = 0;
    for (i = 0; i < vars->loaded_shots; i++) {
        moby->f74 |= 1 << i;
    }
    moby_joint_world_position_pal(moby, 0, &muzzle);
    action = hero_take_weapon_message(vars->owner, 0, 1, shot);
    switch (moby->state) {
    case 0:
        func_00474368(moby, 1, -1);
        vars->f98 = -1;
        vars->fA0 = 4;
        vars->loaded_shots = 6;
        vars->rumble_handle = -1;
        vars->f9A = 0;
        vars->f90 = 0;
        vars->fire_interval_timer = 0.0f;
        vars->fA4 = 0;
    case 1:
        if (moby->anim_flags & 2) {
            moby_set_anim(moby, 1, 3, 0.0f);
        }
        timer_tick_seconds(&vars->fire_interval_timer);
        if (vars->owner->state == 1) {
            vars->owner->methods->f3C(vars->owner, 0x1D, 0, 0, 1);
        }
        if (vars->owner->auto_aim_target != 0) {
            vars->owner->gun_target = vars->owner->auto_aim_target;
        }
        if (action == 8) {
            func_00474368(moby, 2, -1);
        } else if (action == 4) {
            sound_play_moby_pal(2, 0, moby);
        }
        if (action != 8 || vars->owner->is_firing == 0) {
            if (vars->rumble_handle >= 0) {
                rumble_stop_hero(vars->rumble_handle, vars->owner->f2F00);
                vars->rumble_handle = -1;
            }
        }
        if (moby->state != 2) {
            break;
        }
    case 2:
        if (first_frame(moby)) {
            u8 blocked;

            axes[2] = upward();
            axes[0] = vars->owner->f20;
            axes[1] = cross(axes[2], axes[0]);
            axes[0] = cross(axes[1], axes[2]);
            blocked = multi_launcher_set_target_points(moby, muzzle, axes) ^ 1;
            if (blocked) {
                weapon_add_ammo(vars->owner->inventory, 10, 1);
                func_00474368(moby, 1, -1);
                sound_play_moby_pal(3, 0, moby);
                break;
            }
            sound_play_moby_pal(0, 0, moby);
            match_stats.shots_fired[vars->owner->player_index][weapon_get_stat_column(10)]++;
            vars->fire_interval_timer = weapon_get_fire_interval(10);
            vars->f9A = 12;
            vars->rumble_handle = rumble_start(multi_launcher_fire_rumble, vars->owner->f2F00);
            vars->aim_direction = axes[0];
            moby_set_anim(moby, 2, 0, 0.0f);
            hero_equip_item_mobys(vars->owner, -1);
            multi_launcher_find_aim_target(moby->position, axes[0]);
        }
        if (timer_tick_byte(&vars->shot_delay)) {
            vars->shot_delay = 5;
            multi_launcher_fire_shot(moby, shot);
            if (timer_tick_byte(&vars->loaded_shots)) {
                func_00474368(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (first_frame(moby) && vars->owner != 0) {
            vars->fAC = vars->owner->weapon_cooldown * 0.7f;
        }
        if (timer_tick_byte(&vars->fAC)) {
            moby_set_anim(moby, 1, 12, 0.0f);
            if (vars->loaded_shots == 0) {
                vars->loaded_shots = 6;
            }
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (moby->anim_flags & 2) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
}
