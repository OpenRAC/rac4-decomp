/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xBC - 0x20];
    s16 cls;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0x25CC];
    s32 f25CC;
    u8 pad25D0[4];
} PlayerPad;

typedef struct {
    u8 pad00[0x2EC];
    Moby *f2EC;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 f25CC;
} Player;

typedef struct {
    s32 flags;
    s32 state;
    u16 f08;
    u8 pad0A[2];
    s32 changed;
    f32 f10;
    f32 f14;
    s32 f18;
    u8 pad1C[4];
    s16 f20;
    s16 f22;
    f32 f24;
    f32 f28;
    u8 pad2C[0x32 - 0x2C];
    u8 f32;
    u8 pad33[0x40 - 0x33];
    void *f40;
    s32 f44;
    u8 pad48[0x50 - 0x48];
    s32 f50;
    void *f54;
    s32 f58;
    u8 pad5C[0x70 - 0x5C];
    s32 f70;
    u8 pad74[4];
    f32 f78;
    f32 f7C;
    u8 pad80[0x90 - 0x80];
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    f32 fA8;
    f32 fAC;
    f32 fB0;
    u8 padB4[4];
    f32 fB8;
    f32 fBC;
    f32 fC0;
    f32 fC4;
    f32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    f32 fE0;
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    s32 fF0;
    s32 fF4;
    u8 padF8[0x104 - 0xF8];
    f32 f104;
    u8 pad108[0x114 - 0x108];
    f32 f114;
    u8 pad118[8];
    vu0_q f120;
    vu0_q f130;
    vu0_q f140;
    u8 pad150[0x10];
    vu0_q f160;
    u8 pad170[0x20];
    vu0_q f190;
} Mover;

typedef struct {
    vu0_q pos;
} Path;

typedef struct {
    vu0_q q;
} Vec;

extern s32 D_0021DE40;
extern Player *D_003367B8[];
extern vu0_q D_00239880;

extern Mover *func_00476ED0(void *);
extern Path *func_00476F08(void *);
extern u8 func_00489290(s32, s32);
extern void func_00478940(void *, void *, vu0_q, void *, vu0_q *, void *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454410(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00475FB0(f32 a, f32 b, f32 t);
extern f32 func_004767E0(f32 *pos, f32 target, f32 *vel, s32 mode, f32 step, f32 accel, f32 max_speed);
extern void func_0048F678(u8 *, u8 *);
extern void func_0048F6C0(u8 *, u8 *);
extern s32 func_0048E780(Path *, vu0_q *, vu0_q *);
extern void *func_0045D890(void *);
extern void func_0048F728(s32 *, void *, s32, s32, vu0_q *, s32, s32, f32);
extern void func_0048FAC0(vu0_q *, vu0_q *, vu0_q *, void *, s32, f32, f32, s32, s32);
extern s32 func_00483D60(void *, void *);
extern s32 func_0047C378(vu0_q, s32);
extern f32 func_004748C0(vu0_q, s32, void *, f32, f32);
extern s32 func_004844D0(void *, void *, s32);
extern void func_00484018(void *, void *, vu0_q *, f32);

static __inline__ f32 len3sq(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 len2sq(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 len3(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]), saved);
    return vu0_read_x(root);
}

static __inline__ f32 len2(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* A vector scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize_down(vu0_q v, f32 length) {
    vu0_q r, product, sum, scale;
    vu0_q saved[2];
    s32 bits;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum));
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    sum = vu0_sum_scheduled_xyz(product, sum);
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, %0x, %1x" : : "j"(scale), "j"(sum));
    if (bits) {
        __asm__("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=&j"(r) : "j"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}

static __inline__ vu0_q dot_saved(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return sum;
}

static __inline__ s32 far2(vu0_q a, vu0_q b) {
    s32 far = 0;

    if (fabs_asm(vec_x(a) - vec_x(b)) < 0.5f && fabs_asm(vec_y(a) - vec_y(b)) < 0.5f) {
    } else {
        far = 1;
    }
    return far;
}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

static __inline__ vu0_q root3(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    v = vu0_square(v);
    v = vu0_sum_acc(v, vu0_ones(), acc);
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(saved[0]) : "j"(v));
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(v));
    saved[1] = v;
    return v;
}

static __inline__ void clear(s32 *n) {
    *n = 0;
}

static __inline__ f32 yaw(vu0_q v) {
    return func_00454208(vec_x(v), vec_y(v));
}

/* Steer a moving object toward a target point: path finding, turning, speed and ground contact. */
s32 func_004801E8(Moby *moby, vu0_q target, s32 mode, f32 speed, f32 angle) {
    vu0_q delta;
    vu0_q goal;
    s32 count;
    vu0_q next;
    Vec probe;
    s32 hit;
    s32 above;
    Mover *m;
    Path *path;
    f32 oldBC;
    f32 oldDC;
    f32 oldD8;
    f32 oldB8;
    f32 heading;
    f32 maxSpeed;
    f32 diff;
    f32 dist;
    f32 dist3;
    s32 i;
    s32 fp;
    s32 near;
    s32 dir;
    s32 block;
    s32 low;
    s32 fell;
    s32 node;

    m = func_00476ED0(moby);
    if (m == 0) {
        return 0;
    }
    if (m->f32 != 0) {
        return 0;
    }
    if (!(m->f70 < D_0021DE40)) {
        return 0;
    }
    if (m->state & 0x100000) {
        return 0;
    }
    if (m->state & 0x100) {
        return 0;
    }
    oldBC = m->fBC;
    oldDC = m->fDC;
    oldD8 = m->fD8;
    oldB8 = m->fB8;

    if (mode != 0) {
        func_00489290((s32)moby, 0);
    } else if (m->f54 != 0) {
        func_00478940(moby, m->f54, moby->pos, &moby->fF0, &moby->pos, &moby->fF0);
    }

    if (m->flags & 0x10000) {
        Player *p;

        for (i = 0, p = D_003367B8[0]; i < 10; p = D_003367B8[++i]) {
            Moby *o;

            if (p != 0 && p->f25CC == 0x37 && (o = p->f2EC) != 0 && o->cls == 0x2075) {
                vu0_q center = *(vu0_q *)&o->pos;

                if (len3sq(vu0_sub_xyz(target, center)) < 9.0f) {
                    target = vu0_add_xyz(center, vu0_resize_copy(vu0_sub_xyz(moby->pos, center), 3.0f));
                }
            }
        }
    }

    {
    s32 buf[32];

    m->f160 = target;
    m->f114 = angle;
    path = func_00476F08(moby);
    if ((m->flags & 8) && path != 0) {
        if ((D_0021DE40 & 0xF) == (((s32)moby >> 8) & 0xF)) {
            vu0_q *near = &m->f190;

            if (64.0f < len3sq(vu0_sub_xyz(*near, target))) {
                func_0048F678((u8 *)near, (u8 *)&target);
            } else {
                func_0048F6C0((u8 *)near, (u8 *)&target);
            }
        }
        if ((D_0021DE40 & 1) == (((s32)moby >> 8) & 1)) {
            if (func_0048E780(path, &moby->pos, &m->f190) == 2) {
                if ((m->f22 += 2) >= 8) {
                    m->state |= 0x400;
                }
            } else {
                m->f22 = 0;
                m->state &= ~0x400;
            }
        }
        if (m->f22 == 0) {
            vu0_q off = vu0_sub_xyz(path->pos, target);

            if (len2sq(off) < 4.0f) {
                goal = target;
            } else {
                goal = path->pos;
            }
            if (func_00454410(angle, func_00454208(vec_x(target) - vec_x(moby->pos), vec_y(target) - vec_y(moby->pos))) < 0.0174532925f) {
                angle = func_00454208(vec_x(goal) - vec_x(moby->pos), vec_y(goal) - vec_y(moby->pos));
            }
        } else {
            goal = target;
        }
        if (m->flags & 0x80000) {
            vu0_q z = vu0_float_x(vu0_lane_z(target));

            __asm__("vminix.z %0, %0, %1x" : "+j"(goal) : "j"(z));
        }
    } else {
        goal = target;
    }

    if (m->flags & 0x10) {
        void **r = (void **)func_0045D890(moby);

        if (m->f40 != 0) {
            func_0048FAC0(&delta, &goal, &moby->pos, m->f40, m->f44, 0.0f, 2.0f, m->f58, mode);
        } else if (r != 0 && *r != 0) {
            func_0048FAC0(&delta, &goal, &moby->pos, (u8 *)*r + 0x10, *(s32 *)((u8 *)*r + 0xC), 0.0f, 2.0f, m->f58, mode);
        } else {
            clear(&count);
            func_0048F728(&count, buf, 0x20, m->f08, &moby->pos, 0, 0, 16.0f);
            func_0048FAC0(&delta, &goal, &moby->pos, buf, count, 0.0f, 2.0f, m->f58, mode);
        }
    } else {
        delta = vu0_sub_xyz(goal, moby->pos);
        if (mode == 0) {
            delta = vu0_set_z(delta, vu0_const_x(0));
        }
    }

    }
    heading = angle;
    maxSpeed = speed;
    if (mode == 0) {
        maxSpeed = m->fA0;
        if (((0.0f < m->fB8 || (m->state & 8)) && !(m->state & 4)) || 0.0f < m->fBC) {
            if (0.0f < m->fBC) {
                heading = yaw(m->f120);
            } else {
                heading = yaw(delta);
            }
        } else if (0.0f < __builtin_fabsf(m->fD8) || 0.34906584f < func_00454410(m->fD0, angle)) {
            heading = angle;
        } else {
            heading = m->fD0;
        }
        diff = func_00454410(heading, angle);
        if (1.2217305f < diff && diff < 2.3561945f && (m->state & 2)) {
            if (func_00454370(heading, angle) < 0.0f) {
                heading = func_00454328(heading, 1.5707964f);
            } else {
                heading = func_00454370(heading, 1.5707964f);
            }
            maxSpeed = m->fA4;
        }
        if (2.3561945f <= diff && (m->state & 1)) {
            heading = func_00454328(heading, 3.1415927f);
            maxSpeed = m->fA8;
        }
    }

    if (moby->cls != 0x242C && moby->cls != 0x24B7) {
        f32 turn = func_00454410(m->fD0, heading);

        if ((m->flags & 0x100) || mode != 0 || turn < 0.08726646f) {
            m->state &= ~8;
        } else if (1.5707964f < turn) {
            m->state |= 8;
        }
    }

    if (mode != 0) {
        dist3 = len3(vu0_sub_xyz(moby->pos, goal));
    } else {
        dist3 = len2(vu0_sub_xyz(moby->pos, goal));
    }
    if (mode != 0) {
        dist = len3(vu0_sub_xyz(moby->pos, target));
    } else {
        dist = len2(vu0_sub_xyz(moby->pos, target));
    }
    if (dist < m->f90) {
        m->state = (m->state & ~8) | 4;
    } else {
        m->state &= ~4;
    }
    if (dist3 < m->f90) {
        m->fB8 = 0.0f;
    } else if (m->state & 8) {
        m->fB8 = 0.0f;
        m->state &= ~4;
    } else if (m->f98 <= dist3) {
        m->fB8 = mode ? m->fAC : m->fA0;
    } else if (m->f94 <= dist3) {
        f32 t = (dist3 - m->f94) / (m->f98 - m->f94);

        m->fB8 = func_00475FB0(m->f9C, mode ? m->fAC : m->fA0, t);
    } else if (m->f90 <= dist3) {
        m->fB8 = m->f9C;
    }
    {
        f32 t = m->fB8 > speed ? speed : m->fB8;

        t = t > maxSpeed ? maxSpeed : t;
        m->fB8 = t;
        if (0.0f < t) {
            m->state &= ~4;
        }
    }

    if (moby->cls != 0x242C && moby->cls != 0x24B7) {
        f32 opposite = func_00454328(3.1415927f, m->fD4);
        f32 a = func_00454370(m->fD0, opposite);
        f32 b = func_00454370(heading, opposite);

        dir = 0;
        if (a * b < 0.0f) {
            dir = 1;
            if (0.0f < func_00454370(m->fD0, m->fD4)) {
                dir = -1;
            }
        }
        if (fabs_asm(func_004767E0(&m->fD0, heading, &m->fD8, dir, m->fC0, m->fC4, m->fC8 * m->f104)) < 0.0174532925f && m->fD8 < m->fC4) {
            m->fD0 = heading;
            m->fD8 = 0.0f;
        }
        if (fabs_asm(func_004767E0(&m->fD4, angle, &m->fDC, 0, m->fC0, m->fC4, m->fC8 * m->f104)) < 0.0174532925f && m->fDC < m->fC4) {
            m->fD4 = angle;
            m->fDC = 0.0f;
        }
    }

    if (m->fF0 != 0 || mode != 0) {
        vu0_q accel;
        vu0_q clamped;
        f32 len = len3(delta);

        if (0.0f < len) {
            f32 k = m->fB8 * m->f104 / len;

            delta = vu0_scale_xyz(delta, vu0_float_x(k));
        }
        accel = vu0_copy(vu0_sub_xyz(delta, m->f120));
        clamped = vu0_copy(accel);
        len = len3(clamped);
        if (m->fB0 < len) {
            f32 k = m->fB0 / len;

            clamped = vu0_scale_xyz(vu0_copy(accel), vu0_float_x(k));
        }
        if (mode == 0 && m->fE0 > m->f28) {
            vu0_q n;
            vu0_q down = vu0_pack(vu0_xy_zero(), vu0_zw_const(0xBF800000));
            f32 nz;

            {
                vu0_q *unit = &n;

                n = m->f140;
                vu0_normalize(unit);
            }
            nz = vec_z(n);
            nz = nz * nz;
            down = vu0_sub_xyz(down, vu0_scale_xyz(n, dot_saved(down, n)));
            {
                f32 g = m->f24 * 0.00040000002f;
                f32 t = m->f7C - g * (1.0f - nz);

                m->f7C = t < m->fA0 ? m->fA0 : t;
            }
            clamped = vu0_add_xyz(clamped, resize_down(down, m->f7C));
        }
        m->f120 = vu0_add_xyz(m->f120, clamped);
        m->fBC = len3(m->f120);
        if (mode == 0 && m->fE0 <= m->f28 && m->fA0 < m->fBC) {
            f32 ratio = m->fA0 / m->fBC;

            m->fBC = m->fA0;
            m->f120 = vu0_scale_xyz(m->f120, vu0_float_x(ratio));
        }
    } else {
        m->f7C = m->f7C + m->f24 * 0.00040000002f;
        m->f120 = vu0_set_z(m->f120, vu0_float_x(-m->f7C));
        {
            vu0_store_x(&m->fBC, root3(m->f120));
        }
    }

    fp = 0;
    if (!(m->flags & 0x400)) {
        f32 half = m->fBC * 0.5f;

        if (func_004844D0(moby, m, 0) != 0 && m->fBC < half) {
            fp = 1;
        }
    }

    if (!(m->flags & 0x800)) {
        if (0.0f < m->fBC || m->f54 != 0 || m->f50 != 0 || m->fF0 < 4) {
            {
                vu0_q step = *(vu0_q *)&m->f120;

                probe.q = vu0_add_xyz(moby->pos, step);
            }
            {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&m->f120, m->f78 * 0.5f);

                next = vu0_add_xyz(moby->pos, step);
            }
            func_00484018(moby, m, &next, 0.0f);
            hit = 0;
            if (mode == 0 && m->fF0 != 0 && !(m->flags & 0x80) && m->fE8 >= 0) {
                hit = (m->f18 >> m->fE8) & 1;
            }
            above = 0;
            {
                if (mode == 0 && m->fF0 != 0 && (m->flags & 2) && m->fE4 < vec_z(moby->pos) - m->f14) {
                    above = 1;
                }
                low = 0;
                if (mode == 0 && m->fF0 != 0 && (m->flags & 2) && m->fE0 > m->f28 && m->fE4 < vec_z(moby->pos)) {
                    low = 1;
                }
                block = low;
                fell = vu0_lane_z(moby->pos) + m->f10 < m->fE4;
                node = func_00483D60(moby, m);
                near = 0;
                if (node != -1 && func_0047C378(moby->pos, node) != 0) {
                    near = func_0047C378(probe.q, node) == 0;
                }
            }
            if (low) {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&m->f120, m->f78);
                vu0_q p = vu0_add_xyz(moby->pos, step);
                f32 ground = func_004748C0(p, 0, moby, m->f10 + 0.1f, 32.0f);
                s32 flag = 0;

                if (((f32 *)&moby->pos)[2] + m->f10 < ground) {
                    flag = 1;
                } else if (ground < ((f32 *)&moby->pos)[2] - m->f14) {
                    flag = 1;
                } else {
                    if (m->f28 < func_00454208(vec_z(D_00239880), len2(D_00239880))) {
                        flag = 1;
                    }
                }
                block = flag;
            }
            if (hit != 0 || above != 0 || fell != 0 || block != 0 || near != 0) {
                m->fBC = 0.0f;
                m->f120 = (vu0_q)0;
                fp = 1;
                func_00484018(moby, m, &moby->pos, m->fBC);
            } else {
                moby->pos = probe.q;
                func_00484018(moby, m, &probe.q, 0.0f);
            }
        }
    } else {
        {
            vu0_q step = *(vu0_q *)&m->f120;

            moby->pos = vu0_add_xyz(moby->pos, step);
        }
    }

    {
        f32 lift = 0.05f;
        u8 landed;

        if (mode != 0) {
            lift = 0.0f;
        }
        landed = less(m->fE4 + lift, vec_z(moby->pos));
        if (landed) {
            m->fF0 = 0;
            m->fCC = 0.0f;
            m->fF4++;
        } else {
            moby->pos = vu0_set_z(moby->pos, vu0_float_x(m->fE4));
            m->fF4 = 0;
            if (++m->fF0 == 1) {
                m->fCC = m->f7C;
            } else {
                m->fCC = 0.0f;
            }
            if (m->fE0 < m->f28) {
                m->f7C = 0.0f;
            }
        }
    }

    if (mode == 0 && !(m->state & 0xC)) {
        if ((u8)far2(m->f130, moby->pos)) {
            m->f130 = moby->pos;
            m->f130 = vu0_set_w(m->f130, vu0_w_bits(0x3F800000));
        } else if ((u8)far2(goal, moby->pos)) {
            vu0_q q = vu0_add_w(m->f130, vu0_const_x(0xBCD88755));

            m->f130 = q;
            if (vec_w(q) <= 0.0f) {
                fp = 1;
            }
        }
    }

    if (fp) {
        if (++m->f20 >= 8) {
            m->state |= 0x200;
        }
    } else {
        m->f20 = 0;
        m->state &= ~0x200;
    }
    if (m->fF0 == 1) {
        m->state |= 0x800;
    }
    if (m->fBC != oldBC || m->fDC != oldDC || m->fD8 != oldD8 || m->fB8 != oldB8 || m->fF0 == 1 || m->fF4 == 1) {
        m->changed = 1;
    }
    m->state |= 0x100000;
    return 1;
}
