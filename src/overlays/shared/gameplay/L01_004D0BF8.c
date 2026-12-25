/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef union {
    vu0_q v;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad0[0x38];
    void (*f38)(void *);
    void (*f3C)(void *, s32, s32, s32, s32);
} Table;

typedef struct {
    f32 progress;
    s32 team;
    s32 other_team;
    u8 padC[4];
    s32 player_index;
    s32 f14;
    u8 pad18[4];
    f32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    u32 f2C;
    f32 f30;
    s32 f34;
    f32 f38;
    u8 pad3C[4];
    f32 turn_speed;
    u8 pad44[0x10];
    f32 rest_height;
    u8 pad58[8];
    vu0_q f60;
    f32 f70;
} Vars;

typedef struct {
    u8 pad0[0x10];
    Vec4 f10;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    union { u16 h; u8 b; } f34;
    u8 pad36[0x54 - 0x36];
    u8 f54;
    u8 pad55[0x67 - 0x55];
    u8 f67;
    u8 pad68[2];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *pvars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Object;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x27B - 0x1C];
    u8 f27B;
} Seat;

typedef struct {
    u8 pad0[0x14];
    Table *f14;
    u8 pad18[0xA0 - 0x18];
    Vec4 fA0;
    u8 padB0[8];
    f32 fB8;
    u8 padBC[0x120 - 0xBC];
    Vec4 f120;
    u8 pad130[0x370 - 0x130];
    s32 f370;
    u8 pad374[0x648 - 0x374];
    s32 f648;
    s32 f64C;
    u8 pad650[0x17A0 - 0x650];
    f32 f17A0;
    u8 pad17A4[0x22F0 - 0x17A4];
    s32 f22F0;
    u8 pad22F4[0x230A - 0x22F4];
    u8 f230A;
    u8 pad230B[0x2318 - 0x230B];
    s32 f2318;
    u8 pad231C[0x25CC - 0x231C];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x266D - 0x25D8];
    u8 f266D;
    u8 pad266E[0x2CE8 - 0x266E];
    f32 f2CE8;
    u8 pad2CEC[0x2EE8 - 0x2CEC];
    s32 f2EE8;
    u8 pad2EEC[4];
    Object *f2EF0;
    u8 pad2EF4[8];
    Seat *f2EFC;
    s32 f2F00;
    u8 pad2F04[0x10];
    s32 f2F14;
    s32 f2F18;
} Player;

typedef struct {
    s32 mode;
} Game;

extern Game D_0021E824;
extern s8 *match_rules;
extern vu0_q D_00242360[];
extern Player *hero_pointers[];

extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 math_atan2(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_approach_directed(f32 *, f32, f32, s32);
extern s32 func_0048F878(s32, s32, s32, s32);
extern void hero_set_anim(void *, s32, s32, f32, s32);
extern void func_L01_004D0880(void *, s32, s32, s32, s32, s32, f32);
extern void func_L01_004D0978(void *, s32);
extern s32 func_L01_004D0A00(void *);
extern void func_L01_004D0A28(void *, s32);
extern s32 func_L01_006B3D48(void *, s32, s32);

/* Returns the smaller of two floats. */
static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

/* Returns the larger of two floats. */
static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

/* Returns the length of a vector in the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Returns the dot product of the x, y and z of two vectors. */
static __inline__ f32 dot(const vu0_q *a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(*a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Builds a vector from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sine and cosine of the three angles. */
#define GET_PAIRS(angles, qx, qy, qz, vf15)    \
    qx = vu0_call_c60(angles[0], vf15);        \
    qy = vu0_call_c60(angles[1], vf15);        \
    qz = vu0_call_c60(angles[2], vf15)

/* Three angles to a matrix. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q qx, qy, qz;

    vu0_store_unit(&m[3]);
    GET_PAIRS(angle, qx, qy, qz, vf15);
    sc[0] = vec_x(qx);
    sc[1] = vec_x(__builtin_prot3w(qx));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(qy);
    sc[1] = vec_x(__builtin_prot3w(qy));
    sy = sc[0];
    cy = sc[1];
    sc[0] = vec_x(qz);
    sc[1] = vec_x(__builtin_prot3w(qz));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Returns a vector transformed by a four-row matrix. */
static __inline__ vu0_q turned4(vu0_q v, const vu0_q *m) {
    vu0_q turned[1];

    turned[0] = vu0_turn4(v, m);
    return turned[0];
}

/* A vector on the ground of a length at an angle; w comes from v. */
static __inline__ vu0_q direction(vu0_q v, f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const_q(0, 0)));
}

/* The direction of a sine and cosine on the ground; w comes from v. */
static __inline__ vu0_q unit_direction(vu0_q v, f32 angle, u64 zw) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(sc[1], sc[0]), zw));
}

/* Returns a vector scaled to the given length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* The length of v's x, y and z. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q sum, root;
    vu0_q saved[2];

    sum = vu0_reduce_xyz(vu0_square(v), vu0_ones());
    root = vu0_sqrt_x(&saved[0], sum);
    saved[1] = root;
    return vu0_read_x(root);
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Stores four floats as a vector. */
static __inline__ void set_vector(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

/* Returns whether a is less than b. */
static __inline__ s32 is_below(f32 a, f32 b) {
    s32 result = a < b;

    return (u8)result;
}

/* Returns whether a is greater than b. */
static __inline__ s32 is_above(f32 a, f32 b) {
    s32 result = a > b;

    return (u8)result;
}

/* Returns whether two floats are equal. */
static __inline__ s32 is_equal(f32 a, f32 b) {
    s32 result = a == b;

    return (u8)result;
}

/* Limits x to the range low to high. */
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    return larger(low, smaller(high, x));
}

/* A byte the compiler does not widen. */
typedef struct {
    u8 f;
} Flag;

/* Returns whether the player is in state 0x31 on a seat whose flag is set. */
static __inline__ s32 is_riding(Player *player) {
    Flag riding;

    riding.f = 0;
    if (player->f2EFC != 0 && player->f2EFC->f27B != 0) {
        riding.f = player->f25CC == 0x31;
    }
    return riding.f;
}

/* Divides an amount by a rate. */
static __inline__ f32 per_frame(f32 amount, f32 rate) {
    return amount / rate;
}

/* The angle from one point to another. */
static __inline__ f32 angle_to(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Updates a wheel that a player grips and turns: waits for a player in state 1, walks the player around it in
 * states 3 and 4 and adds the angle turned to the progress, and lowers it in state 5. The direction the player
 * faces (facing) is read before it is set, as on the disc: only its w is left. */
void func_L01_004D0BF8(Object *crank) {
    Vars *vars = crank->pvars;
    Player *player;

    if (vars == 0) {
        crank->yaw = angle_add(crank->yaw, 0.104719765f);
        return;
    }
    player = 0;
    if (crank->f20 != 0 && vars->player_index >= 0) {
        player = hero_pointers[vars->player_index];
    }
    if (player != 0 && player->f25CC != 0x37) {
        func_L01_004D0A28(crank, 1);
        return;
    }
    if (player != 0 && player->f266D != 0) {
        s32 before = vars->f1C * 10.0f;
        s32 now = vars->progress * 10.0f;
        if (crank->f20 >= 3 && crank->f20 <= 4 && before != now) {
            func_L01_004D0880(crank, vars->team, vars->other_team, 0, 0, 250, vars->progress);
        }
    }
    vars->f1C = vars->progress;
    if (player == 0 && vars->player_index >= 0) {
        vars->player_index = -1;
        if ((u32)(crank->f20 - 3) < 2) {
            moby_set_state(crank, 1, -1);
        }
    }
    switch (crank->f20) {
    case 0: {
        vu0_q top;
        vu0_q bottom;

        func_L01_006B3D48(crank, -1, 1);
        vars->team = 10;
        vars->other_team = 10;
        top = crank->f10.v;
        bottom = crank->f10.v;
        top = vu0_add_z(top, vu0_const_x(0x3F000000));
        bottom = vu0_sub_z(bottom, vu0_const_x(0x3F000000));
        if (coll_test_line(&top, &bottom, 0x1002, crank, 0)) {
            crank->f10.v = D_00242360[0];
            crank->f10.v = vu0_sub_z(crank->f10.v, vu0_const_x(0x3E99999A));
        }
        vars->rest_height = vu0_lane_z(crank->f10.v);
        crank->f10.v = vu0_set_z(crank->f10.v, vu0_float_x(vars->rest_height));
        vars->f14 = 0;
        vars->f24 = vars->progress;
        moby_set_state(crank, 1, -1);
        vars->f60 = 0;
        vars->f20 = -1;
        vars->player_index = -1;
        break;
    }
    case 1: {
        s32 i;

        if (is_below(vec_z(crank->f10.v), vars->rest_height)) {
            crank->f10.v = vu0_add_z(crank->f10.v, vu0_const_x(0x3D4CCCCE));
        }
        if (is_above(vec_z(crank->f10.v), vars->rest_height)) {
            crank->f10.v = vu0_set_z(crank->f10.v, vu0_float_x(vars->rest_height));
        }
        if ((crank->f34.b ^ 1) & 1) {
            for (i = 0; i < 10; i++) {
                f32 angle;
                f32 height;
                f32 distance;
                s32 pressed;

                player = hero_pointers[i];
                if (player == 0 || player->f266D == 0) {
                    continue;
                }
                if (player->f25CC == 0x31 || player->f2F18 != 0) {
                    continue;
                }
                if (player->f25D4 == 0x14 || player->f2EE8 != 0) {
                    continue;
                }
                angle = angle_distance(player->fB8, angle_to(crank->f10.v, player->fA0.v));
                height = fabs_asm(vu0_lane_z(player->fA0.v) - 0.3f - vu0_lane_z(crank->f10.v));
                pressed = func_0048F878(0x80, 12, 0, player->f2F00);
                distance = length_xy(vu0_sub_xyz(crank->f10.v, player->fA0.v));
                if (distance < 3.0f && player->f230A == 0) {
                    if (angle < 1.9198622f && height < 0.2f && vars->f2C >= 91 && player->f2318 == 1 &&
                        player->f22F0 != 0 && pressed != 0 && is_equal(vu0_lane_z(crank->f10.v), vars->rest_height)) {
                        s32 clear = 1;
                        s32 j;

                        vars->f70 = 0.0f;
                        for (j = 0; j < 10; j++) {
                            Player *other = hero_pointers[j];
                            if (other == 0 || other == player || other->f2F14 == player->f2F14) {
                                continue;
                            }
                            if (other->f25D4 == 0x14) {
                                continue;
                            }
                            if (length_xyz(vu0_sub_xyz(crank->f10.v, other->fA0.v)) < 4.5f) {
                                clear = 0;
                                break;
                            }
                        }
                        if (D_0021E824.mode == 1) {
                            if (player->f2F14 == vars->team && (vars->progress < -0.95f || vars->progress > 0.95f)) {
                                clear = 0;
                            }
                        } else {
                            if (player->f2F14 == vars->team && vars->progress > 0.95f) {
                                clear = 0;
                            }
                        }
                        if (D_0021E824.mode == 1 && match_rules[0x23] != 0 && vars->team != 10 &&
                            (vars->progress < -0.95f || vars->progress > 0.95f)) {
                            clear = 0;
                        }
                        if (clear) {
                            if (func_L01_004D0A00(crank) == 0) {
                                func_L01_004D0978(crank, i);
                            }
                            break;
                        }
                    } else {
                        /* FAKEMATCH: two tests with nothing in them, what is left of a message. The disc still compares the distance with 3
                         * here and drops the result, and the uses of the three limits decide their registers ($f24 to $f26). */
                        if (distance < 3.0f && angle < 1.9198622f) {
                        }
                        if (height < 0.2f) {
                        }
                    }
                }
            }
        }
        if (vars->player_index == -1) {
            vars->f2C++;
            if (D_0021E824.mode == 1 && vars->team != vars->other_team) {
                f32 step = per_frame(vars->f28 * 6.2831855f, 60.0f);
                f32 target = 0.0f;
                f32 now;

                if (vars->team == 0) {
                    target = -1.0f;
                } else if (vars->team == 1) {
                    target = 1.0f;
                }
                if (vars->progress != target) {
                    now = vars->f30 / (vars->f28 * 6.2831855f);
                    if (now > target) {
                        vars->f30 -= step;
                        now = vars->f30 / (vars->f28 * 6.2831855f);
                        if (now < target) {
                            now = target;
                        }
                    } else if (now < target) {
                        vars->f30 += step;
                        now = vars->f30 / (vars->f28 * 6.2831855f);
                        if (now > target) {
                            now = target;
                        }
                    }
                    vars->progress = clamp(now, -1.0f, 1.0f);
                }
            }
        }
        break;
    }
    case 3: {
        if (player->f266D == 0 && player->f25CC != 0x37) {
            player->f14->f3C(player, 0x37, 1, 0, 1);
        }
        vars->other_team = player->f2F14;
        {
            f32 rot[4] __attribute__((aligned(16)));
            vu0_q matrix[4];
            vu0_q dir;
            vu0_q facing;
            vu0_q step;
            vu0_q moved;
            f32 speed;
            f32 back;
            f32 start;
            f32 angle;
            f32 z;
            f32 length;
            f32 change;
            f32 ground;
            s32 release;

            dir = 0;
            player->f2EF0->f34.h |= 0x8000;
            set_vector(rot, 0.0f, 0.0f, player->f2CE8, 0.0f);
            if (player->f266D != 0) {
                rot[2] = player->f2EFC->f18;
            }
            start = angle_to(crank->f10.v, player->fA0.v);
            release = 0;
            if ((func_0048F878(0x80, 7, 0, player->f2F00) && player->f370 > 60) ||
                length_xy(vu0_sub_xyz(crank->f10.v, player->fA0.v)) >= 4.0f || is_riding(player)) {
                release = 1;
            }
            if ((u8)release && player->f266D != 0) {
                func_L01_004D0A28(crank, 1);
                if (vars->f34 != 0 && vars->progress == 1.0f) {
                    moby_set_state(crank, 5, -1);
                } else {
                    moby_set_state(crank, 1, -1);
                }
                return;
            }
            if (vars->progress != 1.0f) {
                dir = vu0_set_xy(0, vu0_join(vu0_quad_floats(-player->f120.f[0], -player->f120.f[1]), vu0_pair_const_q(0, 0)));
            }
            length = length_xy(dir);
            if (length > 1.0f) {
                dir = vu0_scale_xyz(dir, vu0_float_x(1.0f / length));
            }
            euler_basis(matrix, rot);
            dir = turned4(dir, matrix);
            facing = unit_direction(facing, player->f2EF0->yaw, vu0_pair_const(0, 0));
            change = dot(&vars->f60, dir) - vars->turn_speed;
            change = smaller(0.0015277779f, change);
            change = larger(-0.0015277779f, change);
            vars->f60 = dir;
            speed = vars->turn_speed + change;
            speed = smaller(0.06166667f, speed);
            speed = larger(0.0f, speed);
            vars->turn_speed = speed;
            if (fabs_asm(speed) < 0.00038194447f) {
                vars->turn_speed = 0.0f;
            }
            moved = vu0_resize_at(&facing, vars->turn_speed);
            set_vec(&step, &moved);
            if (player->f648 & 2) {
                if (player->f2EF0->f54 == 0x1B) {
                    hero_set_anim(player, 0x1C, 0, 7.0f, 0);
                }
            }
            if (player->f2EF0->f54 != 0x1B && player->f64C == 0) {
                if (player->f2EF0->f54 == 0x1D && fabs_asm(vars->turn_speed) == 0.0f) {
                    hero_set_anim(player, 0x1C, 0, 14.0f, 0);
                } else if (player->f2EF0->f54 == 0x1C) {
                    if (vars->turn_speed > 0.0f && vars->progress != 1.0f) {
                        hero_set_anim(player, 0x1D, 0, 14.0f, 0);
                    }
                } else if (player->f2EF0->f54 == 0x1D && vars->turn_speed > 0.037000004f) {
                    hero_set_anim(player, 0x1E, 0, 14.0f, 0);
                } else if (player->f2EF0->f54 == 0x1E && vars->turn_speed < 0.024666669f) {
                    hero_set_anim(player, 0x1D, 0, 16.0f, 0);
                } else if (vars->progress == 1.0f) {
                    hero_set_anim(player, 0x1C, 0, 14.0f, 0);
                }
            }
            z = vec_z(player->fA0.v);
            player->fA0.v = vu0_add_xyz(player->fA0.v, step);
            angle = angle_to(crank->f10.v, player->fA0.v);
            step = direction(step, angle, -1.05f);
            {
                vu0_q offset = vu0_sub_xyz(vu0_add_xyz(crank->f10.v, step), player->fA0.v);

                offset = vu0_set_z(offset, vu0_const_x(0));
                back = -length_xy(offset);
                game_spring(&back, &vars->f70, 0.0f, 0.015f, 0.3f, 0.116666675f);
                offset = resized(offset, vars->f70);
                player->fA0.v = vu0_add_xyz(player->fA0.v, offset);
            }
            player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(z));
            player->f17A0 = angle_add(1.5707964f, angle);
            angle_approach_directed(&player->fB8, player->f17A0, 0.104719765f, 0);
            vars->f38 += 0.0027222223f;
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_float_x(vars->f38 - 2.0f));
            ground = collision_ground_height(player->fA0.v, 0, 0, 0.5f, 32.0f);
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_const_x(0x40000000));
            if (is_below(vec_z(player->fA0.v), ground)) {
                player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(ground));
                vars->f38 = 0.0f;
            }
            if (player->f2EF0->f54 != 0x1B) {
                f32 target = angle_add(-0.2617994f, angle);
                angle_approach_directed(&crank->yaw, target, 0.052359883f, 0);
                if (angle_sub(crank->yaw, target) > 1.0471976f) {
                    crank->yaw = angle_sub(crank->yaw, 1.0471976f);
                } else if (angle_sub(crank->yaw, target) < -1.0471976f) {
                    crank->yaw = angle_add(crank->yaw, 1.0471976f);
                }
            }
            vars->f30 += angle_distance(angle, start);
            vars->progress = clamp(vars->f30 / (vars->f28 * 6.2831855f), -1.0f, 1.0f);
            if (player->f266D == 0) {
                if (vars->progress == 1.0f) {
                    vars->progress = 0.999f;
                } else if (vars->progress == -1.0f) {
                    vars->progress = -0.999f;
                }
            }
            player->f14->f38(player);
            if (vars->progress == 1.0f) {
                s32 delay;

                vars->f20 = vars->player_index;
                vars->team = player->f2F14;
                crank->f67 = 1;
                crank->f6A++;
                delay = 120;
                if (vars->f34 == 0) {
                    delay = 0;
                }
                if (crank->f6A > delay + 60 && player->f266D != 0) {
                    func_L01_004D0A28(crank, 1);
                    if (vars->f34 != 0) {
                        moby_set_state(crank, 5, -1);
                    } else {
                        moby_set_state(crank, 1, -1);
                    }
                }
            }
        }
        break;
    }
    case 4: {
        if (player->f266D == 0 && player->f25CC != 0x37) {
            player->f14->f3C(player, 0x37, 1, 0, 1);
        }
        vars->other_team = player->f2F14;
        {
            vu0_q matrix[4];
            f32 rot[4] __attribute__((aligned(16)));
            vu0_q dir;
            vu0_q facing;
            vu0_q step;
            vu0_q moved;
            f32 speed;
            f32 back;
            f32 start;
            f32 angle;
            f32 z;
            f32 length;
            f32 change;
            f32 ground;
            s32 release;

            dir = 0;
            set_vector(rot, 0.0f, 0.0f, player->f2CE8, 0.0f);
            if (player->f266D != 0) {
                rot[2] = player->f2EFC->f18;
            }
            start = angle_add(angle_to(crank->f10.v, player->fA0.v), 3.1415927f);
            release = 0;
            if ((func_0048F878(0x80, 7, 0, player->f2F00) && player->f370 > 60) ||
                length_xy(vu0_sub_xyz(crank->f10.v, player->fA0.v)) >= 4.0f || is_riding(player)) {
                release = 1;
            }
            if ((u8)release && player->f266D != 0) {
                func_L01_004D0A28(crank, 1);
                moby_set_state(crank, 1, -1);
                return;
            }
            if (vars->progress > -1.0f) {
                dir = vu0_set_zw(player->f120.v, vu0_join(vu0_pair_const(0, 0), vu0_pair_const(0, 0)));
            }
            length = length_xy(dir);
            if (length > 1.0f) {
                dir = vu0_scale_xyz(dir, vu0_float_x(1.0f / length));
            }
            euler_basis(matrix, rot);
            dir = turned4(dir, matrix);
            facing = unit_direction(facing, player->f2EF0->yaw, vu0_pair_const(0, 0));
            change = dot(&vars->f60, dir) - vars->turn_speed;
            change = smaller(0.0015277779f, change);
            change = larger(-0.0015277779f, change);
            vars->f60 = dir;
            speed = vars->turn_speed + change;
            speed = smaller(0.06166667f, speed);
            speed = larger(0.0f, speed);
            vars->turn_speed = speed;
            if (fabs_asm(speed) < 0.00038194447f) {
                vars->turn_speed = 0.0f;
            }
            moved = vu0_resize_copy(facing, vars->turn_speed);
            set_vec(&step, &moved);
            if (player->f648 & 2) {
                if (player->f2EF0->f54 == 0x1B) {
                    hero_set_anim(player, 0x1C, 0, 7.0f, 0);
                }
            }
            if (player->f2EF0->f54 != 0x1B && player->f64C == 0) {
                if (player->f2EF0->f54 == 0x1D && fabs_asm(vars->turn_speed) == 0.0f) {
                    hero_set_anim(player, 0x1C, 0, 14.0f, 0);
                } else if (player->f2EF0->f54 == 0x1C) {
                    if (vars->turn_speed > 0.0f && vars->progress > -1.0f) {
                        hero_set_anim(player, 0x1D, 0, 14.0f, 0);
                    }
                } else if (player->f2EF0->f54 == 0x1D && vars->turn_speed > 0.037000004f) {
                    hero_set_anim(player, 0x1E, 0, 14.0f, 0);
                } else if (player->f2EF0->f54 == 0x1E && vars->turn_speed < 0.024666669f) {
                    hero_set_anim(player, 0x1D, 0, 16.0f, 0);
                } else if (vars->progress == -1.0f) {
                    hero_set_anim(player, 0x1C, 0, 14.0f, 0);
                }
            }
            z = vec_z(player->fA0.v);
            player->fA0.v = vu0_add_xyz(player->fA0.v, step);
            angle = angle_add(angle_to(crank->f10.v, player->fA0.v), 3.1415927f);
            step = direction(step, angle, 1.05f);
            {
                vu0_q offset = vu0_sub_xyz(vu0_add_xyz(crank->f10.v, step), player->fA0.v);

                offset = vu0_set_z(offset, vu0_const_x(0));
                back = -length_xy(offset);
                game_spring(&back, &vars->f70, 0.0f, 0.015f, 0.3f, 0.116666675f);
                offset = resized(offset, vars->f70);
                player->fA0.v = vu0_add_xyz(player->fA0.v, offset);
            }
            player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(z));
            player->f17A0 = angle_add(1.5707964f, angle);
            angle_approach_directed(&player->fB8, player->f17A0, 0.104719765f, 0);
            vars->f38 += 0.0027222223f;
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_float_x(vars->f38 - 2.0f));
            ground = collision_ground_height(player->fA0.v, 0, 0, 0.5f, 32.0f);
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_const_x(0x40000000));
            if (is_below(vec_z(player->fA0.v), ground)) {
                player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(ground));
                vars->f38 = 0.0f;
            }
            if (player->f2EF0->f54 != 0x1B) {
                f32 target = angle_add(0.2617994f, angle);
                angle_approach_directed(&crank->yaw, target, 0.052359883f, 0);
                if (angle_sub(crank->yaw, target) > 1.0471976f) {
                    crank->yaw = angle_sub(crank->yaw, 1.0471976f);
                } else if (angle_sub(crank->yaw, target) < -1.0471976f) {
                    crank->yaw = angle_add(crank->yaw, 1.0471976f);
                }
            }
            vars->f30 -= angle_distance(angle, start);
            vars->progress = clamp(vars->f30 / (vars->f28 * 6.2831855f), -1.0f, 1.0f);
            if (player->f266D == 0) {
                if (vars->progress == 1.0f) {
                    vars->progress = 0.999f;
                } else if (vars->progress == -1.0f) {
                    vars->progress = -0.999f;
                }
            }
            player->f14->f38(player);
            if (vars->progress == -1.0f) {
                s32 delay;

                vars->team = player->f2F14;
                crank->f67 = 1;
                crank->f6A++;
                delay = 120;
                if (vars->f34 == 0) {
                    delay = 0;
                }
                vars->f20 = vars->player_index;
                if (crank->f6A >= delay + 60 && player->f266D != 0) {
                    func_L01_004D0A28(crank, 1);
                    moby_set_state(crank, 1, -1);
                }
            }
        }
        break;
    }
    case 5: {
        f32 low = vars->rest_height - 0.5f;

        if (is_above(vec_z(crank->f10.v), low)) {
            crank->f10.v = vu0_sub_z(crank->f10.v, vu0_const_x(0x3D4CCCCE));
        }
        if (is_below(vec_z(crank->f10.v), low)) {
            crank->f10.v = vu0_set_z(crank->f10.v, vu0_float_x(low));
        }
        func_L01_004D0A28(crank, 0);
        break;
    }
    }
}
