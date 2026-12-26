/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 index;
    s32 owner;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 damage_multiplier;
} Player;

/* The class of an object. */
typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x46 - 0x14];
    u8 kind;
} Class;

/* The state of a shot. */
typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    Moby *attached_moby;
    Moby *f34;
    u8 pad38[8];
    vu0_q velocity;
    f32 f50;
    f32 f54;
    u8 pad58[8];
    vu0_q position;
    vu0_q f70;
    vu0_q f80;
    Player *owner;
    Moby *f94;
    u8 pad98;
    u8 f99;
    u8 pad9A[2];
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
} ProjectileShotVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[0x34 - 0x28];
    u16 mode_flags;
    u8 pad36[0x6A - 0x36];
    u16 state_frames;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    ProjectileShotVars *pvars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    f32 fF0;
    f32 pitch;
};

/* How a living object moves, and what it rides on. */
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x5C - 0x8];
    Moby *f5C;
} Motion;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Health;

/* An object of the network's table. */
typedef struct {
    u32 f0;
} Guber;

/* Handlers registered for a class of object. */
typedef struct {
    void (*f0)(s32);
} Hook;

/* What a sweep passes through. */
typedef struct {
    s32 f0[5];
} Options;

/* A moving sphere tested against the level, with what it hit. */
typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    Options *options;
    s32 mode;
    f32 radius;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
} ProjectileSweep;

/* What the last test of a line hit. */
typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Contact;

/* The entry of a weapon's upgrade. */
typedef struct {
    s32 f0[9];
    s16 f24;
    s16 volley_damage_base;
    f32 f28;
    f32 speed;
    s32 f30[2];
} Entry;

extern s32 multiplayer_match_mode;
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern Contact trace_result;
extern vu0_q collision_hit_point[];
extern vu0_q coll_normal;
extern Player *hero_pointers[];

extern void effect_ricochet_spawn(vu0_q, vu0_q, vu0_q, Player *, s32, f32, s32);
extern void sparks_spray_from_target(Moby *, f32, f32);
extern void charge_attached_update(Moby *, ProjectileShotVars *, s16, s32, s32, s32, s32);
extern void moby_timed_attachment_update(Moby *, ProjectileShotVars *, s16, s32, s32);
extern void func_00429D18(Moby *, Player *, ProjectileShotVars *, s32, s32);
extern void volley_fire(Moby *, s32, vu0_q, s32, s32, s32, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick(s32 *);
extern f32 angle_add(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_damage_queue_hit(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern void shadow_blob_add(Moby *, f32, f32);
extern Motion *moby_get_motion_vars(Moby *);
extern Health *moby_get_damage_vars(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void up_vector_on_magnetic_surface(Guber *, vu0_q *, vu0_q *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Guber *moby_get_guber(Moby *);
extern s32 weapon_get_level(s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern Entry *func_L00_00701468(s32);
extern Moby *explosive_shot_spawn(vu0_q *, vu0_q *, s32, Player *, vu0_q *, s32, s32, s32, s32);
extern Moby *explosive_shot_launch(vu0_q *, vu0_q *, s32, Player *, vu0_q *, s32, s32, s32, s32);
extern void projectile_remove(Moby *);
extern s32 func_L01_0040F2F0(ProjectileSweep *, Moby *);
extern void projectile_apply_motion(Moby *);
extern s32 projectile_collide_bounce(ProjectileSweep *, s32);

/* The object that stands for a player, -1 without one. */
static __inline__ s32 owner_of(s32 index) {
    if (index >= 0) {
        Player *player = hero_pointers[index];

        index = player ? player->owner : -1;
    } else {
        index = -1;
    }
    return index;
}

/* Tests a line for a player's shot. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 flags, Moby *skip, s32 index) {
    player_mobys_restore_collision_except(owner_of(index));
    return coll_test_line(from, to, flags, skip, 0);
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = moby_get_guber(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->f0 & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Whether an object is gone or about to go. */
#define IS_GONE(moby) ((moby) == NULL || (moby)->f20 == 0xFE || (moby)->f20 == 0xFD)

/* Whether an object is one of the two kinds of shield. */
static __inline__ s32 is_shield(Moby *moby) {
    s32 shield = 0;

    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        shield = 1;
    }
    return (u8)shield;
}

/* Whether an object is in a state. */
static __inline__ s32 in_state(Moby *moby, s32 state) {
    return moby->f20 == state;
}

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || 1021.0f < vec_x(p) || vec_y(p) < 2.0f || 1021.0f < vec_y(p) ||
        vec_z(p) < 2.0f || 1021.0f < vec_z(p)) {
        outside = 1;
    }
    return (u8)outside;
}

/* The upgrade that throws small charges about. */
static __inline__ void scatter(Moby *moby, ProjectileShotVars *vars) {
    Entry entry = *func_L00_00701468(4);
    s32 level = weapon_get_level(vars->owner->inventory, 7);
    f32 speed;

    if (level < 10) {
        speed = entry.speed * (level + 1);
    } else {
        speed = entry.speed * 10.0f + (level - 9) * entry.speed * 0.111111f;
    }
    volley_fire(moby, entry.f28, 0, 0x800, entry.volley_damage_base - (entry.volley_damage_base >> 2), entry.volley_damage_base + (entry.volley_damage_base >> 2), 7,
                  0.16666667f, speed * vars->owner->damage_multiplier);
}

/* The flight: the shot is swept from its last place, and bursts or sticks where it meets something. */
static __inline__ void fly(Moby *moby, ProjectileShotVars *vars) {
    f32 radius = 0.25f;
    f32 x, y;
    vu0_q way;
    vu0_q from;
    vu0_q down;
    s32 hidden;
    s32 hit;

    projectile_apply_motion(moby);
    {
        Options options = {{0, 0x108A, 0x207B, 0x268B, 0x23F7}};
        ProjectileSweep sweep;
        ProjectileSweep *path;
        Hook *hook;

        sweep.start = vars->position;
        sweep.end = moby->position;
        sweep.velocity = vars->velocity;
        sweep.moby = moby;
        sweep.options = &options;
        sweep.mode = 5;
        sweep.radius = radius;
        sweep.f40 = 0.5f;
        sweep.f44 = 1.0f;
        sweep.f48 = 0;
        sweep.f4C = 0;
        sweep.f58 = 0;
        hidden = 0;
        if (vars->f94->collision) {
            vars->f94->collision = 0;
            hidden = 1;
        }
        hook = class_vtable_get(0x260A, 0, 4);
        if (hook != NULL) {
            hook->f0(0);
        }
        path = &sweep;
        hit = projectile_collide_bounce(path, vars->owner->index);
        vars->f99 = hit;
        if (hook != NULL) {
            hook->f0(1);
        }
        if (hidden) {
            vars->f94->collision = vars->f94->class_data->collision;
        }
        if (sweep.moby != NULL && sweep.moby == vars->f94) {
            if (weapon_get_omega_mod(vars->owner->inventory, 7) == 2) {
                radius = 2.0f;
            }
            sweep.start = vars->position;
            sweep.end = moby->position;
            sweep.velocity = vars->velocity;
            sweep.options = &options;
            sweep.mode = 2;
            sweep.radius = radius;
            sweep.f40 = 0.5f;
            sweep.f44 = 1.0f;
            sweep.moby = NULL;
            sweep.f48 = 0;
            sweep.f4C = 0;
            sweep.f58 = 0;
        } else if (hit) {
            moby->f20 = 4;
        }
        if (weapon_get_omega_mod(vars->owner->inventory, 7) == 2) {
            sparks_spray_from_target(moby, 0.0f, 1.0f);
            vars->f70 = sweep.start;
        } else {
            moby->position = sweep.end;
            vars->velocity = sweep.velocity;
            vars->f70 = sweep.start;
        }
        path = &sweep;
        if (func_L01_0040F2F0(path, vars->f94)) {
            Guber *player = player_of(sweep.moby);
            Health *health;
            Hook *hook;

            if (player != NULL) {
                up_vector_on_magnetic_surface(player, &sweep.moby->position, &way);
            } else {
                way = vu0_scale_xyz(unit_of(vars->f80), vu0_const_x(0xBF800000));
            }
            from = moby->position;
            health = moby_get_damage_vars(sweep.moby);
            if (health != NULL) {
                from = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_load_x(health->f14)));
            }
            way = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_const_x(0xC0400000)));
            if (sweep.moby != NULL && weapon_get_omega_mod(vars->owner->inventory, 7) == 2) {
                Motion *motion = moby_get_motion_vars(sweep.moby);

                if (motion == NULL && sweep.moby->parent != NULL) {
                    motion = moby_get_motion_vars(sweep.moby->parent);
                    if (motion == NULL || motion->f5C != sweep.moby) {
                        motion = NULL;
                    }
                }
                if (motion != NULL && (motion->f0 & 0x8000)) {
                    motion = NULL;
                }
                if (motion != NULL || sweep.moby->class_data->kind == 13) {
                    if (motion == NULL) {
                        vars->attached_moby = sweep.moby;
                        vars->f34 = NULL;
                    } else if (motion->f5C == sweep.moby) {
                        vars->attached_moby = sweep.moby->parent;
                        vars->f34 = sweep.moby;
                    } else {
                        vars->attached_moby = sweep.moby;
                        vars->f34 = motion->f5C;
                    }
                    vars->f20 = vars->velocity;
                    vars->f70 = vu0_scale_xyz(unit_of(way), vu0_const_x(0xBF800000));
                    moby_set_state(moby, 2, -1);
                    return;
                }
                moby_set_state(moby, 4, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
            hook = class_vtable_get(0x260A, 0, 4);
            if (hook != NULL) {
                hook->f0(0);
            }
            if (trace(&from, &way, 6, sweep.moby, vars->owner->index)) {
                if (is_shield(trace_result.f18) && in_state(trace_result.f18, 3)) {
                    moby_set_state(trace_result.f18, 4, -1);
                }
            }
            player_mobys_clear_collision();
            if (hook != NULL) {
                hook->f0(1);
            }
            moby->position = collision_hit_point[0];
            vars->f70 = unit_of(collision_hit_point[2]);
        }
        up_vector_at(&moby->position, &down, 0);
        down = vu0_resize_copy(down, -1.0f);
        down = vu0_add_xyz(moby->position, down);
        timer_tick(&vars->f9C);
        if (vars->f9C < 160 && coll_test_line(&moby->position, &down, 0, moby, 0)) {
            vars->f70 = unit_of(coll_normal);
            moby_set_state(moby, 4, -1);
        }
    }
    x = angle_add(moby->fF0, vars->f50);
    y = angle_add(moby->pitch, vars->f54);
    moby->fF0 = x;
    moby->pitch = y;
}

/* The first moments on an object. */
static __inline__ void stick(Moby *moby, ProjectileShotVars *vars) {
    f32 x, y;

    if (IS_GONE(vars->attached_moby) || moby_get_motion_vars(vars->attached_moby) == NULL || (moby_get_motion_vars(vars->attached_moby)->f4 & 0x100)) {
        moby_set_state(moby, 4, -1);
    } else {
        Entry entry = *func_L00_00701468(2);

        charge_attached_update(moby, vars, entry.volley_damage_base, 1, 3, 4, 1);
    }
    vars->fAC++;
    x = angle_add(moby->fF0, vars->f50 * 0.5f);
    y = angle_add(moby->pitch, vars->f54 * 0.5f);
    moby->fF0 = x;
    moby->pitch = y;
}

/* The wait on an object, with a small hurt twice a second. */
static __inline__ void hold(Moby *moby, ProjectileShotVars *vars) {
    if (IS_GONE(vars->attached_moby) || moby_get_motion_vars(vars->attached_moby) == NULL || (moby_get_motion_vars(vars->attached_moby)->f4 & 0x100)
        || (vars->attached_moby->mode_flags & 1)) {
        moby_set_state(moby, 4, -1);
    } else {
        Entry entry = *func_L00_00701468(2);

        moby_timed_attachment_update(moby, vars, entry.volley_damage_base, 4, 1);
        if (++vars->fAC % 30 == 0) {
            moby_damage_queue_hit(vars->attached_moby, moby, entry.f28 * 30.0f / entry.volley_damage_base, 0x20800, moby->position, 0);
        }
    }
}

/* The burst. */
static __inline__ void burst(Moby *moby, ProjectileShotVars *vars) {
    s32 near = 1;
    s32 visible;

    sound_play_moby(0, 0, moby);
    if (weapon_get_omega_mod(vars->owner->inventory, 7) == 4) {
        scatter(moby, vars);
    }
    visible = 1;
    if (weapon_get_omega_mod(vars->owner->inventory, 7) == 2) {
        near = vars->fAC < 7;
        moby_timed_attachment_update(moby, vars, -1, 4, 0);
        func_00429D18(moby, vars->owner, vars, 7, !near);
    }
    if (weapon_get_omega_mod(vars->owner->inventory, 7) == 1) {
        s32 level = weapon_get_level(vars->owner->inventory, 7);
        f32 size;

        if (level < 10) {
            size = (level + 1) * 3.0f;
        } else {
            size = (level - 9) * 0.333333f + 30.0f;
        }
        if (multiplayer_match_mode == 1) {
            size = 10.0f;
        }
        effect_ricochet_spawn(moby->position, vars->velocity, vars->f70, vars->owner, vars->fA8, size, 7);
        near = 0;
    }
    if (vars->fB0 == 0) {
        vu0_q up = unit_of(vars->f70);
        s32 aimed = 1;

        if (vars->f99 == 0) {
            up = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000));
            aimed = 0;
        }
        explosive_shot_spawn(&moby->position, &up, vars->fA4, vars->owner, &vars->f80, near, aimed, visible, 0);
    } else {
        vu0_q up = unit_of(vars->f70);
        s32 aimed = 1;

        if (vars->f99 == 0) {
            up = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000));
            aimed = 0;
        }
        explosive_shot_launch(&moby->position, &up, vars->fA4, vars->owner, &vars->f80, near, aimed, visible, vars->fB0);
        explosive_shot_spawn(&moby->position, &up, vars->fA4, vars->owner, &vars->f80, 1, 1, 1, vars->fB0);
    }
}

/* Runs a shot that flies straight, bounces or sticks to what it hits as its upgrade says, and bursts at the end: in its
 * flight it is swept against the level and what it meets, on an object it waits for its fuse. */
void projectile_shot_update(Moby *moby) {
    ProjectileShotVars *vars = moby->pvars;

    switch (moby->f20) {
    case 0:
        moby_set_state(moby, 1, -1);
    case 1:
        fly(moby, vars);
        break;
    case 2:
        stick(moby, vars);
        break;
    case 3:
        hold(moby, vars);
        break;
    case 4:
        burst(moby, vars);
        projectile_remove(moby);
        return;
    }

    shadow_blob_add(moby, 0.75f, 0.0f);
    if (moby->state_frames <= 0xFFFE) {
        moby->state_frames++;
    }
    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD && is_outside(moby->position)) {
        projectile_remove(moby);
    }
}
