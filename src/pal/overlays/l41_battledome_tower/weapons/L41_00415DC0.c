/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2EF0 - 0xB0];
    Moby *moby;
} Hero;

typedef struct {
    f32 points;
    s16 flash;
    s16 pad6;
    s32 color;
    s32 sound;
    f32 hitTimer;
    s32 timer;
    s16 timers[4];
    s32 slots[4];
    u8 pad30[0x10];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Info;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Info *info;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0x1C - 0x11];
    Moby *owner;
} Sound;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3;
    s32 color;
    u8 pad8[4];
    f32 size;
    vu0_q position;
    u8 pad20[4];
    Moby *owner;
    u8 pad28[8];
    f32 offset[3];
} Particle;

typedef struct {
    vu0_q direction;
    Moby *source;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 kind;
    s32 f1C;
    s32 f20;
} Damage;

typedef struct {
    f32 health;
    u8 pad4[0x10];
    f32 height;
} Health;

s32 D_00221460 = 0x7F2020;
s32 D_00221464 = 0x20207F;
s32 D_00221468 = 0x205020;
s32 D_0022146C = 0x20207F;
f32 D_0022147C = 3.0f;
s32 D_0022148C = 0;
f32 D_00221490 = 1.0f;
s32 D_002214A8 = 15;
s32 D_002214AC = 0x28;
f32 D_L41_002214B0[1] = {0.7f};
s32 D_L41_002214B4[1] = {0x7F000000};
f32 D_L41_002214B8 = 0.15f;
s32 D_002214C0[1] = {0x1E};
extern s32 D_0021DE3C;
extern s32 D_00222618;
extern s32 D_00223550;
extern s16 D_00223720[] __attribute__((section(".sdata")));
extern s16 D_00223730[] __attribute__((section(".sdata")));
extern s16 D_00223740[] __attribute__((section(".sdata")));
extern vu0_q D_0022CE00[];
extern Moby *D_00244EC0[];
extern u8 *D_002775D8[];
extern vu0_q D_00376240[];
extern Particle *D_00376560[];
extern s32 D_00376580[];
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern s32 timer_tick_short(s16 *);
extern s32 func_00453DB8(f32 *);
extern s32 func_00454480(s32, s32, f32);
extern Sound *sound_from_handle(s16);
extern void func_0046C6B0(Moby *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern void func_00473078(vu0_q *, f32, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern Health *func_00476F70(Moby *);
extern s32 func_004E28D8(Moby *, s16);
extern void sound_stop_handle(s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern Particle *func_L01_005CE9C0(vu0_q *, s32, s32, s32);
extern void func_L41_00416720(void *);
extern void func_L41_004179E0(const vu0_q *, u32);
extern s32 func_L41_00417BB8(void *, f32);
extern void func_L41_005A38E0(void);
extern f32 func_L41_005A3908(void);
extern void func_L41_005A3918(void);

/* The number of 50 Hz frames for a number of 60 Hz frames. */
static __inline__ s32 frames(s32 count) {
    return (count * 5 + 2) / 6;
}

/* A random number of 60 Hz frames between two bounds, as 50 Hz frames. */
static __inline__ s32 random_frames(s32 low, s32 high) {
    return frames(func_00472E70(low, high));
}

/* Stores a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Stores a vector and scales it to length 1. */
static __inline__ void set_unit(vu0_q *unit, vu0_q v, vu0_q *saved) {
    *unit = v;
    vu0_normalize_in(unit, saved);
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear(), *x);
}

/* The quaternion of a turn about a unit axis. */
static __inline__ void axis_quat_to(vu0_q *quat, const vu0_q *unit, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    quat_to(quat, unit, &lanes);
}

/* A vector turned the other way round by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale_root2(*quat));
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q side, f32 angle, vu0_q *saved) {
    vu0_q quat, unit;
    vu0_q *to = &quat;

    set_unit(&unit, side, saved);
    axis_quat_to(to, &unit, angle);
    spin_to(out, &v, &quat);
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v, vu0_q *saved) {
    vu0_q unit;

    set_unit(&unit, v, saved);
    return unit;
}

/* A vector of length r with two angles. */
static __inline__ vu0_q polar(f32 r, f32 a, f32 b) {
    vu0_q v = func_004FF8C0(&D_00223550, r, a, b);

    return v;
}

/* Gives the shield the color a part of the way from one color to another. */
static __inline__ void set_color(Vars *vars, s32 from, s32 to, f32 part) {
    vars->color = func_00454480(from, to, part);
}

/* The sum of two vectors. */
static __inline__ void add_to(vu0_q *o, const vu0_q *a, const vu0_q *b) {
    *o = vu0_add_xyz(*a, *b);
}

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *o, const vu0_q *a) {
    *o = *a;
}

/* Puts the width of the arc into w. */
static __inline__ void set_w_to(vu0_q *o) {
    *o = vu0_set_w(*o, vu0_w_bits(0x3D23D70A));
}

/* The difference of two vectors. */
static __inline__ void sub_to(vu0_q *o, const vu0_q *a, const vu0_q *b) {
    *o = vu0_sub_xyz(*a, *b);
}

/* Stops the shield's sound if its slot still belongs to it. */
static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    Sound *sound = sound_from_handle(vars->sound);

    if (sound != 0 && moby == sound->owner && sound->active != 0) {
        sound_stop_handle(vars->sound);
        vars->sound = -1;
    }
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L41_00415DC0(Moby *moby) __attribute__((register_precision(s4, 128)));

/* Updates the hero's shield: it follows the hero, flashes when its points drop, throws sparkles,
   damages what it touches and starts new lightning arcs. It is removed when its points run out
   or after 40 zaps. hit.direction is read before it is set, as on the disc: its x, y and z are
   written later. */
void func_L41_00415DC0(Moby *moby) {
    Vars *vars = moby->vars;
    f32 points;
    f32 flash_ratio;
    vu0_q center;
    vu0_q position;
    vu0_q direction;
    vu0_q start;
    s32 i, j, k, b;

    if (D_0021DE3C != 0) {
        return;
    }
    moby->position = vars->hero->position;
    func_L41_005A38E0();
    if (D_0021DE3C == 0) {
        if (func_004E28D8(moby, vars->sound) == 0) {
            vars->sound = func_004E2EF0(3, 4, moby);
        }
    } else if (func_004E28D8(moby, vars->sound) != 0) {
        stop_sound(moby, vars);
    }
    points = func_L41_005A3908();
    if (func_L41_00417BB8(moby, points) == 0 || D_0022148C == 40) {
        stop_sound(moby, vars);
        vars->sound = -1;
        D_0022148C = 0;
        func_L41_005A3918();
        func_004E2EF0(2, 0, moby);
        func_0046C6B0(moby);
        return;
    }
    if (points != vars->points) {
        vars->points = points;
        vars->flash = frames(D_002214C0[0]);
    }
    flash_ratio = (f32)vars->flash / (f32)frames(D_002214C0[0]);
    if (moby->kind == 0x1B37) {
        set_color(vars, D_00221460, D_00221464, flash_ratio);
    } else {
        set_color(vars, D_00221468, D_0022146C, flash_ratio);
    }
    timer_tick_short(&vars->flash);
    moby->position = vu0_add_xyz(vars->hero->position, vu0_scale_xyz(vars->hero->moby->basis[2], vu0_const_x(0x3F400000)));
    func_0046D258(vars->hero->moby, 10, &center);
    for (i = 0; i < 8; i++) {
        if (D_00376560[i] == 0) {
            s32 life = random_frames(D_002214A8, D_002214AC);
            Particle *particle;

            position = polar(D_00221490, func_00472F70(), func_00472F70());
            position = vu0_add_xyz(position, center);
            particle = D_00376560[i] = func_L01_005CE9C0(&position, life, 2, 1);
            if (particle != 0) {
                vec_unpack(particle->offset, vu0_sub_xyz(particle->position, moby->position));
                particle->owner = moby;
                particle->color = D_L41_002214B4[0] | vars->color;
                particle->size = D_L41_002214B0[0] * 210000.0f;
                particle->texture = D_002775D8[0x3E][1];
                D_00376580[i] = life;
            }
            particle = func_L01_005CE9C0(&position, life, 2, 1);
            if (particle != 0) {
                vec_unpack(particle->offset, vu0_sub_xyz(particle->position, moby->position));
                particle->owner = moby;
                particle->color = 0x307F7F7F;
                particle->size = D_L41_002214B0[0] * 210000.0f * 0.3f;
                particle->texture = D_002775D8[0x3E][1];
            }
        } else if (func_00453CE8(&D_00376580[i]) != 0) {
            D_00376560[i] = 0;
        }
    }
    func_00453CE8(&vars->timer);
    for (j = 0; j < 4; j++) {
        if (timer_tick_short(&vars->timers[j]) != 0) {
            vars->slots[j] = 0;
        }
    }
    if (func_00453DB8(&vars->hitTimer) != 0) {
        s32 count = coll_test_sphere(&moby->position, 1, vars->hero->moby, 0, D_0022147C * 0.3f);

        if (count != 0) {
            Damage hit;
            vu0_q saved[2];
            vu0_q tip;

            hit.flags = 0x800;
            hit.f20 = 1;
            hit.direction = vu0_set_w(hit.direction, vu0_w_bits(0x45AFDF66));
            hit.f18 = 3;
            hit.f19 = 2;
            hit.kind = moby->kind;
            hit.source = moby;
            hit.f1C = 0;
            for (k = 0; k < count; k++) {
                Moby *target = D_00244EC0[k];
                Health *health;
                const vu0_q *axes = moby->basis;
                vu0_q place;

                if (target->f31 == 0 || target == 0 || target->state == 0xFE || target->state == 0xFD) {
                    continue;
                }
                if (target->info == 0 || target->info->kind != 5) {
                    continue;
                }
                health = func_00476F70(target);
                if (health != 0) {
                    if (health->health <= 0.0f) {
                        continue;
                    }
                    place = vu0_add_xyz(target->position, vu0_scale_xyz(axes[2], vu0_load_x(health->height)));
                } else {
                    place = target->position;
                }
                hit.direction = vu0_sub_xyz(place, moby->position);
                hit.direction = unit_of(hit.direction, saved);
                moby_damage_queue(target, &hit);
                set_to(&tip, vu0_add_xyz(moby->position, vu0_scale_xyz(hit.direction, vu0_float_x(D_0022147C * 0.3f))));
                func_L41_004179E0(&tip, vars->color);
                vars->hitTimer = 0.5f;
            }
        }
    }
    start = center;
    for (b = 0; b < 5; b++) {
        if (timer_tick_short(&D_00223720[b]) != 0) {
            D_00223720[b] = 0;
        }
        if (D_00223720[b] == 0) {
            vu0_q saved[2];
            s32 life = random_frames(3, 45);
            f32 sign;
            s32 n;

            D_00223720[b] = life;
            D_00223740[b] = life;
            D_00223730[b] = 0x40;
            func_00473078(&direction, D_L41_002214B8, D_L41_002214B8);
            sign = 1.0f;
            copy_to(&D_00376240[b * 10], &start);
            D_00376240[b * 10] = vu0_set_w(D_00376240[b * 10], vu0_w_bits(0x3D23D70A));
            for (n = 1; n < 10; n++) {
                const vu0_q *at, *last;
                vu0_q *to;
                vu0_q away, place, view;
                f32 angle;

                at = &D_00376240[b * 10 + n - 1];
                copy_to(&place, at);
                view = D_0022CE00[0];
                sub_to(&away, &place, &view);
                angle = func_00472EB8(0.08726646f, 1.3089969f) * sign;
                sign = -sign;
                turn_about(&direction, direction, away, angle, saved);
                to = &D_00376240[b * 10 + n];
                last = &D_00376240[b * 10 + n - 1];
                add_to(to, last, &direction);
                set_w_to(to);
            }
        }
    }
    func_00449A28(&D_00222618, func_L41_00416720, moby);
}
