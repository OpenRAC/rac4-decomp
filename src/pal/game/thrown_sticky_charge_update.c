/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q normal;
    u8 pad20[0x30 - 0x20];
    Moby *struck_moby;
    u8 pad34[0x40 - 0x34];
    vu0_q velocity;
    vu0_q last;
    u8 pad60[2];
    s16 fuse;
    u8 pad64[0x70 - 0x64];
    void *f70;
    u8 pad74[0x7C - 0x74];
    s16 track;
    s16 age;
} StickyChargeVars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x46 - 0x14];
    u8 kind;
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
    StickyChargeVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    f32 fF0;
    f32 pitch;
};

struct Player {
    u8 pad0[0x2EF0];
    Moby *moby;
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x20 - 0x1C];
    vu0_q point;
    u8 pad30[0x40 - 0x30];
    vu0_q normal;
} Hit;

typedef struct {
    vu0_q q;
} Point;

extern Hit coll_hit;
extern vu0_q coll_hit_point;
extern Player *D_0021EE38;
s32 D_00221F90 = 0;

extern void shadow_blob_add(Moby *, f32, f32);
extern f32 angle_add_pal(f32, f32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern s32 hero_held_class_id_pal(s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern void sparks_spray_from_target(Moby *, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 moby_is_crate(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern s32 coll_sphere_push(vu0_q *, s32, Moby *, f32);
extern s32 timer_tick_short(s16 *);
extern void thrown_charge_step_position(Moby *);
extern void charge_homing_update(Moby *, StickyChargeVars *, void (*)(Moby *), s32, vu0_q, s32, s32, s32, s32);
extern void moby_timed_attachment_update(Moby *, StickyChargeVars *, s16, s32, s32);
extern Moby *effect_2047_spawn(void *, Player *, vu0_q *, vu0_q *);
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

/* One step of the flight: the place goes to last, and the speed is turned and pulled down. */
static __inline__ void step(Moby *moby) {
    StickyChargeVars *vars = moby->vars;

    vars->last = moby->pos;
    moby->pos = vu0_add_xyz(moby->pos, vars->velocity);
    projectile_path_follow_ground(vars->track, &vars->velocity, 0, 0);
    projectile_offset_down(&moby->pos, &vars->velocity, 0.0048f);
    if (hero_held_class_id_pal(0)) {
        platform_carry_point(&moby->pos, &moby->pos, 0);
    }
}


/* The place by k steps behind from. */
static __inline__ void back_by(vu0_q *to, const vu0_q *from, const vu0_q *step, vu0_q k) {
    *to = vu0_sub_xyz(*from, vu0_scale_xyz(*step, k));
}

/* The place by k steps in front of from. */
static __inline__ void on_by(vu0_q *to, const vu0_q *from, const vu0_q *step, vu0_q k) {
    *to = vu0_add_xyz(*from, vu0_scale_xyz(*step, k));
}
/* Writes a field. */
static __inline__ void set(s32 *field, s32 value) {
    *field = value;
}

/* True for the mobys that the charge flies through. */
static __inline__ s32 is_passable(Moby *moby) {
    s32 passable = 0;

    if (moby != 0 && (moby->kind == 0x1865 || moby->kind == 0 || moby->kind == 0x1885 || moby->kind == 0xC5D)) {
        passable = 1;
    }
    return passable;
}

/* True for a moby that is no enemy. */
static __inline__ s32 is_plain(Moby *moby) {
    return moby != 0 && moby_is_crate(moby) == 0;
}

/* Updates a thrown charge: it flies, tumbles and bounces, sticks to what it hits, and goes off when its time is up. */
void thrown_sticky_charge_update(Moby *moby) {
    StickyChargeVars *vars = moby->vars;
    vu0_q up, to, end, ground;
    vu0_q from;
    vu0_q tenth;

    shadow_blob_add(moby, 0.75f, 0.0f);
    switch (moby->state) {
    case 0:
        moby->fF0 = angle_add_pal(moby->fF0, 0.08377581f);
        moby->pitch = angle_add_pal(moby->pitch, 0.22689281f);
        up_vector_at(&moby->pos, &up, 0);
        {{
            vu0_q rows[3];
            vu0_q unit;

            unit_row(moby->basis, &unit);
            turn_basis(moby->basis, rows, vu0_quat_from_to(unit, up));
        }}
        step(moby);
        sparks_spray_from_target(moby, 0.0f, 1.0f);
        tenth = vu0_const_x(0x3DCCCCCD);
        back_by(&from, &vars->last, &vars->velocity, tenth);
        on_by(&to, &moby->pos, &vars->velocity, tenth);
        D_0021EE38->moby->collision = 0;
        if (coll_test_line(&from, &to, 0, moby, 0) != 0) {
            if ((u8)is_passable(coll_hit.moby)) {
                func_00474368(moby, 0, -1);
            } else if ((u8)is_plain(coll_hit.moby)) {
                vars->struck_moby = coll_hit.moby;
                func_00474368(moby, 2, -1);
            } else {
                func_00474368(moby, 1, -1);
                vars->fuse = 8;
                vars->normal = coll_hit.normal;
                vars->velocity = vector_reflect_off_plane(vars->velocity, vars->normal);
            }
        }
        set(&D_0021EE38->moby->collision, D_0021EE38->moby->class_->collision);
        if (coll_sphere_push(&moby->pos, 0, D_0021EE38->moby, 1.5f) != 0) {
            if (coll_hit.moby != 0 && moby_is_crate(coll_hit.moby) == 0) {
                Moby *other = coll_hit.moby;

                if (other != 0 && other->class_ != 0 && other->class_->kind == 5 && other->kind != 0x1AE6 && other->kind != 0xC5D) {
                    vars->struck_moby = other;
                    func_00474368(moby, 2, -1);
                }
            }
        }
        up_vector_at(&moby->pos, &end, 0);
        end = vu0_resize_at(&end, -1.0f);
        end = vu0_add_xyz(moby->pos, end);
        timer_tick_short(&vars->age);
        if (vars->age < 10 && coll_test_line(&moby->pos, &end, 0, moby, 0) != 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 2:
        charge_homing_update(moby, vars, thrown_charge_step_position, 60, vars->last, 0, 3, 4, 1);
        break;
    case 3:
        moby_timed_attachment_update(moby, vars, 180, 4, 1);
        break;
    case 1:
        if (timer_tick_short(&vars->fuse) == 0) {
            moby->pos = vu0_add_xyz(moby->pos, vars->velocity);
            projectile_path_follow_ground(vars->track, &vars->velocity, 0, 0);
            projectile_offset_down(&moby->pos, &vars->velocity, 0.0048f);
            platform_carry_point(&moby->pos, &moby->pos, 0);
        } else {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        up_vector_at(&moby->pos, &ground, 0);
        ground = vu0_resize_at(&ground, -20.0f);
        ground = vu0_add_xyz(ground, moby->pos);
        if (coll_test_line(&moby->pos, &ground, 2, moby, 0) != 0) {
            ground = coll_hit_point;
        }
        effect_2047_spawn(vars->f70, D_0021EE38, &moby->pos, &ground);
        sound_play_moby_pal(0, 0, moby);
        D_00221F90 = 0;
        moby_delete_pal(moby);
        break;
    }
}
