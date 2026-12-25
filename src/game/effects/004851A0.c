/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* A place in the 1/1024 units of a moby's matrix as one in the world's units. */
static __inline__ vu0_q to_world(vu0_q place) {
    return vu0_scale_xyz(place, vu0_const_x(0x3A800000));
}

typedef struct Moby Moby;

struct Moby {
    vu0_q f0;
    vu0_q position;
    u8 pad20[3];
    u8 f23;
    u8 pad24[0xC];
    union {
        u64 f30;
        struct {
            u8 pad30[4];
            u16 flags;
        } s;
    } u;
    u8 pad38[0x98 - 0x38];
    void *f98;
};

typedef struct {
    u8 pad00[0xC];
    f32 fC;
    u8 pad10[0x4C];
    u16 f5C;
    u16 f5E;
    u16 f60;
    u16 f62;
    u16 f64;
    u16 f66;
    u16 f68;
    u16 f6A;
    u16 f6C;
    u16 f6E;
} State;

typedef struct {
    u8 pad00[0x32];
    u8 f32;
    u8 pad33[0x5C - 0x33];
    Moby *f5C;
    u8 pad60[0xC0];
    vu0_q f120;
} Mover;

typedef struct {
    u8 pad000[0x250];
    vu0_q f250;
} Player;

typedef struct {
    u8 pad00[0x18];
    Moby *f18;
    u8 pad1C[0x10];
    u16 f2C;
} Health;

typedef struct {
    u8 pad00[0x1C];
    u16 f1C;
} Contact;

typedef struct {
    u8 pad00[0x26];
    s16 f26;
    f32 f28;
    f32 f2C;
    u8 pad30[8];
} EffectData;

extern s32 game_frame_count;
f32 D_0021F300[1] = { 2.0f };
extern s32 D_0022121C;
extern s32 D_00221280[2];
extern s32 D_00222010[2];
extern Moby *target_mobys[];
extern u8 *D_00270918[];

extern void callback_list_append(void *, void (*)(void *), void *);
extern void func_0044E100(void *, vu0_q *, vu0_q *, s32, s32, s32, s32, Moby *, Moby *, u32);
extern void func_0044E588(void *, Moby *, vu0_q, s32, f32);
extern void func_0044E7C8(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern void func_0044EC80(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern s32 func_00453538(u16 *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void func_00472798(vu0_q *, f32, f32);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern Mover *func_004765F0(Moby *);
extern State *func_00476660(Moby *);
extern Health *func_00476690(Moby *);
extern void moby_spray_particles(Moby *, vu0_q, s32, u32, s32, s32, s32, s32, s32, f32);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern void moby_clear_tint(Moby *, void *);
extern Contact *func_0047BBD8(Moby *);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern void func_00483418(void *);
extern f32 func_00488A58(Moby *);
extern void func_00491AC0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern u8 *func_004945C0(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern Player *func_0053CC88(Moby *);
extern EffectData *func_00549B00(s32);

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(a, b);

    saved[0] = vu0_reduce_xyz(vu0_mul(d, d), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* A timer as a part of its longest time, from 0 to 1. */
static __inline__ f32 part_of(f32 a, f32 b) {
    f32 part = a / b;

    part = part > 1.0f ? 1.0f : part;
    part = part < 0.0f ? 0.0f : part;
    return part;
}

/* The point that a speed reaches from a moby. */
static __inline__ vu0_q ahead(vu0_q speed, Moby *from) {
    return vu0_add_xyz(vu0_scale_xyz(speed, vu0_const_x(0x41200000)), from->position);
}

/* Throws six sparks from the moby, or from what it carries. */
static __inline__ void sparks(Moby *moby, Mover *mover, f32 low, f32 high, f32 low2, f32 high2, s32 color, s32 color2, f32 lift) {
    vu0_q speed, place;
    Moby *from;
    u8 *spark;
    s32 i, k;

    if (mover != 0 && mover->f5C != 0 && rand_below(2) != 0) {
        from = mover->f5C;
    } else {
        from = moby;
    }
    place = moby_get_random_surface_point(from, -1);
    for (i = 0; i < 3; i++) {
        func_00472798(&speed, low, high);
        place = ahead(speed, from);
        spark = func_004945C0(&place, &speed, rand_int(10, 30), color, rand_int(-1, -3), 0x70, 0,
                              105000.0f, 210000.0f, lift, 0);
        if (spark != 0) {
            spark[3] = rand_below(2) ? 0x48 : 0x44;
            spark[2] = D_00270918[23][0];
        }
    }
    for (k = 0; k < 3; k++) {
        func_00472798(&speed, low2, high2);
        place = ahead(speed, from);
        spark = func_004945C0(&place, &speed, rand_int(10, 30), color2, rand_int(-1, -3), 0x40, 0,
                              81900.0f, 58800.0f, lift, 0);
        if (spark != 0) {
            spark[3] = rand_below(2) ? 0x48 : 0x44;
            spark[2] = D_00270918[105][0];
        }
    }
}

/* Throws one streak from a point. */
static __inline__ void throw_streak(vu0_q *at) {
    vu0_q speed, change;
    vu0_q weight;
    f32 rate = rand_range(6.0f, 12.0f) * 0.016666668f;

    speed = vector_from_angles(D_00222010, rate, rand_angle(), rand_angle());
    weight = vu0_w_bits(0x3E4CCCCD);
    speed = vu0_set_w(speed, weight);
    change = speed;
    change = vu0_sub_z(change, vu0_const_x(0x3E2AAAAB));
    change = vu0_set_w(change, weight);
    func_00491AC0(at, &speed, &change, 0x80408080, 0x80804020, 10, 10, 10, 0x10019);
}

/* Does the damage of a jumping shock. */
static __inline__ void jump_to(Moby *moby, Moby *from, f32 damage) {
    moby_damage_queue_hit(moby, from, 0x20040, damage, moby->position, 0);
}

/* Runs the effects that hits have left on a moby: burning, shock, the spark that jumps to the next one, and so on. */
void moby_update_status_effects(Moby *moby) {
    EffectData data;
    State *reaction;
    Mover *motion;
    vu0_q velocity;

    if (moby == 0) {
        return;
    }
    reaction = func_00476660(moby);
    if (reaction == 0 || reaction->f5C == 0) {
        return;
    }
    velocity = 0;
    motion = func_004765F0(moby);
    if (motion != 0) {
        velocity = motion->f120;
    } else {
        Player *player = func_0053CC88(moby);

        if (player != 0) {
            velocity = player->f250;
        }
    }
    if (moby->u.s.flags & 1) {
        return;
    }
    if (reaction->f5C & 0x10) {
        if (func_00453538(&reaction->f68)) {
            reaction->f5C &= ~0x10;
        } else {
            callback_list_append(&D_0022121C, func_00483418, moby);
        }
    }
    if (reaction->f5C & 0x20) {
        if (func_00453538(&reaction->f6A)) {
            reaction->f5C &= ~0x20;
            moby_clear_tint(moby, 0);
        } else {
            f32 damage = 0.0f;

            data = *func_00549B00(7);
            if (func_00476690(moby) != 0) {
                f32 length = 20.0f;

                damage = reaction->fC / (data.f26 / length - 1.0f);
            }
            moby_set_tint(moby, 5, 0x80308010, 0);
            sparks(moby, motion, 0.05f, 0.075f, 0.015f, 0.06f, 0x5A182, 0x55A182, 0.0016666667f);
            if (((s32)moby + game_frame_count) % 20 == 0) {
                moby_damage_queue_hit(moby, 0, 0xA01, damage, moby->position, 0);
            }
        }
    }
    if (reaction->f5C & 0x40) {
        Contact *contact;

        if (func_00453538(&reaction->f6C)) {
            reaction->f5C &= ~0x40;
            moby_clear_tint(moby, 0);
            contact = func_0047BBD8(moby);
            if (contact != 0) {
                contact->f1C &= ~0x1000;
            }
        } else {
            contact = func_0047BBD8(moby);
            if (contact != 0) {
                contact->f1C |= 0x1000;
            }
            moby_set_tint(moby, 5, 0x8020CFFF, 0);
            sparks(moby, motion, 0.022f, 0.045f, 0.0075f, 0.03f, 0x7080, 0x7080, -0.0016666667f);
        }
    }
    if (reaction->f5C & 4) {
        if (func_00453538(&reaction->f64)) {
            reaction->f5C &= ~4;
        } else {
            f32 part = part_of(reaction->f64, 20.0f);

            func_0044E7C8(D_00221280, moby, velocity, reaction->f5E, 0x80804020, 2, 3, part);
            if (motion != 0 && motion->f5C != 0) {
                func_0044E7C8(D_00221280, motion->f5C, velocity, reaction->f5E, 0x80804020, 2, 3, part);
            }
        }
    }
    if (reaction->f5C & 0x80) {
        if (func_00453538(&reaction->f6E) || (motion != 0 && motion->f32 >= 5)) {
            Moby *next = 0;
            Health *found = 0;
            s32 n;
            Moby *other;
            f32 best;

            reaction->f6E = 0;
            reaction->f5C &= ~0x80;
            data = *func_00549B00(8);
            best = data.f28 * data.f28;
            for (n = 0; (other = target_mobys[n]) != 0; n++) {
                State *others;
                Health *health;
                f32 far;

                if (other->u.s.flags & 1) {
                    continue;
                }
                if ((other->u.f30 & 0x104100000000) == 0x4100000000 && other->f98 == 0) {
                    continue;
                }
                if (other->f98 == 0) {
                    continue;
                }
                if (moby == other) {
                    continue;
                }
                others = func_00476660(other);
                if (others == 0 || (others->f5C & 4)) {
                    continue;
                }
                health = func_00476690(other);
                if (health == 0 || (health->f2C & 7)) {
                    continue;
                }
                far = distance2(moby->position, other->position);
                if (far < best) {
                    found = health;
                    next = other;
                    best = far;
                }
            }
            if (next != 0) {
                vu0_q from, to;
                s32 i, k;

                from = moby_get_random_surface_point(moby, -1);
                to = moby_get_random_surface_point(next, -1);
                func_0044E100(D_00221280, &from, &to, 30, 4, 1, 0, moby, next, 0x80804020);
                jump_to(next, found->f18, D_0021F300[0]);
                for (i = 0; i < 12; i++) {
                    throw_streak(&to);
                }
                from = moby->f0;
                from = to_world(from);
                to = next->f0;
                to = to_world(to);
                func_0044E100(D_00221280, &from, &to, 30, 4, 1, 0, moby, next, 0x80804020);
                jump_to(next, found->f18, D_0021F300[0]);
                for (k = 0; k < 12; k++) {
                    throw_streak(&to);
                }
            }
        } else {
            f32 part = 1.0f;

            func_0044E7C8(D_00221280, moby, velocity, reaction->f5E, 0x80408080, 3, 4, part);
            if (motion != 0 && motion->f5C != 0) {
                func_0044E7C8(D_00221280, motion->f5C, velocity, reaction->f5E, 0x80408080, 3, 4, part);
            }
        }
    }
    if (reaction->f5C & 2) {
        if (func_00453538(&reaction->f62)) {
            reaction->f5C &= ~2;
        } else {
            f32 part = part_of(reaction->f62, 30.0f);

            func_0044EC80(D_00221280, moby, velocity, reaction->f5E, part, 0, 0);
            if (motion != 0 && motion->f5C != 0) {
                func_0044EC80(D_00221280, motion->f5C, velocity, reaction->f5E, part, 0, 0);
            }
        }
    }
    if (reaction->f5C & 1) {
        if (func_00453538(&reaction->f60)) {
            reaction->f5C &= ~1;
            moby->f23 = 0x80;
            if (motion != 0 && motion->f5C != 0) {
                motion->f5C->f23 = 0x80;
            }
            moby_clear_tint(moby, 0);
        } else {
            s32 still = 1;
            f32 part;

            data = *func_00549B00(3);
            if (!(func_00488A58(moby) == 0.0f)) {
                still = 0;
            }
            part = 0.5f;
            moby_set_tint(moby, 5, 0x80804000, 0);
            func_0044E588(D_00221280, moby, velocity, reaction->f5E, part);
            if (motion != 0 && motion->f5C != 0) {
                func_0044E588(D_00221280, motion->f5C, velocity, reaction->f5E, part);
            }
            if (still) {
                moby->f23 = 0x80;
                if (motion != 0 && motion->f5C != 0) {
                    motion->f5C->f23 = 0x80;
                }
            }
        }
    }
    if (reaction->f5C & 8) {
        if (func_00453538(&reaction->f66)) {
            reaction->f5C &= ~8;
        } else {
            f32 part = 1.2f;

            moby_spray_particles(moby, velocity, reaction->f5E, 0x4F804020, 10, 16, 0x5E, 0, 0, part);
            if (motion != 0 && motion->f5C != 0) {
                moby_spray_particles(motion->f5C, velocity, reaction->f5E, 0x4F804020, 10, 16, 0x5E, 0, 0, part);
            }
        }
    }
}
