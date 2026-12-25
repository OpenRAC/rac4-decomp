/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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

extern vu0_q D_003A46C0[];
vu0_q *D_00221A6C = D_003A46C0;
extern vu0_q D_003A4700[];
vu0_q *D_00221A70 = D_003A4700;
extern Hit D_0023EE40;
extern s32 D_00222550[2];
extern s32 D_0021E694;
extern u32 D_002204A8;
extern s32 D_002204A0;
extern f32 D_003A4844[];
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, f32, s32, void *);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern Health *func_00476690(Moby *);
extern s32 func_004776D8(Moby *);
extern s32 func_00510CA8(Moby *);
extern Player *func_005112C8(Moby *);
extern s32 func_L00_005E8130(Moby *);
extern void func_L00_005E85D0(Moby *, Moby *, s32, vu0_q, f32);
extern s32 func_L01_005917A0(Moby *);

/* A vector read through its address. */
static __inline__ vu0_q load(const vu0_q *v) {
    return *v;
}

/* A vector written through its address. */
static __inline__ void keep(vu0_q *out, vu0_q v) {
    *out = v;
}

/* The dot product of two vectors, with the ACC state of the caller. */
static __inline__ f32 dot(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
    return vu0_read_x(saved[0]);
}

/* The dot product of two vectors. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Hits an object that can be pushed; the vehicle keeps its speed. */
static __inline__ s32 strike(Moby *other, Moby *moby) {
    s32 pushed = 1;

    moby_damage_queue_hit(other, moby, 0x800, 5.0f, D_0023EE40.f20, *(vu0_q *)D_00222550);

    return pushed;
}

/* Damages an object that breaks; the vehicle keeps its speed. */
static __inline__ s32 hurt(Moby *other, Moby *moby, f32 amount) {
    s32 pushed = 1;

    func_L00_005E85D0(other, moby, 0x820, D_0023EE40.f20, amount);

    return pushed;
}

/* The lengths of a vector along the three axes of a matrix. */
static __inline__ void dots(vu0_q v, const vu0_q *m, f32 *x, f32 *y, f32 *z, s32 *acc) {
    *x = dot(v, m[0], acc);
    *y = dot(v, m[1], acc);
    *z = dot(v, m[2], acc);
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

/* Asks the vehicle whether a player is on its side. */
static __inline__ s32 asks(Vehicle *vehicle, s32 id) {
    return vehicle->f14->f1C(vehicle, id);
}

/* Adds a step to a vector in memory. */
static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* The player that owns an object, or 0. */
static __inline__ Player *owner(Moby *moby) {
    Player *player = func_005112C8(moby);
    Player *own = 0;

    if (player != 0) {
        own = (player->f0 & D_002204A8) >> D_002204A0 ? 0 : player;
    }
    return own;
}

/* Collides one corner of a vehicle with the world: sweeps a sphere along its velocity, damages what it hits,
 * slides the velocity off the surface and adds the impact to that corner's push. Returns 1 if it touched something.
 * The disc aligns six labels (499A78, 499ED8, 499FA8, 49A008, 49A128, 49A310) with a nop although control falls into
 * them: GCC 2.95 does that only for the first label behind a loop's start, so a do { } while (0) round a statement stands in
 * front of each. */
s32 func_L04_00499778(Moby *moby, vu0_q *place, vu0_q *velocity, vu0_q *hit, f32 top, f32 radius, s32 *flag, s32 corner) {
    vu0_q from;
    vu0_q way;
    vu0_q normal;
    vu0_q step;
    vu0_q to;
    s32 touched = 0;
    s32 again, pushed, inner;
    VehicleVars *vars = moby->fAC;
    Vehicle *vehicle = vars->f2D0;
    vu0_q across;
    vu0_q factor;
    vu0_q end;
    vu0_q start;
    vu0_q stop;
    s32 flags = 6;
    s32 acc;
    f32 t;

    from = vu0_turn_point(D_00221A6C[corner], moby->fC0.q, moby->f10);
    to = from;
    *flag = 0;
    step = *velocity;
    to = vu0_add_xyz(to, step);
    t = collision_sweep_sphere(from, to, radius, 0x10006, moby);
    again = 0;
    inner = 0;
    pushed = 0;
retry:
    if (t <= 0.0f) {
        if (func_004420A0(&from, radius, flags, moby)) {
            *place = vu0_add_xyz(*place, vu0_sub_xyz(load(&D_0023EE40.f30), from));
        }
    } else if (t < 1.0f) {
        vu0_q face, spot;
        f32 first;

        start = vu0_turn_point(D_00221A70[corner], moby->fC0.q, moby->f10);
        stop = vu0_add_xyz(start, *velocity);
        spot = load(&D_0023EE40.f20);
        face = load(&D_0023EE40.f40);
        first = t;

        flags = 0x2005;
        t = collision_sweep_sphere(start, stop, radius, 0x2005, moby);
        if (t <= 0.0f) {
            from = start;
            to = stop;
            inner = 1;
            goto retry;
        }
        if (first < t) {
            t = first;
            keep(&D_0023EE40.f20, spot);
            keep(&D_0023EE40.f40, face);
            D_0023EE40.f18 = 0;
        } else {
            from = start;
            to = stop;
            inner = 1;
        }
    } else {
        start = vu0_turn_point(D_00221A70[corner], moby->fC0.q, moby->f10);
        stop = vu0_add_xyz(start, *velocity);

        flags = 0x2005;
        t = collision_sweep_sphere(start, stop, radius, 0x2005, moby);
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
        const vu0_q *axes;
        vu0_q push;
        f32 side, front, up, into, speed;

        {
            vu0_q moved;

            /* do { } while (0): the label slide is aligned. */
            do {
            slide:
                touched = 1;
                *hit = load(&D_0023EE40.f20);
                moved = vector_lerp(from, to, t);
            } while (0);
            way = vu0_sub_xyz(moved, load(&D_0023EE40.f20));
        }
        vu0_normalize(&way);
        normal = way;
        if (D_0023EE40.f18 != 0) {
            if (func_004776D8(D_0023EE40.f18)) {
                pushed = strike(D_0023EE40.f18, moby);
            } else if (func_00510CA8(D_0023EE40.f18)) {
                if (D_0021E694 == 1 && vehicle->f2F0 >= D_003A4844[0]) {
                    if (asks(vehicle, owner(D_0023EE40.f18)->f2F14) == 0) {
                        pushed = 1;
                    }
                }
            } else if (func_L01_005917A0(D_0023EE40.f18)) {
                Health *health = func_00476690(D_0023EE40.f18);
                f32 amount;

                if (health != 0) {
                    amount = health->f4 + 1.0f;
                    health->f2A = 0;
                    health->f18 = 0;
                    health->f24 = 0;
                } else {
                    amount = 9999.9f;
                }
                pushed = hurt(D_0023EE40.f18, moby, amount);
            }
            if (func_L00_005E8130(D_0023EE40.f18) == 0) {
                normal = vu0_set_z(normal, vu0_const_x(0));
            }
        }
        if (vec_z(normal) > 0.0f) {
            normal = vu0_set_z(normal, vu0_float_x(vec_z(normal) * vec_z(normal) * 0.75f));
        }
        vu0_normalize(&normal);
        dots(normal, moby->fC0.q, &side, &front, &up, &acc);
        switch (corner) {
        case 0:
            if (side < 0.0f && front > 0.0f && moby->fC0.f[10] < 0.7f) {
                axes = moby->fC0.q;
                normal = vu0_scale_xyz(axes[0], vu0_const_x(0xBF800000));
            } else if (side > 0.0f && front < 0.0f) {
                axes = moby->fC0.q;
                normal = vu0_scale_xyz(axes[1], vu0_const_x(0xBF800000));
            } else if (up > 0.5f && front > 0.0f) {
                axes = moby->fC0.q;
                normal = axes[2];
            }
            break;
        case 2:
            /* do { } while (0): the label behind the first arm is aligned. */
            do { axes = moby->fC0.q; } while (0);
            if (side > 0.0f && front > 0.0f) {
                normal = axes[0];
            } else if (side < 0.0f && front < 0.0f) {
                axes = moby->fC0.q;
                normal = vu0_scale_xyz(axes[1], vu0_const_x(0xBF800000));
            } else if (up > 0.5f && front > 0.0f) {
                axes = moby->fC0.q;
                normal = axes[2];
            }
            break;
        case 1:
            /* do { } while (0): the label behind the first arm is aligned. */
            do { axes = moby->fC0.q; } while (0);
            if (side < 0.0f && front < 0.0f && moby->fC0.f[10] < 0.7f) {
                normal = vu0_scale_xyz(axes[0], vu0_const_x(0xBF800000));
            } else if (side > 0.0f && front > 0.0f) {
                axes = moby->fC0.q;
                normal = axes[1];
            } else if (up > 0.5f && front < 0.0f) {
                axes = moby->fC0.q;
                normal = axes[2];
            }
            break;
        case 3:
            /* do { } while (0): the label behind the first arm is aligned. */
            do { axes = moby->fC0.q; } while (0);
            if (side > 0.0f && front < 0.0f) {
                normal = axes[0];
            } else if (side < 0.0f && front > 0.0f) {
                axes = moby->fC0.q;
                normal = axes[1];
            } else if (up > 0.5f && front < 0.0f) {
                axes = moby->fC0.q;
                normal = axes[2];
            }
            break;
        }
        into = dot_of(step, normal) * -1.01f;
        step = vu0_scale_xyz(step, vu0_float_x(t));
        from = vu0_add_xyz(from, step);
        speed = into * (1.0f - t);
        factor = vu0_float_x(speed);
        push = vu0_scale_xyz(normal, factor);
        *place = vu0_add_xyz(*place, push);
        /* do { } while (0): the label behind the test of pushed is aligned, and both schedulers stop here (the store of *place
         * stands in front of the next mfc1). */
        do { push = normal; } while (0);
        factor = vu0_float_x(into);
        push = vu0_scale_xyz(push, factor);
        factor = vu0_float_x(into);
        push = vu0_scale_xyz(normal, factor);
        if (pushed == 0) {
            *velocity = vu0_add_xyz(*velocity, push);
        }
        speed = length(*velocity);
        if (top < speed) {
            factor = vu0_float_x(top / speed);
            *velocity = vu0_scale_xyz(*velocity, factor);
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
        push = vu0_scale_xyz(push, vu0_float_x(speed * lerp_float(0.015f, 0.01f, vec_z(normal))));
        add_to(&vars->f390[corner], push);
        if (again == 0) {
            factor = vu0_float_x(1.0f - t);
            step = vu0_scale_xyz(*velocity, factor);
            to = vu0_add_xyz(from, step);
            t = collision_sweep_sphere(from, to, radius, 0x10004, moby);
            if (t < 1.0f && t >= 0.0f) {
                /* do { } while (0): the label behind the block is aligned. */
                do { again = 1; } while (0);
                goto slide;
            }
        }
    }
    if (inner) {
        from = vu0_turn_point(D_00221A6C[corner], moby->fC0.q, moby->f10);
    }
    end = from;
    switch (corner) {
    case 0:
        across = vu0_turn_point(D_00221A6C[3], moby->fC0.q, moby->f10);
        break;
    case 1:
        across = vu0_turn_point(D_00221A6C[2], moby->fC0.q, moby->f10);
        break;
    case 2:
        across = vu0_turn_point(D_00221A6C[1], moby->fC0.q, moby->f10);
        break;
    case 3:
        across = vu0_turn_point(D_00221A6C[0], moby->fC0.q, moby->f10);
        break;
    }
    t = collision_sweep_sphere(across, end, 0.8f, 0x10006, moby);
    if (t > 0.0f && t < 1.0f) {
        *place = vu0_add_xyz(*place, vu0_scale_xyz(vu0_sub_xyz(across, end), vu0_float_x(1.0f - t)));
    }
    return touched;
}
