/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* A vector times a factor. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *v, const vu0_q *factor) {
    *out = vu0_scale_xyz(*v, *factor);
}

static __inline__ vu0_q scaled(vu0_q v, vu0_q factor) {
    vu0_q r;

    scale_to(&r, &v, &factor);
    return r;
}

/* A vector with another w. */
static __inline__ void weigh_to(vu0_q *out, const vu0_q *v, const vu0_q *w) {
    *out = vu0_set_w(*v, *w);
}

static __inline__ vu0_q weighed(vu0_q v, vu0_q w) {
    vu0_q r;

    weigh_to(&r, &v, &w);
    return r;
}

/* The sum of two vectors. */
static __inline__ void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q added(vu0_q a, vu0_q b) {
    vu0_q r;

    add_to(&r, &a, &b);
    return r;
}

/* A place in the 1/1024 units of a moby's matrix as one in the world's units. */
static __inline__ vu0_q to_world(vu0_q place) {
    return scaled(place, vu0_const_x(0x3A800000));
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
f32 D_0021F380[1] = { 2.0f };
extern s32 D_0022131C;
extern s32 D_00221380[2];
extern s32 D_00222110[2];
extern Moby *target_mobys[];
extern u8 *D_00270A18[];

extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_0044E7A8(void *, vu0_q *, vu0_q *, s32, s32, s32, s32, Moby *, Moby *, u32);
extern void func_0044EC30(void *, Moby *, vu0_q, s32, f32);
extern void func_0044EEA8(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern void func_0044F390(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern s32 func_00453D50(u16 *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_00474E58(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern Mover *func_00476ED0(Moby *);
extern State *func_00476F40(Moby *);
extern Health *func_00476F70(Moby *);
extern void moby_spray_particles(Moby *, vu0_q, s32, u32, s32, s32, s32, s32, s32, f32);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern void func_00477A40(Moby *, void *);
extern Contact *func_0047C510(Moby *);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern void func_00483DE0(void *);
extern f32 func_00489510(Moby *);
extern void func_004925B0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern u8 *func_00495140(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Player *func_0053E038(Moby *);
extern EffectData *func_0054B068(s32);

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
    vu0_q r = scaled(speed, vu0_const_x(0x41200000));

    r = added(r, from->position);
    return r;
}

/* Throws six sparks from the moby, or from what it carries. */
static __inline__ void sparks(Moby *moby, Mover *mover, f32 low, f32 high, f32 low2, f32 high2, s32 color, s32 color2, f32 lift) {
    vu0_q speed, place;
    Moby *from;
    u8 *spark;
    s32 i, k;

    if (mover != 0 && mover->f5C != 0 && func_00472E40(2) != 0) {
        from = mover->f5C;
    } else {
        from = moby;
    }
    place = moby_get_random_surface_point(from, -1);
    for (i = 0; i < 3; i++) {
        func_00473078(&speed, low, high);
        place = ahead(speed, from);
        spark = func_00495140(&place, &speed, (func_00472E70(10, 30) * 5 + 2) / 6, color, func_00472E70(-1, -3), 0x70, 0,
                              105000.0f, 210000.0f, lift, 0);
        if (spark != 0) {
            spark[3] = func_00472E40(2) ? 0x48 : 0x44;
            spark[2] = D_00270A18[23][0];
        }
    }
    for (k = 0; k < 3; k++) {
        func_00473078(&speed, low2, high2);
        place = ahead(speed, from);
        spark = func_00495140(&place, &speed, (func_00472E70(10, 30) * 5 + 2) / 6, color2, func_00472E70(-1, -3), 0x40, 0,
                              81900.0f, 58800.0f, lift, 0);
        if (spark != 0) {
            spark[3] = func_00472E40(2) ? 0x48 : 0x44;
            spark[2] = D_00270A18[105][0];
        }
    }
}

/* Throws one streak from a point. */
static __inline__ void throw_streak(vu0_q *at) {
    vu0_q speed, change;
    vu0_q weight;
    f32 rate = func_00472EB8(6.0f, 12.0f) * 0.0200000014f;

    speed = func_004FF8C0(D_00222110, rate, func_00472F70(), func_00472F70());
    weight = vu0_w_bits(0x3E4CCCCD);
    speed = weighed(speed, weight);
    change = speed;
    change = vu0_sub_z(change, vu0_const_x(0x3E4F87DB));
    change = weighed(change, weight);
    func_004925B0(at, &speed, &change, 0x80408080, 0x80804020, 8, 8, 8, 0x10019);
}

/* Does the damage of a jumping shock. */
static __inline__ void jump_to(Moby *moby, Moby *from, f32 damage) {
    func_00474E58(moby, from, 0x20040, damage, moby->position, 0);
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
    reaction = func_00476F40(moby);
    if (reaction == 0 || reaction->f5C == 0) {
        return;
    }
    velocity = 0;
    motion = func_00476ED0(moby);
    if (motion != 0) {
        velocity = motion->f120;
    } else {
        Player *player = func_0053E038(moby);

        if (player != 0) {
            velocity = player->f250;
        }
    }
    if (moby->u.s.flags & 1) {
        return;
    }
    if (reaction->f5C & 0x10) {
        if (func_00453D50(&reaction->f68)) {
            reaction->f5C &= ~0x10;
        } else {
            func_00449A28(&D_0022131C, func_00483DE0, moby);
        }
    }
    if (reaction->f5C & 0x20) {
        if (func_00453D50(&reaction->f6A)) {
            reaction->f5C &= ~0x20;
            func_00477A40(moby, 0);
        } else {
            f32 damage = 0.0f;

            data = *func_0054B068(7);
            if (func_00476F70(moby) != 0) {
                f32 length = 17.0f;

                damage = reaction->fC / (data.f26 / length - 1.0f);
            }
            moby_set_tint(moby, 5, 0x80308010, 0);
            sparks(moby, motion, 0.05f, 0.075f, 0.015f, 0.06f, 0x5A182, 0x55A182, 0.0024f);
            if (((s32)moby + game_frame_count) % 17 == 0) {
                func_00474E58(moby, 0, 0xA01, damage, moby->position, 0);
            }
        }
    }
    if (reaction->f5C & 0x40) {
        Contact *contact;

        if (func_00453D50(&reaction->f6C)) {
            reaction->f5C &= ~0x40;
            func_00477A40(moby, 0);
            contact = func_0047C510(moby);
            if (contact != 0) {
                contact->f1C &= ~0x1000;
            }
        } else {
            contact = func_0047C510(moby);
            if (contact != 0) {
                contact->f1C |= 0x1000;
            }
            moby_set_tint(moby, 5, 0x8020CFFF, 0);
            sparks(moby, motion, 0.022f, 0.045f, 0.0075f, 0.03f, 0x7080, 0x7080, -0.0024f);
        }
    }
    if (reaction->f5C & 4) {
        if (func_00453D50(&reaction->f64)) {
            reaction->f5C &= ~4;
        } else {
            f32 part = part_of(reaction->f64, 17.0f);

            func_0044EEA8(D_00221380, moby, velocity, reaction->f5E, 0x80804020, 2, 3, part);
            if (motion != 0 && motion->f5C != 0) {
                func_0044EEA8(D_00221380, motion->f5C, velocity, reaction->f5E, 0x80804020, 2, 3, part);
            }
        }
    }
    if (reaction->f5C & 0x80) {
        if (func_00453D50(&reaction->f6E) || (motion != 0 && motion->f32 >= 5)) {
            Moby *next = 0;
            Health *found = 0;
            s32 n;
            Moby *other;
            f32 best;

            reaction->f6E = 0;
            reaction->f5C &= ~0x80;
            data = *func_0054B068(8);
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
                others = func_00476F40(other);
                if (others == 0 || (others->f5C & 4)) {
                    continue;
                }
                health = func_00476F70(other);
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
                func_0044E7A8(D_00221380, &from, &to, 25, 4, 1, 0, moby, next, 0x80804020);
                jump_to(next, found->f18, D_0021F380[0]);
                for (i = 0; i < 12; i++) {
                    throw_streak(&to);
                }
                from = moby->f0;
                from = to_world(from);
                to = next->f0;
                to = to_world(to);
                func_0044E7A8(D_00221380, &from, &to, 25, 4, 1, 0, moby, next, 0x80804020);
                jump_to(next, found->f18, D_0021F380[0]);
                for (k = 0; k < 12; k++) {
                    throw_streak(&to);
                }
            }
        } else {
            f32 part = 1.0f;

            func_0044EEA8(D_00221380, moby, velocity, reaction->f5E, 0x80408080, 3, 4, part);
            if (motion != 0 && motion->f5C != 0) {
                func_0044EEA8(D_00221380, motion->f5C, velocity, reaction->f5E, 0x80408080, 3, 4, part);
            }
        }
    }
    if (reaction->f5C & 2) {
        if (func_00453D50(&reaction->f62)) {
            reaction->f5C &= ~2;
        } else {
            f32 part = part_of(reaction->f62, 25.0f);

            func_0044F390(D_00221380, moby, velocity, reaction->f5E, part, 0, 0);
            if (motion != 0 && motion->f5C != 0) {
                func_0044F390(D_00221380, motion->f5C, velocity, reaction->f5E, part, 0, 0);
            }
        }
    }
    if (reaction->f5C & 1) {
        if (func_00453D50(&reaction->f60)) {
            reaction->f5C &= ~1;
            moby->f23 = 0x80;
            if (motion != 0 && motion->f5C != 0) {
                motion->f5C->f23 = 0x80;
            }
            func_00477A40(moby, 0);
        } else {
            s32 still = 1;
            f32 part;

            data = *func_0054B068(3);
            if (!(func_00489510(moby) == 0.0f)) {
                still = 0;
            }
            part = 0.5f;
            moby_set_tint(moby, 5, 0x80804000, 0);
            func_0044EC30(D_00221380, moby, velocity, reaction->f5E, part);
            if (motion != 0 && motion->f5C != 0) {
                func_0044EC30(D_00221380, motion->f5C, velocity, reaction->f5E, part);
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
        if (func_00453D50(&reaction->f66)) {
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
