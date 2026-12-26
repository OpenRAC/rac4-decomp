/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

/* A vector in a record of its own. */
typedef struct {
    vu0_q q;
} Point;

typedef struct {
    u8 pad000[0x54];
    s32 unk54;
    u8 pad058[0x83 - 0x58];
    u8 unk83;
    u8 pad084[1];
    u8 unk85;
    u8 pad086[0x288 - 0x86];
    u8 damage;
    u8 pad289[0x440 - 0x289];
    s32 shot_timer;
    f32 speed;
    u8 pad448[0x460 - 0x448];
    f32 alpha;
    s32 color;
    s32 glow;
    f32 inverse;
    f32 size;
    f32 full_size;
    f32 full_alpha;
    s32 target;
    vu0_q spot;
    s32 wait_timer;
    s32 aim_timer;
    u8 pad498[0x4A4 - 0x498];
    s32 pause;
} Vars;

typedef struct {
    u8 pad000[0x6C8];
    s32 alive;
    u8 pad6CC[0x734 - 0x6CC];
    s32 hunters[2];
    u8 pad73C[0x788 - 0x73C];
    u32 rush;
} Group;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
} Body;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 opacity;
    Class *cls;
    u8 pad28[0x31 - 0x28];
    u8 visible;
    u8 pad32[2];
    u16 mode;
    u8 pad36[0x54 - 0x36];
    u8 anim;
    u8 anim_flags;
    u8 pad56[0x6A - 0x56];
    u16 ticks;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    void *vars;
    u8 padB0[8];
    Moby *parent;
    s16 oclass;
    u8 flags;
    u8 padBF;
    vu0_q axes[3];
};

typedef struct {
    u8 pad000[0xD0];
    vu0_q up;
} Pose;

typedef struct {
    u8 pad000[0xA0];
    vu0_q pos;
    u8 pad0B0[0x2EF0 - 0xB0];
    Pose *pose;
} Hero;

extern Hero *hero_pointers[];

extern s32 station_turret_handle_hits(Moby *);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 rand_below_pal(s32);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 station_turret_pick_spot(Moby *);
extern void moby_mover_circle_facing_point(Moby *, vu0_q, vu0_q, f32, f32);
extern s32 moby_motion_update(Moby *);
extern void moby_mover_turn_to_point_pal(Moby *, vu0_q);
extern s32 timer_tick_pal(s32 *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void straight_shot_spawn(Moby *, s32, vu0_q *, vu0_q *, s32, s32, s32, s32, f32, s32);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern s32 station_turret_line_of_fire_clear(Moby *, s32);
extern s32 rand_int_pal(s32, s32);
extern void station_turret_drop_pickups(Moby *);
extern void moby_delete_pal(Moby *);
extern void station_turret_post_update(Moby *);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->flags ^ 1) & 1) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Gives the object its size and shortens its axes to match. */
static __inline__ void stretch(Moby *moby, Vars *vars) {
    vu0_q *side;
    vu0_q *axes;

    vars->inverse = 1.0f / vars->size;
    moby->scale = moby->cls->scale * 1.875f * vars->size;
    side = moby->axes;
    *side = vu0_resize_copy(*side, vars->inverse / (vars->size * vars->size * vars->size * vars->size));
    axes = moby->axes;
    axes[1] = vu0_resize_copy(axes[1], vars->inverse / (vars->size * vars->size * vars->size));
}

/* Tints the object with the glow colour. */
static __inline__ void tint(Moby *moby, s32 color) {
    s32 b = (color >> 16) & 0xFF;
    s32 g = (color >> 8) & 0xFF;
    s32 r = color & 0xFF;

    moby_set_rgb_pal(moby, r, g, b);
}

/* The square of the distance between two points. */
static __inline__ f32 square(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q way = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones());
    return vec_x(saved[0]);
}

/* The distance between two points on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_mul(way, way)), saved);

    saved[1] = root;
    return vu0_read_x(saved[1]);
}

/* One fewer of the group hunts the object's target. */
static __inline__ void release(Moby *moby, Vars *vars) {
    Group *group = moby->parent->vars;

    if (vars->target == 0) {
        group->hunters[0]--;
    } else if (vars->target == 1) {
        group->hunters[1]--;
    }
}

/* Runs a shooter that grows out of the ground, takes a spot, aims, fires and shrinks away. */
void station_turret_update(Moby *moby) {
    Vars *vars = moby->vars;
    s32 rush;

    if (station_turret_handle_hits(moby)) {
        return;
    }
    rush = 0;
    if (moby->parent != 0) {
        rush = ((Group *)moby->parent->vars)->rush > 0;
    }
    switch (moby->state) {
    case 0:
        if (entered(moby)) {
            vars->glow = 0x80FF0000;
            moby->mode |= 0x300;
            vars->alpha = 0.0f;
            vars->size = 4.0f;
            sound_play_class_on_moby_pal(5, 0, moby, 0x2510);
        }
        vars->size = lerp_float_pal(1.0f, vars->size, 0.796f);
        stretch(moby, vars);
        vars->alpha = lerp_float_pal(1.0f, vars->alpha, 0.796f);
        moby->opacity = rand_below_pal(vars->alpha * 128.0f);
        moby->mode |= 0x800;
        vars->glow = color_mix_pal(vars->color, vars->glow, 0.796f);
        tint(moby, vars->glow);
        if (moby->ticks > 0x19) {
            vars->full_alpha = vars->alpha;
            vars->full_size = vars->size;
            moby_set_rgb_pal(moby, ((u8 *)&vars->color)[0], ((u8 *)&vars->color)[1], ((u8 *)&vars->color)[2]);
            moby->opacity = 0x80;
            moby->mode &= ~0x800;
            moby->scale = moby->cls->scale * 1.875f;
            if (rand_below_pal(2)) {
                func_00474368(moby, 1, -1);
            } else {
                func_00474368(moby, 3, -1);
            }
            moby->mode &= ~0x300;
            if (moby->anim != 0) {
                moby_set_anim(moby, 0, 8, 0.0f);
            }
        }
        break;
    case 1:
        if (entered(moby)) {
            if (vars->target == -1 && !station_turret_pick_spot(moby)) {
                func_00474368(moby, 3, -1);
            }
        }
        if (vars->target == -1) {
            if (square(vars->spot, moby->pos) < 9.0f) {
                func_00474368(moby, 3, -1);
            } else {
                vars->unk54 = 0;
                vars->unk83 = 1;
                moby_mover_circle_facing_point(moby, vars->spot, vars->spot, vars->speed, 0.18f);
            }
        } else if (!rush) {
            func_00474368(moby, 2, -1);
        } else {
            func_00474368(moby, 3, -1);
        }
        moby_motion_update(moby);
        break;
    case 2: {
        s32 lost;

        if (entered(moby)) {
            vars->shot_timer = 8;
            vars->aim_timer = 0x64;
        }
        if ((u32)vars->target >= 2) {
            func_00474368(moby, 1, -1);
            break;
        }
        if (hero_pointers[vars->target] == 0) {
            func_00474368(moby, 1, -1);
            break;
        }
        if (moby->anim != 1) {
            moby_set_anim(moby, 1, 8, 0.0f);
        }
        vars->unk85 = 2;
        moby_mover_turn_to_point_pal(moby, vu0_add_xyz(hero_pointers[vars->target]->pos, vu0_scale_xyz(hero_pointers[vars->target]->pose->up, vu0_const_x(0xBF000000))));
        moby_motion_update(moby);
        if (vars->aim_timer < 0x4B && timer_tick_pal(&vars->shot_timer)) {
            vu0_q muzzle;
            Point aim;
            f32 range;

            moby_joint_world_position_pal(moby, 0, &muzzle);
            vars->shot_timer = 8;
            aim.q = vu0_resize_at(&moby->axes[0], 0.6f);
            range = flat_distance(muzzle, hero_pointers[vars->target]->pos) + 0.025f;
            aim.q = vu0_sub_z(aim.q, vu0_float_x((vu0_lane_z(muzzle) - 507.0f - 1.5f) * 0.6f / (range)));
            straight_shot_spawn(moby, 0, &muzzle, &aim.q, 0x801, 0, 1, 0, vars->damage, 0);
            sound_play_moby_pal(0, 0, moby);
        }
        lost = 0;
        if (moby->visible == 0 || flat_distance(moby->pos, hero_pointers[vars->target]->pos) < 8.0f || !station_turret_line_of_fire_clear(moby, vars->target)) {
            lost = 1;
        }
        if (timer_tick_pal(&vars->aim_timer) || rush || lost) {
            release(moby, vars);
            vars->target = -1;
            vars->pause = 0x64;
            if (rand_below_pal(2)) {
                func_00474368(moby, 3, -1);
            } else {
                func_00474368(moby, 1, -1);
            }
        }
        break;
    }
    case 3: {
        s32 anims[5] = { 4, 7, 8, 9, 0 };

        if (moby->anim_flags & 2) {
            s32 anim = anims[rand_below_pal(5)];

            if (moby->anim != anim) {
                moby_set_anim(moby, anim, 8, 0.0f);
            }
        }
        vars->unk85 = 2;
        moby_mover_turn_to_point_pal(moby, hero_pointers[0]->pos);
        moby_motion_update(moby);
        if (entered(moby)) {
            vars->wait_timer = rand_int_pal(0x32, 0xA7);
        }
        if (timer_tick_pal(&vars->wait_timer)) {
            func_00474368(moby, 1, -1);
        }
        if (vars->target != -1) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 4:
        if (entered(moby)) {
            vars->glow = vars->color;
            moby->mode |= 0x300;
            vars->alpha = vars->full_alpha;
            vars->size = vars->full_size;
            station_turret_drop_pickups(moby);
            release(moby, vars);
            sound_play_class_on_moby_pal(7, 0, moby, 0x2510);
        }
        vars->size = (vars->size - 0.204f) / 0.796f;
        stretch(moby, vars);
        vars->alpha = (vars->alpha - 0.204f) / 0.796f;
        moby->opacity = rand_below_pal(vars->alpha * 128.0f);
        moby->mode |= 0x800;
        vars->glow = color_mix_pal(0x80FF0000, vars->glow, 0.796f);
        tint(moby, vars->glow);
        if (moby->ticks > 0x19) {
            ((Group *)moby->parent->vars)->alive--;
            moby_delete_pal(moby);
            return;
        }
        break;
    }
    station_turret_post_update(moby);
}
