/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q normal;
    u8 pad20[0x30 - 0x20];
    Moby *struck;
    u8 pad34[0x40 - 0x34];
    vu0_q speed;
    vu0_q last;
    u8 pad60[2];
    s16 fuse;
    u8 pad64[0x70 - 0x64];
    void *f70;
    u8 pad74[0x7C - 0x74];
    s16 track;
    s16 age;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x46 - 0x14];
    u8 f46;
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    f32 fF0;
    f32 fF4;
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

extern Hit D_00239840;
extern vu0_q D_00239860;
extern Player *D_0021EE38;
s32 D_00221F90 = 0;

extern void shadow_blob_add(Moby *, f32, f32);
extern f32 func_00454328(f32, f32);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void func_004EB800(s32, vu0_q *, s32, s32);
extern void func_004EB098(vu0_q *, vu0_q *, f32);
extern s32 func_004EEE78(s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern void func_00421958(Moby *, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00478000(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern vu0_q func_004FF150__pal(vu0_q, vu0_q);
extern s32 func_004426C8(vu0_q *, s32, Moby *, f32);
extern s32 timer_tick_short(s16 *);
extern void func_00422BB8(Moby *);
extern void func_00421F88(Moby *, Vars *, void (*)(Moby *), s32, vu0_q, s32, s32, s32, s32);
extern void func_004222C8(Moby *, Vars *, s16, s32, s32);
extern Moby *func_00424228(void *, Player *, vu0_q *, vu0_q *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_0046C6B0(Moby *);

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
    Vars *vars = moby->vars;

    vars->last = moby->pos;
    moby->pos = vu0_add_xyz(moby->pos, vars->speed);
    func_004EB800(vars->track, &vars->speed, 0, 0);
    func_004EB098(&moby->pos, &vars->speed, 0.0048f);
    if (func_004EEE78(0)) {
        func_004EEDC8__pal(&moby->pos, &moby->pos, 0);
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
    return moby != 0 && func_00478000(moby) == 0;
}

/* Updates a thrown charge: it flies, tumbles and bounces, sticks to what it hits, and goes off when its time is up. */
void func_004224D0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up, to, end, ground;
    vu0_q from;
    vu0_q tenth;

    shadow_blob_add(moby, 0.75f, 0.0f);
    switch (moby->state) {
    case 0:
        moby->fF0 = func_00454328(moby->fF0, 0.08377581f);
        moby->fF4 = func_00454328(moby->fF4, 0.22689281f);
        func_004EB0F8(&moby->pos, &up, 0);
        {{
            vu0_q rows[3];
            vu0_q unit;

            unit_row(moby->basis, &unit);
            turn_basis(moby->basis, rows, vu0_quat_from_to(unit, up));
        }}
        step(moby);
        func_00421958(moby, 0.0f, 1.0f);
        tenth = vu0_const_x(0x3DCCCCCD);
        back_by(&from, &vars->last, &vars->speed, tenth);
        on_by(&to, &moby->pos, &vars->speed, tenth);
        D_0021EE38->moby->f98 = 0;
        if (coll_test_line(&from, &to, 0, moby, 0) != 0) {
            if ((u8)is_passable(D_00239840.moby)) {
                func_00474368(moby, 0, -1);
            } else if ((u8)is_plain(D_00239840.moby)) {
                vars->struck = D_00239840.moby;
                func_00474368(moby, 2, -1);
            } else {
                func_00474368(moby, 1, -1);
                vars->fuse = 8;
                vars->normal = D_00239840.normal;
                vars->speed = func_004FF150__pal(vars->speed, vars->normal);
            }
        }
        set(&D_0021EE38->moby->f98, D_0021EE38->moby->class_->f10);
        if (func_004426C8(&moby->pos, 0, D_0021EE38->moby, 1.5f) != 0) {
            if (D_00239840.moby != 0 && func_00478000(D_00239840.moby) == 0) {
                Moby *other = D_00239840.moby;

                if (other != 0 && other->class_ != 0 && other->class_->f46 == 5 && other->kind != 0x1AE6 && other->kind != 0xC5D) {
                    vars->struck = other;
                    func_00474368(moby, 2, -1);
                }
            }
        }
        func_004EB0F8(&moby->pos, &end, 0);
        end = vu0_resize_at(&end, -1.0f);
        end = vu0_add_xyz(moby->pos, end);
        timer_tick_short(&vars->age);
        if (vars->age < 10 && coll_test_line(&moby->pos, &end, 0, moby, 0) != 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 2:
        func_00421F88(moby, vars, func_00422BB8, 60, vars->last, 0, 3, 4, 1);
        break;
    case 3:
        func_004222C8(moby, vars, 180, 4, 1);
        break;
    case 1:
        if (timer_tick_short(&vars->fuse) == 0) {
            moby->pos = vu0_add_xyz(moby->pos, vars->speed);
            func_004EB800(vars->track, &vars->speed, 0, 0);
            func_004EB098(&moby->pos, &vars->speed, 0.0048f);
            func_004EEDC8__pal(&moby->pos, &moby->pos, 0);
        } else {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        func_004EB0F8(&moby->pos, &ground, 0);
        ground = vu0_resize_at(&ground, -20.0f);
        ground = vu0_add_xyz(ground, moby->pos);
        if (coll_test_line(&moby->pos, &ground, 2, moby, 0) != 0) {
            ground = D_00239860;
        }
        func_00424228(vars->f70, D_0021EE38, &moby->pos, &ground);
        func_004E2EF0(0, 0, moby);
        D_00221F90 = 0;
        func_0046C6B0(moby);
        break;
    }
}
