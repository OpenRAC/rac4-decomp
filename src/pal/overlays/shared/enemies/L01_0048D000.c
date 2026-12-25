/* cflags: -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x9F];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad00[0x50];
    vu0_q f50;
    s32 f60;
    u8 pad64[0xD0];
    s32 f134;
    s32 waypoint;
    u8 pad13C[0x2B];
    u8 f167;
    u8 f168;
    u8 f169;
    u8 pad16A;
    u8 f16B;
    u8 pad16C[0x10];
    s32 f17C;
    u8 pad180[0x30];
    s32 pathIndex;
    f32 place;
    f32 speed;
    f32 rate;
    u8 pad1C0[0x10];
    void *f1D0;
    u8 pad1D4[0xB8C];
    vu0_q lookAt;
    u8 padD70[0x20];
    f32 turnSpeed[4];
    Vec4 first;
    vu0_q last;
} Vars;

typedef struct {
    u8 pad00[0x70];
    Vec4 angle;
} Cuboid;

extern vu0_q *level_splines[];
extern Cuboid *D_L01_00222EA0;

extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_004767E0(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 func_L01_0048CCA8(Moby *, Vars *, f32);
extern f32 func_L01_0048CCF0(Vars *, vu0_q *, s32 *, f32, f32);
extern void func_L01_0048CE50(Vars *, vu0_q *, s32, vu0_q *, f32);
extern void func_L01_0048CEE8(Moby *, Vars *, vu0_q, f32 *, f32 *);
extern s32 func_L01_0056E308(void *);
extern s32 func_L01_005A72B8(void *, void *);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length_of(vu0_sub_xyz(a, b));
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 clamp(f32 value, f32 low, f32 high) {
    value = high < value ? high : value;
    value = low > value ? low : value;
    return value;
}

/* Moves a carrier along its path with eased speed and steers its rotation. Returns 0 on the way, 1 at the end while it still turns, 2 when it has arrived. */
s32 func_L01_0048D000(Moby *moby, Vars *vars) {
    Vec4 angle;
    f32 zero;
    s32 index;
    vu0_q *path = level_splines[vars->pathIndex];
    Cuboid *cuboid = &D_L01_00222EA0[vars->waypoint];
    vu0_q position = moby->position;
    f32 target = func_L01_0048CCA8(moby, vars, vars->rate * 20.0f);
    vu0_q direction;
    f32 facing;
    f32 maxSpeed;
    f32 accel;
    f32 rate;
    f32 place;
    f32 fraction;
    s32 result;
    s32 atEnd;

    if (vars->place < 0.0f) {
        vu0_q from = vars->first.q;

        direction = vu0_sub_xyz(path[1], from);
    } else {
        index = vars->place;
        if (index == *(s32 *)path - 1) {
            direction = vu0_sub_xyz(vars->last, path[index + 1]);
        } else {
            vu0_q from = path[index + 1];

            direction = vu0_sub_xyz(path[index + 2], from);
        }
    }
    direction = unit_of(direction);
    facing = dot(direction, moby->basis[0]);
    if (facing <= 0.0f) {
        maxSpeed = 10.0f;
        accel = 5.0f;
    } else {
        facing = facing * 1.3f;
        facing = 1.0f < facing ? 1.0f : facing;
        maxSpeed = 10.0f + facing * 10.0f;
        accel = 5.0f + facing * 5.0f;
    }
    maxSpeed = maxSpeed * vars->rate;
    rate = ((vars->rate + 1.0f) + vars->rate) * 0.33333334f;
    accel = accel * rate;
    zero = 0.0f;
    math_approach_accel(&zero, &vars->speed, target, accel * 0.00040000002f, accel * 0.00040000002f, maxSpeed * 0.020000001f);
    result = 0;
    fraction = func_L01_0048CCF0(vars, path, &index, vars->place, vars->speed);
    vars->place = fraction;
    atEnd = 0;
    if (index >= *(s32 *)path - 1) {
        index = *(s32 *)path - 1;
        atEnd = 1;
    }
    place = fraction;
    fraction = fraction - index;
    if (atEnd && fraction >= 1.0f) {
        if (moby->state == 4 && vars->f168 != 0) {
            if (distance(moby->position, path[1]) < 0.001f) {
                vars->place -= (f32)(*(s32 *)path - 1);
                vars->first.q = path[1];
                vars->first.q = vu0_set_w(vars->first.q, vu0_w_const(0xBF80));
            } else {
                f32 away;

                vars->place -= (f32)*(s32 *)path;
                vars->first.q = moby->position;
                away = distance(moby->position, path[1]);
                vars->first.q = vu0_set_w(vars->first.q, vu0_w_float(away));
            }
            index = vars->place;
            fraction = vars->place - index;
        } else {
            f32 length;

            result = 2;
            fraction = 1.0f;
            length = ((f32 *)&path[index + 1])[3];
            vars->place = place - vars->speed / length;
        }
    }
    func_L01_0048CE50(vars, path, index, &moby->position, fraction);
    if (vars->f167 != 0
        && ((vars->f168 != 0 && moby->state == 4) || (vars->f60 != 0 && func_L01_005A72B8(moby, &vars->f50) != 0))
        && (vars->f17C == 0 || vars->f1D0 == 0 || func_L01_0056E308(vars->f1D0) != 0 || moby->state == 4)) {
        direction = vu0_sub_xyz(vars->lookAt, moby->position);
        func_L01_0048CEE8(moby, vars, position, &angle.f[0], &angle.f[1]);
        angle.f[1] = clamp(func_00454328(angle.f[1], -func_00454208(length_xy(direction), vec_z(direction))), -0.43633232f, 0.43633232f);
        angle.f[2] = func_00454208(vec_x(direction), vec_y(direction));
    } else if (moby->state == 4 && vars->f169 != 0) {
        func_L01_0048CEE8(moby, vars, position, &angle.f[0], &angle.f[1]);
        angle.f[0] = func_00454328(angle.f[0], cuboid->angle.f[0]);
        angle.f[1] = clamp(angle.f[1], -0.43633232f, 0.43633232f);
        angle.f[1] = func_00454328(angle.f[1], cuboid->angle.f[1]);
        angle.f[2] = moby->angle[2];
    } else if (moby->state != 4 && index >= *(s32 *)path - vars->f16B) {
        func_L01_0048CEE8(moby, vars, position, &angle.f[0], &angle.f[1]);
        angle.f[0] = -angle.f[0];
        angle.f[1] = -angle.f[1];
        angle.f[0] = func_00454328(angle.f[0], cuboid->angle.f[0]);
        angle.f[1] = clamp(angle.f[1], -0.43633232f, 0.43633232f);
        angle.f[1] = func_00454328(angle.f[1], cuboid->angle.f[1]);
        angle.f[2] = cuboid->angle.f[2];
    } else {
        s32 lead = 0;

        if ((0.0f < vu0_lane_w(vars->first.q) && index == -1) || (vu0_lane_w(vars->first.q) < 0.0f && index == 0)) {
            if (moby->state != 4 || vars->f134 != -1 || index != -1) {
                lead = 1;
            }
        }
        if ((u8)lead) {
            func_L01_0048CEE8(moby, vars, position, &angle.f[0], &angle.f[1]);
            angle.f[0] = func_00454328(angle.f[0], cuboid->angle.f[0]);
            angle.f[1] = clamp(angle.f[1], -0.43633232f, 0.43633232f);
            angle.f[1] = func_00454328(angle.f[1], cuboid->angle.f[1]);
            angle.f[2] = moby->angle[2];
        } else {
            vu0_q ahead;
            vu0_q to;
            f32 next;

            next = func_L01_0048CCF0(vars, path, &index, vars->place, clamp(vars->speed * 40.0f, 2.0f, 20.0f));
            index = next;
            func_L01_0048CE50(vars, path, index, &ahead, next - index);
            to = vu0_sub_xyz(ahead, moby->position);
            angle.f[0] = 0.0f;
            angle.f[1] = clamp(-func_00454208(length_xy(to), vec_z(to)), -0.43633232f, 0.43633232f);
            angle.f[2] = func_00454208(vec_x(to), vec_y(to));
        }
    }
    func_004767E0(&moby->angle[1], angle.f[1], &vars->turnSpeed[1], 0.0008726647f, 0.0008726647f, 0.10471976f, 0);
    func_004767E0(&moby->angle[2], angle.f[2], &vars->turnSpeed[2], 0.0013962635f, 0.0013962635f, 0.08726647f, 0);
    angle.f[0] = clamp(func_00454328(angle.f[0], vars->turnSpeed[2] * vars->speed * -125.0f), -0.7853982f, 0.7853982f);
    func_004767E0(&moby->angle[0], angle.f[0], &vars->turnSpeed[0], 0.0017453294f, 0.0017453294f, 0.10471976f, 0);
    angle.q = cuboid->angle.q;
    if (result == 2 && vars->f1D0 != 0) {
        if (fabs_asm(angle_distance(moby->angle[0], angle.f[0])) > 0.01f
            || fabs_asm(angle_distance(moby->angle[1], angle.f[1])) > 0.01f
            || fabs_asm(angle_distance(moby->angle[2], angle.f[2])) > 0.01f) {
            result = 1;
        }
    }
    return result;
}
