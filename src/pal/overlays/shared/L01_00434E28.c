/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q speed;
    u8 pad10[0x30 - 0x10];
    vu0_q normal;
    vu0_q target;
    u8 pad50[0x54 - 0x50];
    s32 track;
    s32 age;
    s32 fuse;
    s32 strong;
    s32 f64;
    s32 f68;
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
    u8 pad28[0x6A - 0x28];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 fF0;
    f32 fF4;
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x20 - 0x1C];
    vu0_q point;
    u8 pad30[0x40 - 0x30];
    vu0_q normal;
} Hit;

extern Moby *coll_hit_moby[];
extern u8 draw_callbacks;
extern Hit trace_result;
extern vu0_q D_00239860;
extern vu0_q coll_normal;
s32 last_moby_201c = 0;

extern void shadow_blob_add(Moby *, f32, f32);
extern f32 func_00454328(f32, f32);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void func_004EB800(s32, vu0_q *, s32, s32);
extern void func_004EB098(vu0_q *, vu0_q *, f32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_L01_00434808(Moby *);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern Moby *func_L01_004355F8(s32, vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00478000(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern vu0_q func_004FF150__pal(vu0_q, vu0_q);
extern s32 func_004426C8(vu0_q *, f32, s32, Moby *);
extern s32 func_00453CE8(s32 *);
extern f32 func_00472EB8(f32, f32);
extern Moby *func_L01_00420400(vu0_q *, vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);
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

/* Moves a place by one step. */
static __inline__ void move_by(vu0_q *place, const vu0_q *step) {
    vu0_q by = *step;

    *place = vu0_add_xyz(*place, by);
}

/* The square of the length of v on the ground. */
static __inline__ f32 square_xy(vu0_q v) {
    vu0_q saved[1];

    v = vu0_sum_xy(vu0_square(v));
    saved[0] = v;
    return vu0_read_x(v);
}

/* True when a is nearer to place than b. */
static __inline__ s32 is_nearer(const vu0_q *place, const vu0_q *a, const vu0_q *b) {
    return square_xy(vu0_sub_xyz(*place, *a)) < square_xy(vu0_sub_xyz(*place, *b));
}

/* True the first time for a moby. */
static __inline__ s32 first_time(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Updates a bouncing charge: it flies, tumbles and bounces, goes off on an enemy or when its fuse is out, and is
   removed. */
void func_L01_00434E28(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up, end;
    vu0_q before;
    vu0_q *from;

    shadow_blob_add(moby, 0.75f, 0.0f);
    func_00449A28(&draw_callbacks, func_L01_00434808, moby);
    switch (moby->state) {
    case 0: {
        {
            vu0_q rows[3];
            vu0_q unit;

            moby->fF0 = func_00454328(moby->fF0, 0.08377581f);
            moby->fF4 = func_00454328(moby->fF4, 0.22689281f);
            func_004EB0F8(&moby->pos, &up, 0);
            unit_row(moby->basis, &unit);
            turn_basis(moby->basis, rows, vu0_quat_from_to(unit, up));
            from = &before;
            *from = moby->pos;
            move_by(&moby->pos, &vars->speed);
            func_004EB800(vars->track, &vars->speed, 0, 0);
            func_004EB098(&moby->pos, &vars->speed, 0.0048f);
            if (coll_test_line(from, &moby->pos, 0, moby, 0) != 0) {
                Moby *other = coll_hit_moby[0];

                if (other != 0 && (other->kind == 0x1865 || other->kind == 0 || other->kind == 0x1885 || other->kind == 0xC5D  ||
                                   other->kind == 0x268B)) {
                    func_00474368(moby, 0, -1);
                } else if (other != 0 && func_00478000(other) == 0) {
                    func_00474368(moby, 1, -1);
                } else {
                func_00474368(moby, 2, -1);
                    vars->fuse = 8;
                    vars->normal = coll_normal;
                    vars->speed = func_004FF150__pal(vars->speed, vars->normal);
                }
            }
            if (func_004426C8(&moby->pos, 1.5f, 0, 0) != 0) {
                if (trace_result.moby != 0 && func_00478000(trace_result.moby) == 0) {
                    Moby *other = trace_result.moby;

                    if (other != 0 && other->class_ != 0 && other->class_->f46 == 5 && other->kind != 0x1AE6 && other->kind != 0xC5D &&
                        other->kind != 0x268B) {
                        func_00474368(moby, 1, -1);
                    }
                }
            }
            func_004EB0F8(&moby->pos, &end, 0);
            end = vu0_resize_at(&end, -1.0f);
            end = vu0_add_xyz(moby->pos, end);
            func_00453CE8(&vars->age);
            if (vars->age < 10 && coll_test_line(&moby->pos, &end, 0, moby, 0) != 0) {
                func_00474368(moby, 1, -1);
            }
            if (moby->f6A >= 9 && (u8)is_nearer(&vars->target, &before, &moby->pos)) {
                func_00474368(moby, 1, -1);
            }
        }
        break;
    }
    case 2:
        if (func_00453CE8(&vars->fuse) == 0) {
            move_by(&moby->pos, &vars->speed);
            func_004EB800(vars->track, &vars->speed, 0, 0);
            func_004EB098(&moby->pos, &vars->speed, 0.0048f);
            func_004EEDC8__pal(&moby->pos, &moby->pos, 0);
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    case 1:
        if (first_time(moby)) {
            vu0_q ground;

            func_004EB0F8(&moby->pos, &ground, 0);
            ground = vu0_resize_at(&ground, -20.0f);
            ground = vu0_add_xyz(ground, moby->pos);
            if (coll_test_line(&moby->pos, &ground, 2, moby, 0) != 0) {
                ground = D_00239860;
            }
            if (vars->strong == 0) {
                func_L01_004355F8(vars->f64, &moby->pos, &ground, func_00472EB8(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f, 0x18,
                                  0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100, vars->f68);
            } else {
                func_L01_00420400(&moby->pos, &ground, &vars->speed, func_00472EB8(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f,
                                  0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100);
            }
            func_004E2EF0(0, 0, moby);
        }
        moby->pos = vu0_add_xyz(moby->pos, vars->speed);
        if (moby->f6A < 5) {
            break;
        }
    case 3:
        last_moby_201c = 0;
        func_0046C6B0(moby);
        return;
    }
    moby->f6A++;
}
