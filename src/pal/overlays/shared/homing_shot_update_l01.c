/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q velocity;
    s16 frames;
    s16 count;
    Moby *ignore;
    s32 damage;
    s32 color;
    f32 size;
    Moby *target;
    f32 turn;
    f32 f2C;
    s32 sound;
    s32 team;
    Moby *hit;
} HomingShotVars;

struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    u8 *class_data;
    u8 pad28[0x2C - 0x28];
    u8 hit_slot;
    u8 pad2D[0x34 - 0x2D];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 age;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    HomingShotVars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *owner;
    s16 class;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x30];
} Record;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Slot;

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} Sound;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 team;
} Player;

typedef struct {
    vu0_q q;
} Point;

extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 *moby_get_damage_vars_pal(void *);
extern f32 fast_asin(f32);
extern f32 angle_wrap_floor(f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern u8 *moby_damage_get(Moby *, s32, s32);
extern void damage_record_init_pal(void *, void *, s32, vu0_q, f32);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void player_mobys_clear_collision(void);
extern void sound_stop_moby_voices(Moby *, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 timer_tick_short(s16 *);
extern void homing_shot_explode_and_damage(Moby *, vu0_q *, s32, s32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern u8 *particle_spawn_falling_flame(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void homing_shot_spawn_impact_dust(Moby *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void moby_delete_pal(Moby *);
extern Slot hit_records[];
extern Hit D_L01_00242440;
extern Player *hero_pointers_pal[];
extern s32 D_L00_00222390[2];
extern s32 multiplayer_match_mode;

/* v scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    r = v;
    vu0_normalize(&r);
    return r;
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;

    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(*a, *b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), weight, &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The cross product of a and b. */
static __inline__ vu0_q cross(vu0_q a, const vu0_q *b) {
    return vu0_cross_xyz(*b, a, *b);
}

/* Turns the basis so that its first row is the unit vector v. */
static __inline__ void aim(vu0_q *m, const vu0_q *v) {
    vu0_q side, front = *v;

    side = unit_of(cross(m[2], &front));
    m[0] = front;
    m[1] = side;
    m[2] = cross(front, &side);
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->class == 0x186D || m->class == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->state == state;
}

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(s32 team, vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record) {
    s32 hit;

    player_mobys_restore_collision_except(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(D_L01_00242440.moby) && in_state(D_L01_00242440.moby, 3)) {
            func_00474368(D_L01_00242440.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* What hit the object itself in this frame, 0 for nothing. */
static __inline__ u8 *struck(Moby *moby, s32 mask, s32 keep) {
    if (moby->hit_slot == 0xFF || (&hit_records[0] + moby->hit_slot)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, mask, keep);
}

/* Stops the object: hides it and ends its sounds. */
static __inline__ void stop(Moby *moby) {
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    sound_stop_moby_voices(moby, 1);
    func_00474368(moby, 1, -1);
}

/* Updates a homing shot: steers it to its target, moves it, tests what it hits, explodes, and leaves a trail of flames. */
void homing_shot_update_l01(Moby *moby) {
    HomingShotVars *vars = moby->vars;
    Point next;
    vu0_q base;
    vu0_q point;

    switch (moby->state) {
    case 0: {
        s32 hit;
        u8 *other;
        u8 *data;
        Hit *contact;
        vu0_q *position;

        moby->age++;
        if (sound_is_playing_on_moby_pal(moby, vars->sound) == 0) {
            vars->sound = sound_play_moby_pal(0, 4, moby);
        }
        if (vars->target != 0) {
            Moby *target = vars->target;
            f32 *health = moby_get_damage_vars_pal(target);

            if (target->state == 0xFE || (target->state == 0xFD || (health != 0 && *health <= 0.0f))) {
                vars->target = 0;
            } else if (moby->age >= 5) {
                vu0_q to, dir;
                f32 angle, rate;

                to = vu0_scale_xyz(target->bounding_sphere, vu0_const_x(0x3A800000));
                to = vu0_set_w(to, vu0_w_bits(0));
                to = vu0_sub_xyz(to, moby->position);
                to = unit_of(to);
                dir = unit_of(vars->velocity);
                angle = angle_wrap_floor(fast_asin(dot(&to, &dir)) + 1.5707964f);
                rate = 1.0f;
                if (vars->turn < angle) {
                    rate = vars->turn / angle;
                }
                to = vector_lerp(dir, to, rate);
                to = unit_of(to);
                aim(moby->basis, &to);
                vars->velocity = vu0_resize_at(&to, length(vars->velocity));
            }
        }
        next.q = vu0_add_xyz(moby->position, vars->velocity);
        if (vars->count < 12) {
            vars->count++;
        }
        other = struck(moby, 0x1800, 0);
        moby->collision = 0;
        {
            Record record;
            Record *info = &record;

            damage_record_init_pal(info, moby, 0x801, *(vu0_q *)D_L00_00222390, vars->damage);
            if (multiplayer_match_mode == 1) {
                hit = trace(vars->team, &moby->position, &next.q, 0, vars->ignore, info);
            } else {
                hit = trace(-1, &moby->position, &next.q, 0, vars->ignore, info);
            }
        }
        position = &moby->position;
        data = moby->class_data;
        if (hit != 0 && D_L01_00242440.moby != 0) {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers_pal[0]; i < 10; i++, player = hero_pointers_pal[i]) {
                if (player != 0 && player->moby == D_L01_00242440.moby && player->team == vars->team) {
                    hit = 0;
                    break;
                }
            }
        }
        moby->collision = *(s32 *)(data + 0x10);
        if (hit != 0 && (contact = &D_L01_00242440)->moby != moby->owner && contact->moby != moby) {
            vars->hit = contact->moby;
            stop(moby);
            homing_shot_explode_and_damage(moby, &contact->point, 10, 1);
            sound_play_moby_pal(1, 0, moby);
        } else if (timer_tick_short(&vars->frames) || other != 0) {
            stop(moby);
            homing_shot_explode_and_damage(moby, position, 10, 1);
            sound_play_moby_pal(1, 0, moby);
        } else {
            vu0_q step;
            s32 i;

            moby_joint_world_position_pal(moby, 1, &base);
            step = vars->velocity;
            step = vu0_scale_xyz(step, vu0_const_x(0x3E4CCCCD));
            for (i = 0; i < 5; i++) {
                f32 size = rand_range_pal(0.1f, 0.3f) * vars->size;
                s32 spin = rand_below_pal(0xFF);

                vector_random_in_shell(&point, 0.0f, 0.1f);
                point = vu0_add_xyz(point, base);
                particle_spawn_falling_flame(&point, D_L00_00222390, 12, vars->color, spin, 0x20, 0, size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
                base = vu0_add_xyz(base, step);
            }
        }
        homing_shot_spawn_impact_dust(moby);
        moby->position = next.q;
        break;
    }
    case 1: {
        Sound *sound = sound_from_handle(vars->sound);

        if (sound != 0 && moby == sound->moby && sound->active != 0) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
        if (--vars->count == -1) {
            moby_delete_pal(moby);
            return;
        }
        break;
    }
    }
    moby->age++;
}
