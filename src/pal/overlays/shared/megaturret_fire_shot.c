/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 player_index;
} Player;

typedef struct Moby Moby;

typedef struct {
    vu0_q direction;
    u8 pad10[0x30];
    s32 f40;
    s32 f44;
    u8 pad48[8];
    s32 f50;
    u8 pad54[8];
    f32 fire_delay;
    s32 shot_count;
    Moby *target;
    u8 pad68[0x38];
    Player *owner;
    s32 fA4;
    s32 fA8;
} MegaTurretVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    MegaTurretVars *vars;
    u8 padB0[8];
    Moby *source;
    u8 padBC[0x24];
    vu0_q velocity;
};

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Lead;

s32 weapon9_lob_shot_life_frames = 0x640;

extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void up_vector_at(vu0_q *, vu0_q *, Player *);
extern f32 weapon_get_fire_interval(s32);
extern f32 weapon_get_shot_speed(s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern Lead *moby_get_damage_vars_pal(Moby *);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern Moby *shot_spawn(vu0_q *, vu0_q *, Moby *, s32, s32 *, s32, f32, f32, u32);
extern Moby *tracer_spawn(vu0_q, vu0_q, Moby *, Player *, f32);
extern void shot_set_kind_pal(Moby *, s32);
extern void shot_set_life_pal(Moby *, s32);
extern void shot_set_flags_pal(Moby *, s32);

/* A direction made into a velocity. */
static __inline__ void set_velocity(vu0_q *out, vu0_q v, f32 speed)
{
    *out = v;
    *out = vu0_scale_xyz(*out, vu0_float_x(speed));
}

/* Fires one shot at the target once the delay has run out: ahead of a moving
 * target, with the owner's weapon settings, and starts the next delay. */
void megaturret_fire_shot(Moby *moby)
{
    MegaTurretVars *vars = moby->vars;
    vu0_q muzzle;
    vu0_q up;
    vu0_q direction;
    vu0_q velocity;
    s32 color[1];
    vu0_q aim;

    moby_joint_world_position_pal(moby, 1, &muzzle);
    up_vector_at(&moby->position, &up, vars->owner);
    if (vars->fire_delay == 0.0f && vars->f50 != 0 && vars->target != 0) {
        Lead *lead;
        Moby *shot;
        f32 delay;
        f32 speed;
        f32 damage;
        vu0_q toward;

        delay = weapon_get_fire_interval(9);
        delay += delay / 10.0f * alpha_mod_installed_count(vars->owner->inventory, 9, 1);
        speed = weapon_get_shot_speed(9);
        aim = vars->target->position;
        lead = moby_get_damage_vars_pal(vars->target);
        if (lead != 0) {
            aim = vu0_add_xyz(aim, vu0_scale_xyz(vars->target->velocity, vu0_load_x(lead->f14)));
        }
        direction = vu0_sub_xyz(aim, muzzle);
        vu0_normalize(&direction);
        toward = direction;
        vars->direction = toward;
        set_velocity(&velocity, toward, speed);
        sound_play_class_on_moby_pal(0, 0, moby, 0x24F8);
        damage = weapon_get_level_value(vars->owner->inventory, 9, 0, 1);
        color[0] = 0x80000000;
        if (vars->fA4 == 0) {
            shot = shot_spawn(&muzzle, &velocity, moby, 1, color, vars->owner->player_index, 1.5f, damage, 0xFFFFFFFF);
        } else {
            shot = tracer_spawn(muzzle, vu0_scale_xyz(velocity, vu0_const_x(0x40A00000)), moby, vars->owner, damage * 6.0f);
        }
        if (shot != 0) {
            s32 flags;

            shot_set_kind_pal(shot, 6);
            flags = 0x800;
            if (weapon_get_omega_mod(vars->owner->inventory, 9) == 3) {
                flags = 0x800800;
            }
            if (weapon_get_omega_mod(vars->owner->inventory, 9) == 7) {
                flags |= 0x80;
            }
            if (weapon_get_omega_mod(vars->owner->inventory, 9) == 8) {
                flags |= 0x40;
            }
            if (weapon_get_omega_mod(vars->owner->inventory, 9) == 6) {
                flags |= 0x100;
            }
            if (weapon_get_omega_mod(vars->owner->inventory, 9) == 5) {
                flags |= 0x400;
            }
            shot_set_flags_pal(shot, flags);
            shot_set_life_pal(shot, 75);
            shot->source = moby;
        }
        vars->f40 = (weapon9_lob_shot_life_frames * 5 + 2) / 6;
        vars->f44 = 5;
        if (--vars->shot_count <= 0) {
            moby->state = 8;
        }
        if (vars->fA4 == 0) {
            vars->fire_delay = delay;
        } else {
            vars->fA8 = 50;
            vars->fire_delay = delay * 6.0f;
        }
    }
}
