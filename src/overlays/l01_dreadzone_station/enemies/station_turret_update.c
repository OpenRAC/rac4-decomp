/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *cls;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x54 - 0x36];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x6A - 0x56];
    u16 state_frames;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    void *vars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad00[0xD0];
    vu0_q fD0;
} Body;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x2EF0 - 0xB0];
    Body *moby;
} Player;

/* A colour as a word and as its parts. */
typedef union {
    s32 all;
    u8 part[4];
} Color;

/* What the object that made this one keeps. */
typedef struct {
    u8 pad000[0x6C8];
    s32 turret_count;
    u8 pad6CC[0x734 - 0x6CC];
    s32 turrets_on_hero0;
    s32 turrets_on_hero1;
    u8 pad73C[0x788 - 0x73C];
    s32 turrets_hold_fire;
} StationBossVars;

typedef struct {
    u8 pad000[0x54];
    s32 f54;
    u8 pad058[0x83 - 0x58];
    u8 f83;
    u8 pad084;
    u8 f85;
    u8 pad086[0x288 - 0x86];
    u8 shot_damage;
    u8 pad289[0x440 - 0x289];
    s32 shot_timer;
    f32 f444;
    u8 pad448[0x460 - 0x448];
    f32 opacity;
    Color color;
    s32 current_color;
    f32 inverse_size;
    f32 size;
    f32 saved_size;
    f32 saved_opacity;
    s32 target_hero;
    vu0_q spot;
    s32 idle_frames;
    s32 attack_frames;
    u8 pad498[0x4A4 - 0x498];
    s32 attack_cooldown;
} TurretVars;

extern Player *hero_pointers[];

extern s32 timer_tick(s32 *);
extern s32 color_mix(s32, s32, f32);
extern void moby_delete(Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_set_rgb(Moby *, s32, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 lerp_float(f32, f32, f32);
extern s32 moby_motion_update(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern Moby *straight_shot_spawn(Moby *, Player *, const vu0_q *, const vu0_q *, f32, s32, s32, s32, s32, s32);
extern s32 station_turret_handle_hits(Moby *);
extern void station_turret_post_update(Moby *);
extern s32 station_turret_line_of_fire_clear(Moby *, s32);
extern s32 station_turret_pick_spot(Moby *);
extern void station_turret_drop_pickups(Moby *);
extern void moby_mover_turn_to_point(Moby *, vu0_q);
extern void moby_mover_circle_facing_point(Moby *, vu0_q, vu0_q, f32, f32);

/* Sets the first flag; says whether it was clear before. */
static __inline__ s32 claim_first(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The square of the distance between two points. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}


/* A point in space. */
typedef struct {
    vu0_q q;
} Point;

/* Gives the first of a list of axes a length. */
static __inline__ void first(vu0_q *axes, f32 length) { axes[0] = vu0_resize_at(&axes[0], length); }

/* Gives the second of a list of axes a length. */
static __inline__ void second(vu0_q *axes, f32 length) { axes[1] = vu0_resize_copy(axes[1], length); }

/* Sizes the object and its axes. */
static __inline__ void set_size(Moby *moby, TurretVars *vars) {
    vars->inverse_size = 1.0f / vars->size;
    moby->scale = moby->cls->scale * 1.875f * vars->size;
    first(moby->axes, vars->inverse_size / (vars->size * vars->size * vars->size * vars->size)); second(moby->axes, vars->inverse_size / (vars->size * vars->size * vars->size));
}

/* Shows the object as solid as f460 says. */
static __inline__ void fade(Moby *moby, TurretVars *vars) {
    moby->alpha = rand_below((s32)(vars->opacity * 128.0f));
    moby->mode_flags |= 0x800;
}

/* Moves the object's colour on to another. */
static __inline__ void tint(Moby *moby, TurretVars *vars, s32 color) {
    vars->current_color = color_mix(color, vars->current_color, 0.83f);
    { s32 c = vars->current_color; s32 b = c >> 16; s32 g = c >> 8; moby_set_rgb(moby, c & 0xFF, g & 0xFF, b & 0xFF); }
}

/* Takes the object off the owner's count of those that aim at a player. */
static __inline__ void release(Moby *moby, s32 target) {
    StationBossVars *owner = moby->parent->vars;

    if (target == 0) {
        owner->turrets_on_hero0--;
    } else if (target == 1) {
        owner->turrets_on_hero1--;
    }
}

/* Runs a flying gun: grows in, looks for a player, shoots at him, idles, and shrinks away. */
void station_turret_update(Moby *moby) {
    TurretVars *vars = moby->vars;
    s32 hold_fire;

    if (station_turret_handle_hits(moby)) {
        return;
    }
    hold_fire = 0;
    if (moby->parent != NULL) {
        hold_fire = ((StationBossVars *)moby->parent->vars)->turrets_hold_fire != 0;
    }
    switch (moby->state) {
    case 0:
        if (claim_first(&moby->fBE)) {
            vars->current_color = 0x80FF0000;
            moby->mode_flags |= 0x300;
            vars->opacity = 0.0f;
            vars->size = 4.0f;
            sound_play_class_on_moby(5, 0, moby, 0x2510);
        }
        vars->size = lerp_float(1.0f, vars->size, 0.83f);
        set_size(moby, vars);
        vars->opacity = lerp_float(1.0f, vars->opacity, 0.83f);
        fade(moby, vars);
        tint(moby, vars, vars->color.all);
        if (moby->state_frames > 30) {
            vars->saved_opacity = vars->opacity;
            vars->saved_size = vars->size;
            moby_set_rgb(moby, vars->color.part[0], vars->color.part[1], vars->color.part[2]);
            moby->alpha = 0x80;
            moby->mode_flags &= 0xF7FF;
            moby->scale = moby->cls->scale * 1.875f;
            if (rand_below(2)) {
                moby_set_state(moby, 1, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
            moby->mode_flags &= 0xFCFF;
            if (moby->anim_id != 0) {
                moby_set_anim(moby, 0, 10, 0.0f);
            }
        }
        break;
    case 1:
        if (claim_first(&moby->fBE)) {
            if (vars->target_hero == -1 && !station_turret_pick_spot(moby)) {
                moby_set_state(moby, 3, -1);
            }
        }
        if (vars->target_hero == -1) {
            if (distance_squared(vars->spot, moby->position) < 9.0f) {
                moby_set_state(moby, 3, -1);
            } else {
                vars->f54 = 0;
                vars->f83 = 1;
                moby_mover_circle_facing_point(moby, vars->spot, vars->spot, vars->f444, 0.15f);
            }
        } else if (!hold_fire) {
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 3, -1);
        }
        moby_motion_update(moby);
        break;
    case 2: {
        s32 lost;

        if (claim_first(&moby->fBE)) {
            vars->shot_timer = 10;
            vars->attack_frames = 120;
        }
        if (vars->target_hero != 0 && vars->target_hero != 1) {
            moby_set_state(moby, 1, -1);
            break;
        }
        if (hero_pointers[vars->target_hero] == NULL) {
            moby_set_state(moby, 1, -1);
            break;
        }
        if (moby->anim_id != 1) {
            moby_set_anim(moby, 1, 10, 0.0f);
        }
        vars->f85 = 2;
        moby_mover_turn_to_point(moby, vu0_add_xyz(hero_pointers[vars->target_hero]->position,
                                            vu0_scale_xyz(hero_pointers[vars->target_hero]->moby->fD0, vu0_const_x(0xBF000000))));
        moby_motion_update(moby);
        if (vars->attack_frames < 90 && timer_tick(&vars->shot_timer)) {
            Point muzzle;
            Point way;

            moby_joint_world_position(moby, 0, &muzzle.q);
            vars->shot_timer = 10;
            way.q = vu0_resize_at(&moby->axes[0], 0.5f);
            {
                f32 away = distance(muzzle.q, hero_pointers[vars->target_hero]->position) + 0.025f;

                way.q = vu0_sub_z(way.q, vu0_float_x((vu0_lane_z(muzzle.q) - 507.0f - 1.5f) * 0.5f / away));
            }
            straight_shot_spawn(moby, 0, &muzzle.q, &way.q, vars->shot_damage, 0x801, 0, 1, 0, 0);
            sound_play_moby(0, 0, moby);
        }
        lost = 0;
        if (moby->f31 == 0 || distance(moby->position, hero_pointers[vars->target_hero]->position) < 8.0f
            || !station_turret_line_of_fire_clear(moby, vars->target_hero)) {
            lost = 1;
        }
        if (timer_tick(&vars->attack_frames) || hold_fire || lost) {
            release(moby, vars->target_hero);
            vars->target_hero = -1;
            vars->attack_cooldown = 120;
            if (rand_below(2)) {
                moby_set_state(moby, 3, -1);
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    }
    case 3: {
        s32 kinds[5] = {4, 7, 8, 9, 0};

        if (moby->anim_flags & 2) {
            s32 kind = kinds[rand_below(5)];

            if (moby->anim_id != kind) {
                moby_set_anim(moby, kind, 10, 0.0f);
            }
        }
        vars->f85 = 2;
        moby_mover_turn_to_point(moby, hero_pointers[0]->position);
        moby_motion_update(moby);
        if (claim_first(&moby->fBE)) {
            vars->idle_frames = rand_int(60, 200);
        }
        if (timer_tick(&vars->idle_frames)) {
            moby_set_state(moby, 1, -1);
        }
        if (vars->target_hero != -1) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 4:
        if (claim_first(&moby->fBE)) {
            vars->current_color = vars->color.all;
            moby->mode_flags |= 0x300;
            vars->opacity = vars->saved_opacity;
            vars->size = vars->saved_size;
            station_turret_drop_pickups(moby);
            release(moby, vars->target_hero);
            sound_play_class_on_moby(7, 0, moby, 0x2510);
        }
        vars->size = (vars->size - (1.0f - 0.83f)) / 0.83f;
        set_size(moby, vars);
        vars->opacity = (vars->opacity - (1.0f - 0.83f)) / 0.83f;
        fade(moby, vars);
        tint(moby, vars, 0x80FF0000);
        if (moby->state_frames > 30) {
            ((StationBossVars *)moby->parent->vars)->turret_count--;
            moby_delete(moby);
            return;
        }
        break;
    }
    station_turret_post_update(moby);
}
