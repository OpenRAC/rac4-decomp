/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q speed;
    u8 pad10[0x30 - 0x10];
    vu0_q normal;
    u8 pad40[0x44 - 0x40];
    s32 track;
    s32 age;
    s32 fuse;
    s32 strong;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_;
    u8 pad28[0x98 - 0x28];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *owner;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 fF0;
    f32 pitch;
};

typedef struct {
    u8 pad0[0x5C];
    Moby *f5C;
} Motion;

typedef struct {
    vu0_q q;
} Point;

extern Moby *coll_hit_moby[];
extern vu0_q collision_hit_point;
extern vu0_q coll_normal;
s32 last_moby_201c = 0;

extern void shadow_blob_add(Moby *, f32, f32);
extern f32 angle_add_pal(f32, f32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 moby_is_crate(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern s32 coll_sphere_push(vu0_q *, f32, s32, Moby *);
extern s32 timer_tick_pal(s32 *);
extern f32 rand_range_pal(f32, f32);
extern Moby *blast_effect_spawn(vu0_q *, vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_delete_pal(Moby *);

/* Turns the three rows of m by the quaternion q. */
static __inline__ void turn_basis(vu0_q *m, vu0_q *rows, vu0_q q) {
    vu0_q x = m[0], y = m[1], z = m[2], first;
    s32 state, acc;

    vu0_quat_rows_apart(rows, q, state, acc);
    first = rows[0];
    m[0] = vu0_quat_turn_first(x, first, state, acc);
    m[1] = vu0_quat_turn_first(y, first, state, acc);
    m[2] = vu0_quat_turn_first(z, first, state, acc);
}

/* The third row of m with length 1. */
static __inline__ void unit_row(const vu0_q *m, vu0_q *unit) {
    *unit = m[2];
    vu0_normalize(unit);
}

/* Moves a place by one step. */
static __inline__ void move_by(vu0_q *place, const vu0_q *step) {
    vu0_q by = *step;

    *place = vu0_add_xyz(*place, by);
}

/* Updates a bouncing charge: it flies, tumbles and bounces, goes off on an enemy or when its fuse is out, and is
   removed. */
void bouncing_charge_update(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up, end, ground;
    Point before;

    shadow_blob_add(moby, 0.75f, 0.0f);
    switch (moby->state) {
    case 0: {
        s32 hidden;

        {
            vu0_q rows[3];
            vu0_q unit;

            moby->fF0 = angle_add_pal(moby->fF0, 0.08377581f);
            moby->pitch = angle_add_pal(moby->pitch, 0.22689281f);
            up_vector_at(&moby->pos, &up, 0);
            unit_row(moby->basis, &unit);
            turn_basis(moby->basis, rows, vu0_quat_from_to(unit, up));
            hidden = 0;
            before.q = moby->pos;
            move_by(&moby->pos, &vars->speed);
            projectile_path_follow_ground(vars->track, &vars->speed, 0, 0);
            projectile_offset_down(&moby->pos, &vars->speed, 0.0048f);
            if (moby->owner != 0) {
                hidden = moby->owner->collision != 0;
                if (hidden) {
                    Motion *motion;

                    moby->owner->collision = 0;
                    motion = moby_get_motion_vars_pal(moby->owner);
                    if (motion != 0 && motion->f5C != 0) {
                        motion->f5C->collision = 0;
                    }
                }
            }
            if (coll_test_line(&before.q, &moby->pos, 0, moby, 0) != 0) {
                if (coll_hit_moby[0] != 0 && moby_is_crate(coll_hit_moby[0]) == 0) {
                    func_00474368(moby, 1, -1);
                } else {
                    func_00474368(moby, 2, -1);
                    vars->fuse = 8;
                    vars->normal = coll_normal;
                    vars->speed = vector_reflect_off_plane(vars->speed, vars->normal);
                }
            }
            if (coll_sphere_push(&moby->pos, 1.5f, 0, moby) != 0) {
                if (coll_hit_moby[0] != 0 && moby_is_crate(coll_hit_moby[0]) == 0) {
                    func_00474368(moby, 1, -1);
                }
            }
            if (hidden) {
                Motion *motion;

                moby->owner->collision = moby->owner->class_->collision;
                motion = moby_get_motion_vars_pal(moby->owner);
                if (motion != 0 && motion->f5C != 0) {
                    motion->f5C->collision = motion->f5C->class_->collision;
                }
            }
            up_vector_at(&moby->pos, &end, 0);
            end = vu0_resize_at(&end, -1.0f);
            end = vu0_add_xyz(moby->pos, end);
            timer_tick_pal(&vars->age);
            if (vars->age < 10 && coll_test_line(&moby->pos, &end, 0, moby, 0) != 0) {
                func_00474368(moby, 1, -1);
            }
        }
        break;
    }
    case 2:
        if (timer_tick_pal(&vars->fuse) == 0) {
            vu0_q step = vars->speed;

            moby->pos = vu0_add_xyz(moby->pos, step);
            projectile_path_follow_ground(vars->track, &vars->speed, 0, 0);
            projectile_offset_down(&moby->pos, &vars->speed, 0.0048f);
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    case 1: {
        Moby *blast;

        up_vector_at(&moby->pos, &ground, 0);
        ground = vu0_resize_at(&ground, -20.0f);
        ground = vu0_add_xyz(ground, moby->pos);
        if (coll_test_line(&moby->pos, &ground, 2, moby, 0) != 0) {
            ground = collision_hit_point;
        }
        /* Both arms are the same; the disc keeps the load of the field. */
        if (vars->strong) {
            blast = blast_effect_spawn(&moby->pos, &ground, &vars->speed, rand_range_pal(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f,
                                      0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100);
            blast->owner = moby->owner;
        } else {
            blast = blast_effect_spawn(&moby->pos, &ground, &vars->speed, rand_range_pal(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f,
                                      0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100);
            blast->owner = moby->owner;
        }
        sound_play_moby_pal(0, 0, moby);
        last_moby_201c = 0;
        moby_delete_pal(moby);
        break;
    }
    case 3:
        last_moby_201c = 0;
        moby_delete_pal(moby);
        break;
    }
}
