/* cflags: @divpad -mvu0-use-vf0-vf8 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 turn_axis;
    f32 pitch_axis;
    f32 strafe_axis;
    f32 thrust_axis;
    u8 pad110[0x90];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x3BA - 0x2F4];
    s16 f3BA;
    u8 pad3BC[0x266D - 0x3BC];
    u8 f266D;
    u8 pad266E[0x2F00 - 0x266E];
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
} Hero;

typedef struct {
    u8 pad0[0x250];
    vu0_q f250;
    u8 pad260[0x58];
    Hero *f2B8;
    u8 pad2BC[0x1C];
    s32 f2D8;
    u8 pad2DC[4];
    u8 f2E0;
    u8 pad2E1[0xF];
    f32 f2F0;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *f170;
    f32 f174;
    u8 pad178[0x5E];
    u8 f1D6;
    u8 pad1D7[0x25];
    f32 thrust;
    u8 pad200[8];
    f32 f208;
    u8 pad20C[4];
    f32 f210;
    u8 pad214[0x18];
    f32 ground_height;
    u8 pad230[0x70];
    vu0_q f2A0;
    f32 tilt_velocity[4];
    f32 tilt_angle[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    f32 fF0;
    f32 pitch;
    f32 yaw;
} Moby;

typedef struct {
    Moby *moby;
    u8 pad4[4];
    f32 position[4];
} Hit;

typedef struct {
    u8 pad0[0xA8];
    u8 control_schemes[0x20];
} Options;

extern s32 D_L05_00222ABC;
extern s32 D_L05_00222AC4;
extern s32 D_L05_00222AC8;
extern Options game_settings;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern s32 is_multiplayer;
extern f32 coll_hit_point[];

__attribute__((weak)) s32 D_L05_00221878 = 0;
__attribute__((weak)) s32 D_L05_0022187C = 1;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 angle_add_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 hover_ship_move_and_collide(Moby *);

/* A matrix row; its w is 0. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, f32 x, f32 y, f32 z) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(x, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(y, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(z, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The inverse of an orthonormal basis: its rows become columns. */
static __inline__ void invert(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
    vu0_transpose(out, out);
}

/* A vector on the ground plane. */
static __inline__ vu0_q ground(f32 x, f32 y) {
    vu0_q zw = vu0_z_const(0);
    vu0_q xy = vu0_quad_xy(x, y);

    return vu0_join(xy, zw);
}

/* A vector turned by three rows; acc as in dot. */
#define turn_rows(v, x, y, z, acc)                                                         \
    __extension__({                                                                        \
        vu0_q r_, p_ = (v), x_ = (x), y_ = (y), z_ = (z);                                  \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x_), "j"(p_));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y_), "j"(p_));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z_), "j"(p_));     \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(p_));              \
        r_;                                                                                \
    })

/* The dot product of two vectors; acc is one variable of the function, as in vu0_sum_acc. */
#define dot(a, b, acc)                                           \
    __extension__({                                              \
        vu0_q saved_[1];                                         \
        saved_[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc); \
        vu0_read_x(saved_[0]);                                        \
    })

static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    v = v > high ? high : v;
    v = v < low ? low : v;
    return v;
}

/* A constant divisor: written in place, -ffast-math turns it into a product. */
static __inline__ f32 ratio(f32 value, f32 whole) {
    return value / whole;
}

/* A stick value in the order of its factors, which -ffast-math would regroup. */
static __inline__ f32 paced(f32 value, f32 rate, f32 sign) {
    return value * rate * sign;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
    return vu0_read_x(saved[1]);
}

/* A vector turned by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];
    vu0_q r = m[3];
    s32 acc;

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %0, %1w" : "+j"(r) : "j"(v), "l"(acc));
    saved[0] = r;
    return r;
}

/* Flies the vehicle for a frame: the pilot's sticks give the thrust and the turn, the speed is damped along the vehicle's own axes,
   and the body leans with the turn and the change of sideways speed. */
s32 hover_ship_steer(Moby *moby) {
    vu0_q inverse[4];
    Vars *vars = moby->vars;
    Pad *pad = 0;
    f32 most = 40.0f;
    vu0_q before;
    f32 forward, turn, sideways, rise;
    f32 invert_y, invert_x;
    s32 result;
    s32 flag, index;
    s32 acc;

    if (D_L05_00222ABC) {
        if (D_L05_00221878) {
            D_L05_00222AC8 = 2;
        } else if (D_L05_0022187C) {
            D_L05_00222AC8 = 2;
            D_L05_00222AC4 = 2;
        } else {
            D_L05_00222AC8 = 0;
        }
    }
    if (vars->f170 && vars->f170->f2B8) {
        if (vars->f170->f2B8->f266D) {
            vars->f170->f2D8 |= 0x800;
        }
        if (!vars->f170->f2B8->f3BA) {
            pad = vars->f170->f2B8->f2F00;
        }
    }
    invert(inverse, moby->basis);
    before = vu0_to_quad(turned(vars->f2A0, inverse));
    turn = 0.0f;
    vars->tilt_velocity[2] *= 0.9f;
    index = vars->f170->f2B8->f2F10;
    flag = game_settings.control_schemes[index];
    sideways = pad ? -pad->strafe_axis : 0.0f;
    invert_y = camera_invert_pitch[flag][index] ? 1.0f : -1.0f;
    invert_x = camera_invert_yaw[flag][index] ? -1.0f : 1.0f;
    vars->f170->f2B8->f2F0 = 0;
    if (!flag) {
        invert_x = 1.0f;
    }
    turn = pad ? -pad->turn_axis * invert_x : 0.0f;
    forward = pad ? -pad->thrust_axis : 0.0f;
    if (vars->thrust < forward) {
        vars->thrust = vars->thrust + 0.120000005f > forward ? forward : vars->thrust + 0.120000005f;
    } else if (vars->thrust > forward) {
        vars->thrust = vars->thrust - 0.09f < forward ? forward : vars->thrust - 0.09f;
    }
    rise = 0.0f;
    if (pad) {
        if (pad->buttons & 0x82) {
            rise = 1.0f;
        }
        if (pad->buttons & 0x41) {
            rise -= 1.0f;
        }
        rise = rise > 1.0f ? 1.0f : rise;
        rise = rise < -1.0f ? -1.0f : rise;
    }
    sideways *= 0.016f;
    turn *= 0.0029321532f;
    if (forward > 0.0f) {
        forward *= 0.020000001f;
    } else {
        forward *= 0.012f;
    }
    if (rise > 0.0f) {
        rise *= 0.016f;
    } else {
        rise *= 0.016f;
    }
    {
        f32 spin = angle_add_pal(vars->tilt_velocity[2], turn);

        spin = spin > 0.20943952f ? 0.20943952f : spin;
        spin = spin < -0.20943952f ? -0.20943952f : spin;
        vars->tilt_velocity[2] = spin;
    }
    moby->yaw = angle_add_pal(moby->yaw, vars->tilt_velocity[2]);
    {
        vu0_q m[3];
        f32 ahead;
        f32 most_speed;

        {
            union {
                vu0_q q;
                f32 f[4];
            } angles;
            vu0_q push, local;

            angles.q = 0;
            angles.f[2] = moby->yaw;
            angles.f[1] = vars->f174;
            euler_basis(m, angles.f[0], angles.f[1], angles.f[2]);
            push = turn_rows(ground(forward, sideways), m[0], m[1], m[2], acc);
            push = vu0_add_z(push, vu0_float_x(rise));
            local = vu0_set_x(local, vu0_float_x(dot(m[0], vars->f2A0, acc)));
            local = vu0_set_y(local, vu0_float_x(dot(m[1], vars->f2A0, acc)));
            local = vu0_set_z(local, vu0_float_x(dot(m[2], vars->f2A0, acc)));
            local = vu0_scale_x(local, vu0_lit_x(0.98f));
            local = vu0_scale_y(local, vu0_lit_x(0.95f));
            local = vu0_scale_z(local, vu0_lit_x(0.95f));
            push = vu0_turn_point_acc(local, m[0], m[1], m[2], push, acc);
            vars->f2A0 = push;
            if (dot(push, push, acc) > 0.0f) {
                vu0_q way = vars->f2A0;

                vu0_normalize(&way);
                ahead = dot(way, m[0], acc);
            } else {
                ahead = 0.0f;
            }
            if (is_multiplayer == 1) {
                if (ahead < 0.0f) {
                    most_speed = lerp_float_pal(12.0f, 24.0f, -ahead);
                } else {
                    most_speed = lerp_float_pal(12.0f, 30.0f, ahead);
                }
            } else {
                if (ahead < 0.0f) {
                    most_speed = lerp_float_pal(14.0f, 24.0f, -ahead);
                } else {
                    most_speed = lerp_float_pal(14.0f, 30.0f, ahead);
                }
            }
        }
        vars->f2A0 = vector_limit_length(vars->f2A0, most_speed * 0.020000001f);
        vars->f170->f2F0 = length_of(vars->f2A0);
        vars->f170->f250 = vars->f2A0;
        result = hover_ship_move_and_collide(moby);
        {
            struct {
                f32 value;
            } tilt;

            ahead = dot(vars->f2A0, m[0], acc);
            ahead = ratio(ahead, 0.6f);
            ahead = ahead > 1.0f ? 1.0f : ahead;
            ahead = ahead < -1.0f ? -1.0f : ahead;
            ahead = lerp_float_pal(0.5f, 1.0f, ahead);
            tilt.value = vars->f208 - vars->f210;
            tilt.value = -tilt.value;
            turn = tilt.value * ahead;
            turn = turn > 0.7f ? 0.7f : turn;
            turn = turn < -0.7f ? -0.7f : turn;
            angle_spring_step(&vars->tilt_angle[0], &vars->tilt_velocity[0], turn, 0.01008f, 0.28800002f, 0.024434611f, 0);
            moby->fF0 = vars->tilt_angle[0];
            if (pad) {
                vars->f174 += paced(pad->pitch_axis, -0.012f, invert_y);
            }
            vars->f174 = clamp(vars->f174, -most * 0.017453292f, most * 0.017453292f);
            moby->pitch = vars->f174;
            turn = (vec_x(turned(vars->f2A0, inverse)) - vec_x(before)) * 45.0f;
            forward = 0.008f;
            if (fabs_asm(turn) <= 0.001f) {
                forward = 0.00080000004f;
            }
            angle_spring_step(&vars->tilt_angle[1], &vars->tilt_velocity[1], turn, forward * 1.44f, 0.28800002f, 0.03490659f, 0);
            vars->tilt_angle[1] = vars->tilt_angle[1] > 0.55f ? 0.55f : vars->tilt_angle[1];
            vars->tilt_angle[1] = vars->tilt_angle[1] < -0.5f ? -0.5f : vars->tilt_angle[1];
            moby->pitch = angle_add_pal(moby->pitch, vars->tilt_angle[1]);
            {
                struct {
                    vu0_q v;
                } start, end;

                start.v = moby->position;
                end.v = vu0_sub_xyz(start.v, vu0_pack(vu0_xy_zero(), vu0_zw_const(0x40A00000)));

                vars->f170->f2E0 = 1;
                if (coll_test_line(&start.v, &end.v, 2, moby, 0)) {
                    f32 *hit = coll_hit_point;

                    vars->ground_height = hit[2];
                    if (vars->f1D6 || (((Moby **)hit)[-2] && ((Moby **)hit)[-2]->class_id == 0x1981)) {
                        vars->f170->f2E0 = 0;
                    }
                }
            }
        }
    }
    return result;
}
