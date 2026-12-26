/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Class {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct Moby Moby;

typedef struct Vars {
    u8 pad0[0x2C];
    void *f2C;
    u8 pad30[0x20];
    f32 health;
    s32 max_health;
    u8 pad58[0xC];
    f32 f64;
    u8 pad68[0x18];
    u8 f80;
    u8 pad81;
    u8 f82;
    u8 pad83[3];
    u8 f86;
    u8 pad87[5];
    u8 f8C;
    u8 pad8D[0x3B];
    s32 fC8;
    u8 padCC[0x14];
    s32 fE0;
    u8 padE4[0xC];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
    u8 pad100[0xB0];
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0xF8];
    f32 f2B0;
    f32 f2B4;
    u8 pad2B8[8];
    f32 f2C0;
    u8 pad2C4[8];
    s32 f2CC;
    u8 pad2D0[0x5A];
    s16 f32A;
    u16 f32C;
    u8 pad32E[0x12];
    s32 f340;
    f32 f344;
    u8 pad348[0xC];
    f32 f354;
    u8 pad358[0x48];
    u8 f3A0;
    u8 pad3A1[3];
    f32 f3A4;
    s32 f3A8;
    u8 pad3AC[4];
    u8 f3B0[0x20];
    u8 nav_target[0x2A2];
    u8 slot;
    u8 pad673[6];
    u8 f679;
    u8 pad67A;
    u8 f67B;
    u8 pad67C[0x54];
    Moby *shadow;
    s32 f6D4;
    u8 pad6D8[8];
    vu0_q f6E0;
    u8 pad6F0[0x40];
    s32 f730;
    s32 f734;
    s32 f738;
    s32 f73C;
    s32 area;
    u8 pad744[4];
    s32 f748;
    u8 pad74C[8];
    f32 f754;
    u8 pad758[4];
    f32 f75C;
    u8 pad760[8];
    s32 f768;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class *class_;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    u16 f32_;
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x38];
    f32 scale;
    u8 pad74[0x24];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    vu0_q axes[3];
    u8 padF0[8];
    f32 yaw;
};

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[8];
    f32 yaw;
    u8 padBC[0x2E34];
    Moby *moby;
} Player;

typedef struct Squad {
    u8 pad0[8];
    s32 count;
    u8 padC[0x1C4];
    Moby *members[4];
    s32 f1E0[4];
} Squad;

typedef struct Cuboid {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

extern Player *current_hero[1];
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;
extern Cuboid *level_cuboids_l01;
s32 squad_bot_anim_sets_initialized = 0;
extern s32 squad_bot_anim_sets[];

extern void *libc_memset(void *, s32, u32);
extern Moby *moby_spawn_pal(s32, s32);
extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_set_target_flags(Moby *, s32);
extern s32 bot_skin_get_selected(s32);
extern s32 bot_model_part_get_selected(s32);
extern Squad *squad_get_pal(void);
extern void func_00484A60(Moby *);
extern void moby_motion_set_anim_sets_pal(Moby *, void *, s32);
extern s32 func_00489290(Moby *, s32);
extern void moby_motion_set_collision_size(Moby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(Moby *, f32, f32, f32);
extern void sound_stop_moby_voices(Moby *, s32);
extern void squad_bot_set_visible_part(Moby *, s32);
extern void func_L01_004A4B00(Moby *, s32);
extern void squad_bot_set_weapon_model(Moby *, s32, s32, s32);
extern void squad_bot_set_stand_point_pal(Moby *, vu0_q);
extern void moby_set_interact_record(Moby *, s32, s32, s32, s32);
extern f32 squad_bot_get_max_health(void);
extern void moby_reaction_vars_setup(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_set_anim_mask_bit(Moby *, s32, s32);
extern void nav_target_init(void *, vu0_q *, s32, f32, f32);

/* The square of the distance between two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    a = vu0_sub_xyz(a, b);
    sum[0] = vu0_sum_xy(vu0_mul(a, a));
    return vu0_read_x(sum[0]);
}

/* Whether a place is nearer to the player than another one. */
static __inline__ s32 is_nearer(vu0_q place, vu0_q other) {
    return ground_distance(other, current_hero[0]->pos) > ground_distance(place, current_hero[0]->pos);
}

/* Sets up a member of the player's squad: its slot in the squad, sizes, speeds and limits, its shadow, its weapon and the place where it starts. */
s32 squad_bot_init(Moby *moby) {
    Vars *vars = moby->vars;
    Squad *squad = squad_get_pal();
    vu0_q *pos;
    f32 height;

    if (multiplayer_match_mode == 0 && D_0021EE58 == 1 && vars->f67B == 0) {
        moby_delete_pal(moby);
        return 0;
    }
    pos = &moby->pos;
    vars->slot = squad->count;
    squad->members[vars->slot] = moby;
    squad->f1E0[vars->slot] = 0;
    squad->count++;
    moby->scale = moby->class_->scale * 1.2f;
    moby->f30 = 0xFF;
    moby->f32_ = 0xFF;
    height = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f) + 1.0f;
    moby->pos = vu0_max_z(moby->pos, vu0_float_x(height));
    moby->fBE &= 0xFB;
    moby->f36 |= 0x10;
    vars->f3A8 = 2;
    vars->f3A0 = 0;
    vars->f3A4 = 5.0f;
    moby_reaction_vars_setup(moby, 22, 7, 6, -1, 0xFFFF, 0xFFFF, -1, -1);
    vars->f2B4 = 0.15f;
    vars->f2CC = 0;
    vars->f2B0 = 0.075f;
    func_00484A60(moby);
    moby_motion_set_collision_size(moby, 1.2f, 1.0f, 4.0f, 5.0f);
    moby_motion_set_speed_params(moby, 0.028f, 0.028f, 0.14500001f, 0.6f, 0.6f, 0.6f, 0.6f);
    moby_motion_set_turn_rates(moby, 0.013962635f, 0.013962635f, 0.31415927f);
    moby_set_anim_mask_bit(moby, 8, 0);
    func_00489290(moby, 0);
    if (squad_bot_anim_sets_initialized == 0) {
        libc_memset(squad_bot_anim_sets, 0, 4);
        squad_bot_anim_sets_initialized = 1;
    }
    moby_motion_set_anim_sets_pal(moby, squad_bot_anim_sets, 0);
    vars->fE0 &= ~2;
    vars->fE0 |= 0x14004;
    vars->fE0 |= 0x40000;
    vars->fE0 |= 0x80000;
    vars->fF0 = 0.75f;
    vars->fF4 = 0.5f;
    vars->fFC = 0.0f;
    vars->fF8 = 0.0f;
    vars->f2C0 = 0.0f;
    vars->f1B4 = current_hero[0]->yaw;
    vars->f1B0 = current_hero[0]->yaw;
    moby->yaw = current_hero[0]->yaw;
    vars->f80 = 20;
    vars->f82 = 14;
    vars->max_health = squad_bot_get_max_health();
    vars->health = squad_bot_get_max_health();
    vars->f64 = 1.0f;
    vars->f86 = 0;
    vars->f8C = 1;
    vars->fC8 |= 0x11;
    moby_set_target_flags(moby, 2);
    vars->f340 = -1;
    vars->f32A = 56;
    vars->f354 = 1.75f;
    vars->f32C |= 0x400;
    vars->f2C = vars->f3B0;
    vars->f344 = 32.0f;
    moby_set_interact_record(moby, 3, 1, 1, 0);
    nav_target_init(vars->nav_target, pos, 0x8701, 1.0f, 4.0f);
    vars->f679 = vars->slot + 1;
    vars->f754 = 1.0f;
    vars->f738 = -1;
    vars->f734 = -1;
    vars->f730 = -1;
    vars->f73C = -1;
    vars->f768 = -1;
    vars->f6D4 = -1;
    vars->shadow = moby_spawn_pal(10013, 0);
    if (vars->shadow != NULL) {
        vars->shadow->owner = moby;
        vars->shadow->f32_ = moby->f32_;
        vars->shadow->mode_flags |= 6;
        vars->shadow->scale = vars->shadow->class_->scale * 1.2f;
        vars->shadow->mode_flags |= 0x41;
        vars->shadow->mode_flags &= ~0x1000;
        vars->shadow->collision = 0;
        sound_stop_moby_voices(vars->shadow, 1);
    }
    moby->vars->f75C = 0.15f;
    squad_bot_set_stand_point_pal(moby, moby->pos);
    moby->vars->f6E0 = vu0_add_xyz(moby->pos, vu0_scale_xyz(current_hero[0]->moby->axes[0], vu0_const_x(0x41200000)));
    squad_bot_set_weapon_model(moby, 2, 0, 1);
    squad_bot_set_visible_part(moby, bot_model_part_get_selected(vars->slot));
    func_L01_004A4B00(moby, bot_skin_get_selected(vars->slot));
    if (vars->f748 >= 0) {
        func_00474368(moby, 2, 5);
    } else {
        func_00474368(moby, 2, 1);
    }
    if (vars->f67B != 0) {
        func_00474368(moby, 24, 4);
    } else if (vars->area >= 0) {
        vu0_q place = level_cuboids_l01[vars->area].pos;

        if ((u8)is_nearer(place, moby->pos)) {
            moby->pos = place;
        }
    }
    return 1;
}
