/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. SIZE ours 3436 / disc 3460.
 * Check: python3 tools/check_func.py --version pal func_L04_0049B048 nonmatching/pal/shared/func_L04_0049B048.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Vehicle Vehicle;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(Vehicle *, s32);
} VehicleTable;

struct Vehicle {
    u8 pad0[0x14];
    VehicleTable *f14;
    u8 pad18[0x1B0 - 0x18];
    vu0_q f1B0[4];
    u8 pad1F0[0x2F0 - 0x1F0];
    f32 f2F0;
};

typedef struct {
    u8 pad0[0x2D0];
    Vehicle *f2D0;
    u8 pad2D4[0x390 - 0x2D4];
    vu0_q f390[4];
} VehicleVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    VehicleVars *fAC;
    u8 padB0[0x10];
    union {
        vu0_q q[3];
        f32 f[12];
    } fC0;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[4];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
} Hit;

typedef struct {
    u32 f0;
    u8 pad4[0x2F14 - 4];
    s32 f2F14;
} Player;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x10];
    s32 f18;
    u8 pad1C[8];
    s16 f24;
    u8 pad26[4];
    s16 f2A;
} Health;

extern vu0_q D_L04_003A46C0[];
extern vu0_q D_L04_003A4700[];
vu0_q *D_L04_00221B1C = D_L04_003A46C0;
vu0_q *D_L04_00221B20 = D_L04_003A4700;
extern Hit D_00239840;
extern vu0_q D_L00_00222390;
extern s32 D_0021EE54;
extern u32 D_00220C28;
extern s32 D_00220C20;
extern f32 D_L04_003A4844[];
extern s32 func_004426C8(vu0_q *, f32, s32, void *);
extern void func_00474E58(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern f32 func_004750F0(vu0_q, vu0_q, f32, s32, void *);
extern f32 func_00475FB0(f32, f32, f32);
extern vu0_q func_00475FC0(vu0_q, vu0_q, f32);
extern Health *func_00476F70(Moby *);
extern s32 func_00478000(Moby *);
extern s32 func_00511D80(Moby *);
extern Player *func_005123A0(Moby *);
extern s32 func_L00_005EAAE0(Moby *);
extern void func_L00_005EAF80(Moby *, Moby *, f32, s32, vu0_q);
extern s32 func_L01_00595A80(Moby *);

static __inline__ vu0_q load(const vu0_q *v) {
    return *v;
}

static __inline__ void keep(vu0_q *out, vu0_q v) {
    *out = v;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ vu0_q row(const vu0_q *m, s32 i) {
    return m[i];
}

static __inline__ s32 strike2(Moby *other, Moby *moby) {
    s32 pushed = 1;
    func_00474E58(other, moby, 0x800, 5.0f, D_00239840.f20, D_L00_00222390);
    return pushed;
}
static __inline__ s32 hurt(Moby *other, Moby *moby, f32 amount) {
    s32 pushed = 1;
    func_L00_005EAF80(other, moby, amount, 0x820, D_00239840.f20);
    return pushed;
}

static __inline__ vu0_q scaled(vu0_q v, f32 scale) {
    return vu0_scale_xyz(v, vu0_float_x(scale));
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* A vector turned by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    return saved[0];
}

/* The parts of a vector along the three axes of a matrix. */
static __inline__ void parts_of(f32 *side, f32 *front, f32 *up, vu0_q v, const vu0_q *m, s32 *acc) {
    *side = dot(v, m[0], acc);
    *front = dot(v, m[1], acc);
    *up = dot(v, m[2], acc);
}

static __inline__ s32 asks(Vehicle *vehicle, s32 id) {
    return vehicle->f14->f1C(vehicle, id);
}

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* The player that owns an object, or 0. */
static __inline__ Player *owner(Moby *moby) {
    Player *player = func_005123A0(moby);

    Player *own = 0;

    if (player != 0) {
        own = (player->f0 & D_00220C28) >> D_00220C20 ? 0 : player;
    }
    return own;
}

/* Collides one corner of a vehicle with the world: sweeps a sphere along its velocity, damages what it hits,
 * slides the velocity off the surface and adds the impact to that corner's push. Returns 1 if it touched something. */
s32 func_L04_0049B048(Moby *moby, vu0_q *place, vu0_q *velocity, vu0_q *hit, s32 *flag, s32 corner, f32 top, f32 radius) {
    vu0_q from;
    vu0_q way;
    vu0_q normal;
    vu0_q step;
    vu0_q to;
    s32 touched, again, pushed, inner;
    VehicleVars *vars = moby->fAC;
    Vehicle *vehicle = vars->f2D0;
    vu0_q across;
    vu0_q end;
    vu0_q start;
    vu0_q stop;
    s32 flags = 6;
    s32 acc;
    f32 t;

    from = vu0_turn_point(D_L04_00221B1C[corner], moby->fC0.q, moby->f10);
    to = from;
    *flag = 0;
    step = *velocity;
    to = vu0_add_xyz(to, step);
    touched = 0;
    t = func_004750F0(from, to, radius, 0x10006, moby);
    again = 0; inner = 0; pushed = 0;
retry:
    if (t <= 0.0f) {
        if (func_004426C8(&from, radius, flags, moby)) {
            *place = vu0_add_xyz(*place, vu0_sub_xyz(load(&D_00239840.f30), from));
        }
    } else if (t < 1.0f) {
        vu0_q face, spot;
        f32 first;

        start = vu0_turn_point(D_L04_00221B20[corner], moby->fC0.q, moby->f10);
        stop = vu0_add_xyz(start, *velocity);
        spot = load(&D_00239840.f20);
        face = load(&D_00239840.f40);
        first = t;

        flags = 0x2005;
        t = func_004750F0(start, stop, radius, 0x2005, moby);
        if (t <= 0.0f) {
            from = start;
            to = stop;
            inner = 1;
            goto retry;
        }
        if (first < t) {
            t = first;
            keep(&D_00239840.f20, spot);
            keep(&D_00239840.f40, face);
            D_00239840.f18 = 0;
        } else {
            from = start;
            to = stop;
            inner = 1;
        }
    } else {
        start = vu0_turn_point(D_L04_00221B20[corner], moby->fC0.q, moby->f10);
        stop = vu0_add_xyz(start, *velocity);

        flags = 0x2005;
        t = func_004750F0(start, stop, radius, 0x2005, moby);
        if (t < 1.0f) {
            from = start;
            to = stop;
            inner = 1;
            if (t <= 0.0f) {
                goto retry;
            }
        }
    }
    if (t > 0.0f && t < 1.0f) {
        const vu0_q *own;
        vu0_q push;
        f32 side, front, up, into, rest, speed;

    slide:
        touched = 1;
        *hit = load(&D_00239840.f20);
        way = vu0_sub_xyz(func_00475FC0(from, to, t), load(&D_00239840.f20));
        vu0_normalize(&way);
        normal = way;
        if (D_00239840.f18 != 0) {
            if (func_00478000(D_00239840.f18)) {
                pushed = strike2(D_00239840.f18, moby);
            } else if (func_00511D80(D_00239840.f18)) {
                if (D_0021EE54 == 1 && vehicle->f2F0 >= D_L04_003A4844[0]) {
                    if (asks(vehicle, owner(D_00239840.f18)->f2F14) == 0) {
                        pushed = 1;
                    }
                }
            } else if (func_L01_00595A80(D_00239840.f18)) {
                Health *health = func_00476F70(D_00239840.f18);
                f32 amount;

                if (health != 0) {
                    amount = health->f4 + 1.0f;
                    health->f2A = 0; health->f18 = 0; health->f24 = 0;
                } else {
                    amount = 9999.9f;
                }
                pushed = hurt(D_00239840.f18, moby, amount);
            }
            if (func_L00_005EAAE0(D_00239840.f18) == 0) {
                normal = vu0_set_z(normal, vu0_const_x(0));
            }
        }
        if (vec_z(normal) > 0.0f) {
            normal = vu0_set_z(normal, vu0_float_x(vec_z(normal) * vec_z(normal) * 0.75f));
        }
        vu0_normalize(&normal);
        parts_of(&side, &front, &up, normal, moby->fC0.q, &acc);
        switch (corner) {
        case 0:
            if (side < 0.0f && front > 0.0f && moby->fC0.f[10] < 0.7f) {
                own = moby->fC0.q;
                normal = vu0_scale_xyz(own[0], vu0_const_x(0xBF800000));
            } else if (side > 0.0f && front < 0.0f) {
                own = moby->fC0.q;
                normal = vu0_scale_xyz(own[1], vu0_const_x(0xBF800000));
            } else if (up > 0.5f && front > 0.0f) {
                own = moby->fC0.q;
                normal = own[2];
            }
            break;
        case 2:
            if (side > 0.0f && front > 0.0f) {
                own = moby->fC0.q;
                normal = own[0];
            } else if (side < 0.0f && front < 0.0f) {
                own = moby->fC0.q;
                normal = vu0_scale_xyz(own[1], vu0_const_x(0xBF800000));
            } else if (up > 0.5f && front > 0.0f) {
                own = moby->fC0.q;
                normal = own[2];
            }
            break;
        case 1:
            if (side < 0.0f && front < 0.0f && moby->fC0.f[10] < 0.7f) {
                own = moby->fC0.q;
                normal = vu0_scale_xyz(own[0], vu0_const_x(0xBF800000));
            } else if (side > 0.0f && front > 0.0f) {
                own = moby->fC0.q;
                normal = own[1];
            } else if (up > 0.5f && front < 0.0f) {
                own = moby->fC0.q;
                normal = own[2];
            }
            break;
        case 3:
            if (side > 0.0f && front < 0.0f) {
                own = moby->fC0.q;
                normal = own[0];
            } else if (side < 0.0f && front > 0.0f) {
                own = moby->fC0.q;
                normal = own[1];
            } else if (up > 0.5f && front < 0.0f) {
                own = moby->fC0.q;
                normal = own[2];
            }
            break;
        }
        into = dot_of(step, normal) * -1.01f;
        step = vu0_scale_xyz(step, vu0_float_x(t));
        from = vu0_add_xyz(from, step);
        speed = into * (1.0f - t);
        push = vu0_scale_xyz(normal, vu0_float_x(speed));
        *place = vu0_add_xyz(*place, push);
        push = vu0_scale_xyz(normal, vu0_float_x(into));
        if (pushed == 0) {
            *velocity = vu0_add_xyz(*velocity, push);
        }
        speed = length(*velocity);
        if (top < speed) {
            *velocity = vu0_scale_xyz(*velocity, vu0_float_x(top / speed));
            speed = top;
        } else if (speed < top) {
            top = speed;
        }
        if (vehicle->f2F0 > 0.0f) {
            vehicle->f2F0 = speed;
        } else if (speed < top) {
            vehicle->f2F0 = -speed;
        }
        push = turned(normal, vehicle->f1B0);
        push = vu0_scale_xyz(push, vu0_float_x(speed * func_00475FB0(0.015f, 0.01f, vec_z(normal))));
        add_to(&vars->f390[corner], push);
        if (again == 0) {
            step = vu0_scale_xyz(*velocity, vu0_float_x(1.0f - t));
            to = vu0_add_xyz(from, step);
            t = func_004750F0(from, to, radius, 0x10004, moby);
            if (t < 1.0f && t >= 0.0f) {
                again = 1;
                goto slide;
            }
        }
    }
    if (inner) {
        from = vu0_turn_point(D_L04_00221B1C[corner], moby->fC0.q, moby->f10);
    }
    end = from;
    {
        switch (corner) {
        case 0:
            across = vu0_turn_point(D_L04_00221B1C[3], moby->fC0.q, moby->f10);
            break;
        case 1:
            across = vu0_turn_point(D_L04_00221B1C[2], moby->fC0.q, moby->f10);
            break;
        case 2:
            across = vu0_turn_point(D_L04_00221B1C[1], moby->fC0.q, moby->f10);
            break;
        case 3:
            across = vu0_turn_point(D_L04_00221B1C[0], moby->fC0.q, moby->f10);
            break;
        }
        t = func_004750F0(across, end, 0.8f, 0x10006, moby);
        if (t > 0.0f && t < 1.0f) {
            *place = vu0_add_xyz(*place, vu0_scale_xyz(vu0_sub_xyz(across, end), vu0_float_x(1.0f - t)));
        }
    }
    return touched;
}
