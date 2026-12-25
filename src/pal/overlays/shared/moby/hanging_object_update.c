/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 swing;
    f32 swing_speed;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 hit;
    u8 pad2D[0x70 - 0x2D];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    f32 angle[3];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
} Target;

typedef struct {
    u8 pad0[0x10];
    vu0_q way;
    u8 pad20[0x29 - 0x20];
    u8 power;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    void *moby;
} Record;

typedef struct {
    u8 pad0[0xC];
    void (*fC)(Moby *);
} Hook;

extern Record D_002424C0[];
extern vu0_q D_00239880[];
extern s32 D_L00_00222390[2];
extern f32 D_002213EC;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_0043FFF0(vu0_q *, vu0_q *, vu0_q *, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 func_00454208(f32, f32);
extern void func_0046C6B0(void *);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern Hook *func_0046DD08(s32, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(void *, s32, s32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void func_004780F0(Moby *, vu0_q, s32, f32, f32);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern f32 hero_find_nearest(const vu0_q *, Target **);
extern void func_L00_005F11F8(Moby *, f32 *, f32 *, f32, f32, f32);
extern void func_L01_0042FA70(vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern f32 func_L01_00598CF0(f32, f32, f32);
extern vu0_q func_L01_005A32E0(void *, vu0_q, f32, f32, f32);
extern vu0_q func_L01_005A3798(void *, s32);

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f ||
        vec_z(p) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

/* The angle from one point to another. */
static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The distance of two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(way, way)), saved));
}

/* The vector turned round. */
static __inline__ vu0_q reversed(vu0_q v) {
    f32 x = -vec_x(v);
    f32 y = -vec_y(v);
    f32 z = -vec_z(v);

    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Lowers a vector. */
static __inline__ void sink(vu0_q *v, vu0_q amount) {
    *v = vu0_sub_z(*v, amount);
}

/* A hanging object that swings and faces its target; once hit it falls, trailing smoke, and blows up where it lands.
 * point is read before it is set, as on the disc: lq $a1, 0xD0($sp) in front of func_L01_005A32E0. */
void hanging_object_update(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q point;

    switch (moby->state) {
    case 0:
        vars->velocity = *(vu0_q *)D_L00_00222390;
        vars->swing = 0.0f;
        vars->swing_speed = 0.0f;
        func_00474368(moby, 1, -1);
        break;
    case 1: {
        Target *target;
        Hit *hit;
        f32 distance;

        func_L00_005F11F8(moby, &vars->swing, &vars->swing_speed, 0.45f, 0.030000001f, -1.0f);
        distance = hero_find_nearest(&moby->pos, &target);
        if (target != 0 && distance < 2500.0f) {
            moby->angle[2] = func_L01_00598CF0(moby->angle[2], heading(target->pos, moby->pos) + 1.5707964f, 0.1f);
            moby->angle[0] = func_L01_00598CF0(
                moby->angle[0],
                -func_00454208(ground_distance(moby->pos, target->pos), vu0_lane_z(target->pos) - vu0_lane_z(moby->pos)), 0.1f);
        }
        if (moby->hit == 0xFF || (&D_002424C0[0] + moby->hit)->moby != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            f32 power;
            f32 speed;
            vu0_q way;

            vars->velocity = hit->way;
            power = (f32)hit->power * 5.0f;
            speed = func_00472EB8(power - power * 0.25f, power + power * 0.25f);
            way = vu0_resize_copy(hit->way, speed * 0.020000001f);
            vars->velocity = way;
            vars->velocity = vector_limit_length(way, 0.44000003f);
            point = func_L01_005A32E0(moby, point, moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
            func_004780F0(moby, point, -1, moby->scale * 12.0f, 13.0f);
            func_004E2EF0(0, 0, moby);
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2:
        if (is_outside(moby->pos)) {
            func_0046C6B0(moby);
        } else {
            vu0_q ahead;
            vu0_q *pos = &moby->pos;
            s32 color;
            s32 other;
            vu0_q normal;
            vu0_q way;
            vu0_q up;
            vu0_q next;
            vu0_q back;

            sink(&vars->velocity, vu0_const_x(0x3BC49BA6));
            next = *pos;
            next = vu0_add_xyz(next, vars->velocity);
            ahead = vu0_add_xyz(*pos, vu0_scale_xyz(vars->velocity, vu0_const_x(0x40800000)));
            if (D_002213EC < 0.9f) {
                back = vu0_set_xyz(back, reversed(vars->velocity));
                back = vu0_scale_xyz(back, vu0_const_x(0x3EB33333));
                point = func_L01_005A32E0(moby, point, moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
                {
                    /* FAKEMATCH: sparks along the way back. A nested function, only so that point lives on the stack; the result of func_L01_005A32E0 goes straight into it. */
                    __inline__ void trail(vu0_q way, f32 size) {
                        func_L01_0042FA70(point, way, -100000.0f, size, -5.0f, 0x1E, 7, 5, 2, 0x40, 0);
                    }

                    trail(back, moby->scale * 25.0f);
                }
            }
            if (coll_test_line(pos, &ahead, 0x82, 0, 0)) {
                Hook *hook;

                func_0046CAB8(moby, &color, &other);
                normal = D_00239880[0];
                vu0_normalize(&normal);
                way = vars->velocity;
                up = func_L01_005A3798(moby, 1);
                func_0043FFF0(&way, &normal, &up, 0.4f, 0.2f);
                func_0047BFE0(moby, color, way, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)func_00472EB8(2.0f, 4.0f),
                              moby->scale * 13.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, way);
                hook = func_0046DD08(0x2682, 0, 0x28);
                if (hook != 0 && hook->fC != 0) {
                    hook->fC(moby);
                }
                func_004E2EF0(1, 0, moby);
                func_0046C6B0(moby);
            } else {
                moby->pos = next;
            }
        }
        break;
    }
}
