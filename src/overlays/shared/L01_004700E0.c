/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x26E4];
    s32 f26E4;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 f2F10;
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
    f32 delay;
    s32 shots;
    Moby *target;
    u8 pad68[0x38];
    Player *owner;
    s32 fA4;
    s32 fA8;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[8];
    Moby *source;
    u8 padBC[0x24];
    vu0_q velocity;
};

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Lead;

s32 D_00221914 = 0x640;

extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void func_004EA1C8(vu0_q *, vu0_q *, Player *);
extern f32 func_00548580(s32);
extern f32 func_00548550(s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_0054A7E0(s32, s32);
extern f32 func_00548478(s32, s32, s32, s32);
extern Lead *func_00476690(Moby *);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern Moby *func_L01_004289F0(vu0_q *, vu0_q *, Moby *, s32, s32 *, s32, f32, f32, u32);
extern Moby *func_L01_0042B328(vu0_q, vu0_q, Moby *, Player *, f32);
extern void func_L01_00428BB0(Moby *, s32);
extern void func_L01_00428BF0(Moby *, s32);
extern void func_L01_00428C00(Moby *, s32);

/* A direction made into a velocity. */
static __inline__ void set_velocity(vu0_q *out, vu0_q v, f32 speed)
{
    *out = v;
    *out = vu0_scale_xyz(*out, vu0_float_x(speed));
}

/* Fires one shot at the target once the delay has run out: ahead of a moving
 * target, with the owner's weapon settings, and starts the next delay. */
void func_L01_004700E0(Moby *moby)
{
    Vars *vars = moby->vars;
    vu0_q muzzle;
    vu0_q up;
    vu0_q direction;
    vu0_q velocity;
    s32 color[1];
    vu0_q aim;

    moby_joint_world_position(moby, 1, &muzzle);
    func_004EA1C8(&moby->position, &up, vars->owner);
    if (vars->delay == 0.0f && vars->f50 != 0 && vars->target != 0) {
        Lead *lead;
        Moby *shot;
        f32 delay;
        f32 speed;
        f32 damage;
        vu0_q toward;

        delay = func_00548580(9);
        delay += delay / 10.0f * alpha_mod_installed_count(vars->owner->f26E4, 9, 1);
        speed = func_00548550(9);
        aim = vars->target->position;
        lead = func_00476690(vars->target);
        if (lead != 0) {
            aim = vu0_add_xyz(aim, vu0_scale_xyz(vars->target->velocity, vu0_load_x(lead->f14)));
        }
        direction = vu0_sub_xyz(aim, muzzle);
        vu0_normalize(&direction);
        toward = direction;
        vars->direction = toward;
        set_velocity(&velocity, toward, speed);
        sound_play_class_on_moby(0, 0, moby, 0x24F8);
        damage = func_00548478(vars->owner->f26E4, 9, 0, 1);
        color[0] = 0x80000000;
        if (vars->fA4 == 0) {
            shot = func_L01_004289F0(&muzzle, &velocity, moby, 1, color, vars->owner->f2F10, 1.5f, damage, 0xFFFFFFFF);
        } else {
            shot = func_L01_0042B328(muzzle, vu0_scale_xyz(velocity, vu0_const_x(0x40A00000)), moby, vars->owner, damage * 6.0f);
        }
        if (shot != 0) {
            s32 flags;

            func_L01_00428BB0(shot, 6);
            flags = 0x800;
            if (func_0054A7E0(vars->owner->f26E4, 9) == 3) {
                flags = 0x800800;
            }
            if (func_0054A7E0(vars->owner->f26E4, 9) == 7) {
                flags |= 0x80;
            }
            if (func_0054A7E0(vars->owner->f26E4, 9) == 8) {
                flags |= 0x40;
            }
            if (func_0054A7E0(vars->owner->f26E4, 9) == 6) {
                flags |= 0x100;
            }
            if (func_0054A7E0(vars->owner->f26E4, 9) == 5) {
                flags |= 0x400;
            }
            func_L01_00428C00(shot, flags);
            func_L01_00428BF0(shot, 90);
            shot->source = moby;
        }
        vars->f40 = D_00221914;
        vars->f44 = 6;
        if (--vars->shots <= 0) {
            moby->state = 8;
        }
        if (vars->fA4 == 0) {
            vars->delay = delay;
        } else {
            vars->fA8 = 60;
            vars->delay = delay * 6.0f;
        }
    }
}
