/* Not matching yet: SIZE ours 7976 / disc 7964 (tools/try_func.py func_L01_004D0BF8 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "vu0.h"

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
    f32 f0;
    s32 f4;
    s32 f8;
    u8 padC[4];
    s32 f10;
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
    f32 f40;
    u8 pad44[0x10];
    f32 f54;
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
    Vars *fAC;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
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

extern s32 D_0021E824;
extern s8 *D_0021DFF0;
extern const vu0_q D_00222080[];
extern vu0_q D_00242360[];
extern Player *D_003660F8[];

extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern f32 func_004539F0(f32, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00473A88(void *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern f32 func_004758E8(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_00475D18(f32, f32, f32 *, s32);
extern s32 func_0048F878(s32, s32, s32, s32);
extern void func_00522E38(void *, s32, s32, s32, f32);
extern void func_L01_004D0880(void *, s32, s32, s32, s32, s32, f32);
extern void func_L01_004D0978(void *, s32);
extern s32 func_L01_004D0A00(void *);
extern void func_L01_004D0A28(void *, s32);
extern void func_L01_006B3D48(void *, s32, s32);

/* The sine and the cosine of an angle, from the resident VU0 microprogram at 0xC60. */
static __inline__ void sin_cos(f32 angle, f32 *s, f32 *c) {
    f32 out[4];
    s32 high;
    f32 x, y;
    vu0_q pair;

    __asm__("mfc1 %0, %1" : "=r"(pair) : "f"(angle));
    __asm__("qmtc2.ni %1, $vf15" : "=m"(out[2]) : "r"(pair));
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "0"(pair), "m"(out[2]) : "vf15");
    x = vec_x(pair);
    __asm__("prot3w %0, %1" : "=r"(high) : "r"(pair));
    __asm__("mtc1 %1, %0" : "=f"(y) : "r"(high));
    out[0] = x;
    out[1] = y;
    *s = x;
    *c = y;
}

static __inline__ u64 pair(s32 lo, s32 hi) {
    u64 result;
    __asm__("pextlw %0, %1, %2" : "=r"(result) : "r"(hi), "r"(lo));
    return result;
}

static __inline__ u64 pair_zero(s32 lo) {
    u64 result;
    __asm__("pextlw %0, %1, %2" : "=r"(result) : "r"(0), "r"(lo));
    return result;
}

/* The rotation matrix of three angles. */
static __inline__ void matrix_from_angles(vu0_q *out, f32 *angles) {
    f32 sx, cx, sy, cy, sz, cz;

    sin_cos(angles[0], &sx, &cx);
    sin_cos(angles[1], &sy, &cy);
    sin_cos(angles[2], &sz, &cz);
    out[0] = vu0_pack(pair(vu0_word(cy * cz), vu0_word(cy * sz)), pair_zero(vu0_word(-sy)));
    out[1] = vu0_pack(pair(vu0_word(cz * (sx * sy) - cx * sz), vu0_word(cx * cz + sx * sy * sz)), pair_zero(vu0_word(cy * sx)));
    out[2] = vu0_pack(pair(vu0_word(cx * sy * cz + sx * sz), vu0_word(-cz * sx + cx * sy * sz)), pair_zero(vu0_word(cx * cy)));
    __asm__("sqc2 $vf0, %0" : "=m"(out[3]));
}

/* v turned by a matrix. */
static __inline__ vu0_q transform(vu0_q v, vu0_q *m) {
    vu0_q out[1];
    vu0_q r;
    s32 acc;

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=r"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %1, %2y" : "=r"(acc) : "j"(m[1]), "j"(v), "0"(acc));
    __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=r"(acc) : "j"(m[2]), "j"(v), "0"(acc));
    __asm__("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[3]), "j"(v), "r"(acc));
    out[0] = r;
    return vu0_copy(r);
}

/* The length of v's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q sum, root;
    vu0_q saved[2];

    sum = vu0_square(v);
    __asm__("vaddy.x %0, %0, %0y" : "+j"(sum));
    root = vu0_sqrt_x(&saved[0], sum);
    saved[1] = root;
    return vu0_read_x(root);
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

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_scheduled_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The x and y of other with the z and w of v. */
static __inline__ vu0_q set_xy(vu0_q v, vu0_q other) {
    __asm__("vmove.xy %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/* The z and w of other with the x and y of v. */
static __inline__ vu0_q set_zw(vu0_q v, vu0_q other) {
    __asm__("vmove.zw %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/* The x, y and z of other with the w of v. */
static __inline__ vu0_q set_xyz(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}

static __inline__ void set_vector(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static __inline__ s32 is_below(f32 a, f32 b) {
    s32 result = a < b;

    return (u8)result;
}

static __inline__ s32 is_above(f32 a, f32 b) {
    s32 result = a > b;

    return (u8)result;
}

static __inline__ s32 is_equal(f32 a, f32 b) {
    s32 result = a == b;

    return (u8)result;
}

static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = x < high ? x : high;
    return x > low ? x : low;
}

static __inline__ s32 is_riding(Player *player) {
    s32 riding = 0;

    if (player->f2EFC != 0 && player->f2EFC->f27B != 0) {
        riding = player->f25CC == 0x31;
    }
    return (u8)riding;
}

static __inline__ f32 per_frame(f32 amount, f32 rate) {
    return amount / rate;
}

/* The angle from one point to another. */
static __inline__ f32 angle_to(vu0_q to, vu0_q from) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Updates a wheel that a player grips and turns: waits for a player in state 1, walks the player around it in
 * states 3 and 4 and adds the angle turned to the progress, and lowers it in state 5. */
void func_L01_004D0BF8(Object *object) {
    Vars *vars = object->fAC;
    Player *player;

    if (vars == 0) {
        object->fF8 = func_00453B10(object->fF8, 0.104719765f);
        return;
    }
    player = 0;
    if (object->f20 != 0 && vars->f10 >= 0) {
        player = D_003660F8[vars->f10];
    }
    if (player != 0 && player->f25CC != 0x37) {
        func_L01_004D0A28(object, 1);
        return;
    }
    if (player != 0 && player->f266D != 0) {
        s32 before = vars->f1C * 10.0f;
        s32 now = vars->f0 * 10.0f;
        if (object->f20 >= 3 && object->f20 <= 4 && before != now) {
            func_L01_004D0880(object, vars->f4, vars->f8, 0, 0, 250, vars->f0);
        }
    }
    vars->f1C = vars->f0;
    if (player == 0 && vars->f10 >= 0) {
        vars->f10 = -1;
        if ((u32)(object->f20 - 3) < 2) {
            func_00473A88(object, 1, -1);
        }
    }
    switch (object->f20) {
    case 0: {
        vu0_q top;
        vu0_q bottom;

        func_L01_006B3D48(object, -1, 1);
        vars->f4 = 10;
        vars->f8 = 10;
        top = object->f10.v;
        bottom = object->f10.v;
        top = vu0_add_z(top, vu0_const_x(0x3F000000));
        bottom = vu0_sub_z(bottom, vu0_const_x(0x3F000000));
        if (func_00441088(&top, &bottom, 0x1002, object, 0)) {
            object->f10.v = D_00242360[0];
            object->f10.v = vu0_sub_z(object->f10.v, vu0_const_x(0x3E99999A));
        }
        vars->f54 = object->f10.f[2];
        object->f10.v = vu0_set_z(object->f10.v, vu0_float_x(vars->f54));
        vars->f14 = 0;
        vars->f24 = vars->f0;
        func_00473A88(object, 1, -1);
        vars->f60 = 0;
        vars->f20 = -1;
        vars->f10 = -1;
        break;
    }
    case 1: {
        s32 i;

        if (is_below(vec_z(object->f10.v), vars->f54)) {
            object->f10.v = vu0_add_z(object->f10.v, vu0_const_x(0x3D4CCCCE));
        }
        if (is_above(vec_z(object->f10.v), vars->f54)) {
            object->f10.v = vu0_set_z(object->f10.v, vu0_float_x(vars->f54));
        }
        if ((object->f34.b ^ 1) & 1) {
            for (i = 0; i < 10; i++) {
                f32 angle;
                f32 height;
                f32 distance;
                s32 pressed;

                player = D_003660F8[i];
                if (player == 0 || player->f266D == 0) {
                    continue;
                }
                if (player->f25CC == 0x31 || player->f2F18 != 0) {
                    continue;
                }
                if (player->f25D4 == 0x14 || player->f2EE8 != 0) {
                    continue;
                }
                angle = func_00453BF8(player->fB8, angle_to(object->f10.v, player->fA0.v));
                height = fabs_asm(player->fA0.f[2] - 0.3f - object->f10.f[2]);
                pressed = func_0048F878(0x80, 12, 0, player->f2F00);
                distance = length_xy(vu0_sub_xyz(object->f10.v, player->fA0.v));
                if (distance < 3.0f && player->f230A == 0) {
                    if (angle < 1.9198622f && height < 0.2f && vars->f2C >= 91 && player->f2318 == 1 &&
                        player->f22F0 != 0 && pressed != 0 && is_equal(object->f10.f[2], vars->f54)) {
                        s32 clear = 1;
                        s32 j;

                        vars->f70 = 0.0f;
                        for (j = 0; j < 10; j++) {
                            Player *other = D_003660F8[j];
                            if (other == 0 || other == player || other->f2F14 == player->f2F14) {
                                continue;
                            }
                            if (other->f25D4 == 0x14) {
                                continue;
                            }
                            if (length_xyz(vu0_sub_xyz(object->f10.v, other->fA0.v)) < 4.5f) {
                                clear = 0;
                                break;
                            }
                        }
                        if (D_0021E824 == 1) {
                            if (player->f2F14 == vars->f4 && (vars->f0 < -0.95f || vars->f0 > 0.95f)) {
                                clear = 0;
                            }
                        } else {
                            if (player->f2F14 == vars->f4 && vars->f0 > 0.95f) {
                                clear = 0;
                            }
                        }
                        if (D_0021E824 == 1 && D_0021DFF0[0x23] != 0 && vars->f4 != 10 &&
                            (vars->f0 < -0.95f || vars->f0 > 0.95f)) {
                            clear = 0;
                        }
                        if (clear) {
                            if (func_L01_004D0A00(object) == 0) {
                                func_L01_004D0978(object, i);
                            }
                            break;
                        }
                    } else {
                        if (distance < 3.0f && angle < 1.9198622f && height < 0.2f) {
                        }
                        if (distance < 3.0f && angle < 1.9198622f) {
                        }
                    }
                }
            }
        }
        if (vars->f10 == -1) {
            vars->f2C++;
            if (D_0021E824 == 1 && vars->f4 != vars->f8) {
                f32 step = per_frame(vars->f28 * 6.2831855f, 60.0f);
                f32 target = 0.0f;
                f32 now;

                if (vars->f4 == 0) {
                    target = -1.0f;
                } else if (vars->f4 == 1) {
                    target = 1.0f;
                }
                if (vars->f0 != target) {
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
                    vars->f0 = clamp(now, -1.0f, 1.0f);
                }
            }
        }
        break;
    }
    case 3: {
        if (player->f266D == 0 && player->f25CC != 0x37) {
            player->f14->f3C(player, 0x37, 1, 0, 1);
        }
        vars->f8 = player->f2F14;
        {
            f32 rot[4] __attribute__((aligned(16)));
            vu0_q matrix[4];
            vu0_q dir;
            vu0_q facing;
            vu0_q step;
            f32 back;
            f32 start;
            f32 angle;
            f32 z;
            f32 length;
            f32 change;
            f32 ground;
            s32 release;

            dir = D_00222080[0];
            player->f2EF0->f34.h |= 0x8000;
            set_vector(rot, 0.0f, 0.0f, player->f2CE8, 0.0f);
            if (player->f266D != 0) {
                rot[2] = player->f2EFC->f18;
            }
            start = angle_to(object->f10.v, player->fA0.v);
            release = 0;
            if ((func_0048F878(0x80, 7, 0, player->f2F00) && player->f370 > 60) ||
                length_xy(vu0_sub_xyz(object->f10.v, player->fA0.v)) >= 4.0f || is_riding(player)) {
                release = 1;
            }
            if ((u8)release && player->f266D != 0) {
                func_L01_004D0A28(object, 1);
                if (vars->f34 != 0 && vars->f0 == 1.0f) {
                    func_00473A88(object, 5, -1);
                } else {
                    func_00473A88(object, 1, -1);
                }
                return;
            }
            if (vars->f0 != 1.0f) {
                dir = set_xy(dir, vu0_pack(vu0_pair(vu0_bits(-player->f120.f[0]), vu0_bits(-player->f120.f[1])), vu0_xy_zero()));
            }
            length = length_xy(dir);
            if (length > 1.0f) {
                dir = vu0_scale_xyz(dir, vu0_float_x(1.0f / length));
            }
            matrix_from_angles(matrix, rot);
            dir = transform(dir, matrix);
            {
                f32 s, c;
                sin_cos(player->f2EF0->fF8, &s, &c);
                facing = set_xyz(facing, vu0_pack(vu0_pair(vu0_bits(c), vu0_bits(s)), vu0_xy_zero()));
            }
            change = clamp(dot(vars->f60, dir) - vars->f40, -0.0015277779f, 0.0015277779f);
            vars->f60 = dir;
            vars->f40 = clamp(vars->f40 + change, 0.0f, 0.06166667f);
            if (fabs_asm(vars->f40) < 0.00038194447f) {
                vars->f40 = 0.0f;
            }
            step = vu0_resize(facing, vars->f40);
            if (player->f648 & 2) {
                if (player->f2EF0->f54 == 0x1B) {
                    func_00522E38(player, 0x1C, 0, 0, 7.0f);
                }
            }
            if (player->f2EF0->f54 != 0x1B && player->f64C == 0) {
                if (player->f2EF0->f54 == 0x1D && fabs_asm(vars->f40) == 0.0f) {
                    func_00522E38(player, 0x1C, 0, 0, 14.0f);
                } else if (player->f2EF0->f54 == 0x1C) {
                    if (vars->f40 > 0.0f && vars->f0 != 1.0f) {
                        func_00522E38(player, 0x1D, 0, 0, 14.0f);
                    }
                } else if (player->f2EF0->f54 == 0x1D && vars->f40 > 0.037000004f) {
                    func_00522E38(player, 0x1E, 0, 0, 14.0f);
                } else if (player->f2EF0->f54 == 0x1E && vars->f40 < 0.024666669f) {
                    func_00522E38(player, 0x1D, 0, 0, 16.0f);
                } else if (vars->f0 == 1.0f) {
                    func_00522E38(player, 0x1C, 0, 0, 14.0f);
                }
            }
            z = vec_z(player->fA0.v);
            player->fA0.v = vu0_add_xyz(player->fA0.v, step);
            angle = angle_to(object->f10.v, player->fA0.v);
            {
                f32 s, c;
                sin_cos(angle, &s, &c);
                step = set_xyz(step, vu0_pack(vu0_pair(vu0_bits(c * -1.05f), vu0_bits(s * -1.05f)), vu0_xy_zero()));
            }
            {
                vu0_q offset = vu0_sub_xyz(vu0_add_xyz(object->f10.v, step), player->fA0.v);

                offset = vu0_set_z(offset, vu0_const_x(0));
                back = -length_xy(offset);
                func_004758E8(&back, &vars->f70, 0.0f, 0.015f, 0.3f, 0.116666675f);
                offset = vu0_resize(offset, vars->f70);
                player->fA0.v = vu0_add_xyz(player->fA0.v, offset);
            }
            player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(z));
            player->f17A0 = func_00453B10(1.5707964f, angle);
            func_00475D18(player->f17A0, 0.104719765f, &player->fB8, 0);
            vars->f38 += 0.0027222223f;
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_float_x(vars->f38 - 2.0f));
            ground = func_00473FE8(player->fA0.v, 0, 0, 0.5f, 32.0f);
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_const_x(0x40000000));
            if (is_below(vec_z(player->fA0.v), ground)) {
                player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(ground));
                vars->f38 = 0.0f;
            }
            if (player->f2EF0->f54 != 0x1B) {
                f32 target = func_00453B10(-0.2617994f, angle);
                func_00475D18(target, 0.052359883f, &object->fF8, 0);
                if (func_00453B58(object->fF8, target) > 1.0471976f) {
                    object->fF8 = func_00453B58(object->fF8, 1.0471976f);
                } else if (func_00453B58(object->fF8, target) < -1.0471976f) {
                    object->fF8 = func_00453B10(object->fF8, 1.0471976f);
                }
            }
            vars->f30 += func_00453BF8(angle, start);
            vars->f0 = clamp(vars->f30 / (vars->f28 * 6.2831855f), -1.0f, 1.0f);
            if (player->f266D == 0) {
                if (vars->f0 == 1.0f) {
                    vars->f0 = 0.999f;
                } else if (vars->f0 == -1.0f) {
                    vars->f0 = -0.999f;
                }
            }
            player->f14->f38(player);
            if (vars->f0 == 1.0f) {
                s32 delay;

                vars->f20 = vars->f10;
                vars->f4 = player->f2F14;
                object->f67 = 1;
                object->f6A++;
                delay = 120;
                if (vars->f34 == 0) {
                    delay = 0;
                }
                if (object->f6A > delay + 60 && player->f266D != 0) {
                    func_L01_004D0A28(object, 1);
                    if (vars->f34 != 0) {
                        func_00473A88(object, 5, -1);
                    } else {
                        func_00473A88(object, 1, -1);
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
        vars->f8 = player->f2F14;
        {
            vu0_q matrix[4];
            f32 rot[4] __attribute__((aligned(16)));
            vu0_q dir;
            vu0_q facing;
            vu0_q step;
            f32 back;
            f32 start;
            f32 angle;
            f32 z;
            f32 length;
            f32 change;
            f32 ground;
            s32 release;

            dir = D_00222080[0];
            set_vector(rot, 0.0f, 0.0f, player->f2CE8, 0.0f);
            if (player->f266D != 0) {
                rot[2] = player->f2EFC->f18;
            }
            start = func_00453B10(angle_to(object->f10.v, player->fA0.v), 3.1415927f);
            release = 0;
            if ((func_0048F878(0x80, 7, 0, player->f2F00) && player->f370 > 60) ||
                length_xy(vu0_sub_xyz(object->f10.v, player->fA0.v)) >= 4.0f || is_riding(player)) {
                release = 1;
            }
            if ((u8)release && player->f266D != 0) {
                func_L01_004D0A28(object, 1);
                func_00473A88(object, 1, -1);
                return;
            }
            if (vars->f0 > -1.0f) {
                u64 zero = vu0_xy_zero();
                dir = set_zw(player->f120.v, vu0_pack(zero, zero));
            }
            length = length_xy(dir);
            if (length > 1.0f) {
                dir = vu0_scale_xyz(dir, vu0_float_x(1.0f / length));
            }
            matrix_from_angles(matrix, rot);
            dir = transform(dir, matrix);
            {
                f32 s, c;
                sin_cos(player->f2EF0->fF8, &s, &c);
                facing = set_xyz(facing, vu0_pack(vu0_pair(vu0_bits(c), vu0_bits(s)), vu0_xy_zero()));
            }
            change = clamp(dot(vars->f60, dir) - vars->f40, -0.0015277779f, 0.0015277779f);
            vars->f60 = dir;
            vars->f40 = clamp(vars->f40 + change, 0.0f, 0.06166667f);
            if (fabs_asm(vars->f40) < 0.00038194447f) {
                vars->f40 = 0.0f;
            }
            step = vu0_resize(facing, vars->f40);
            if (player->f648 & 2) {
                if (player->f2EF0->f54 == 0x1B) {
                    func_00522E38(player, 0x1C, 0, 0, 7.0f);
                }
            }
            if (player->f2EF0->f54 != 0x1B && player->f64C == 0) {
                if (player->f2EF0->f54 == 0x1D && fabs_asm(vars->f40) == 0.0f) {
                    func_00522E38(player, 0x1C, 0, 0, 14.0f);
                } else if (player->f2EF0->f54 == 0x1C) {
                    if (vars->f40 > 0.0f && vars->f0 > -1.0f) {
                        func_00522E38(player, 0x1D, 0, 0, 14.0f);
                    }
                } else if (player->f2EF0->f54 == 0x1D && vars->f40 > 0.037000004f) {
                    func_00522E38(player, 0x1E, 0, 0, 14.0f);
                } else if (player->f2EF0->f54 == 0x1E && vars->f40 < 0.024666669f) {
                    func_00522E38(player, 0x1D, 0, 0, 16.0f);
                } else if (vars->f0 == -1.0f) {
                    func_00522E38(player, 0x1C, 0, 0, 14.0f);
                }
            }
            z = vec_z(player->fA0.v);
            player->fA0.v = vu0_add_xyz(player->fA0.v, step);
            angle = func_00453B10(angle_to(object->f10.v, player->fA0.v), 3.1415927f);
            {
                f32 s, c;
                sin_cos(angle, &s, &c);
                step = set_xyz(step, vu0_pack(vu0_pair(vu0_bits(c * 1.05f), vu0_bits(s * 1.05f)), vu0_xy_zero()));
            }
            {
                vu0_q offset = vu0_sub_xyz(vu0_add_xyz(object->f10.v, step), player->fA0.v);

                offset = vu0_set_z(offset, vu0_const_x(0));
                back = -length_xy(offset);
                func_004758E8(&back, &vars->f70, 0.0f, 0.015f, 0.3f, 0.116666675f);
                offset = vu0_resize(offset, vars->f70);
                player->fA0.v = vu0_add_xyz(player->fA0.v, offset);
            }
            player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(z));
            player->f17A0 = func_00453B10(1.5707964f, angle);
            func_00475D18(player->f17A0, 0.104719765f, &player->fB8, 0);
            vars->f38 += 0.0027222223f;
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_float_x(vars->f38 - 2.0f));
            ground = func_00473FE8(player->fA0.v, 0, 0, 0.5f, 32.0f);
            player->fA0.v = vu0_sub_z(player->fA0.v, vu0_const_x(0x40000000));
            if (is_below(vec_z(player->fA0.v), ground)) {
                player->fA0.v = vu0_set_z(player->fA0.v, vu0_float_x(ground));
                vars->f38 = 0.0f;
            }
            if (player->f2EF0->f54 != 0x1B) {
                f32 target = func_00453B10(0.2617994f, angle);
                func_00475D18(target, 0.052359883f, &object->fF8, 0);
                if (func_00453B58(object->fF8, target) > 1.0471976f) {
                    object->fF8 = func_00453B58(object->fF8, 1.0471976f);
                } else if (func_00453B58(object->fF8, target) < -1.0471976f) {
                    object->fF8 = func_00453B10(object->fF8, 1.0471976f);
                }
            }
            vars->f30 -= func_00453BF8(angle, start);
            vars->f0 = clamp(vars->f30 / (vars->f28 * 6.2831855f), -1.0f, 1.0f);
            if (player->f266D == 0) {
                if (vars->f0 == 1.0f) {
                    vars->f0 = 0.999f;
                } else if (vars->f0 == -1.0f) {
                    vars->f0 = -0.999f;
                }
            }
            player->f14->f38(player);
            if (vars->f0 == -1.0f) {
                s32 delay;

                vars->f4 = player->f2F14;
                object->f67 = 1;
                object->f6A++;
                delay = 120;
                if (vars->f34 == 0) {
                    delay = 0;
                }
                vars->f20 = vars->f10;
                if (object->f6A >= delay + 60 && player->f266D != 0) {
                    func_L01_004D0A28(object, 1);
                    func_00473A88(object, 1, -1);
                }
            }
        }
        break;
    }
    case 5: {
        f32 low = vars->f54 - 0.5f;

        if (is_above(vec_z(object->f10.v), low)) {
            object->f10.v = vu0_sub_z(object->f10.v, vu0_const_x(0x3D4CCCCE));
        }
        if (is_below(vec_z(object->f10.v), low)) {
            object->f10.v = vu0_set_z(object->f10.v, vu0_float_x(low));
        }
        func_L01_004D0A28(object, 0);
        break;
    }
    }
}
