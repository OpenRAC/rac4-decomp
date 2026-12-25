/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    u8 pad00[0x24];
    f32 f24;
} Class;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x24 - 0x20];
    Class *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u16 f74;
    u8 pad76[0xBC - 0x76];
    s16 fBC;
    vu0_q fC0[3];
    Vector fF0;
} Moby;

typedef struct {
    u8 pad00[0x28];
    void (*f28)(Hero *);
} Methods;

typedef struct {
    s32 f0;
    u8 pad04[0x50 - 0x4];
} Slot;

typedef struct {
    s32 kind;
    f32 f4;
    f32 f8;
    s32 fC;
} Rate;

typedef struct {
    u8 pad00[0x27];
    u8 f27[13];
    s16 f34;
} Game;

typedef struct {
    u8 pad00[0xA8];
    u8 fA8[8];
} Setup;

struct Hero {
    u8 pad0000[0x14];
    Methods *f14;
    u8 pad0018[0x20 - 0x18];
    vu0_q f20[4];
    vu0_q f60[4];
    Vector fA0;
    Vector fB0;
    u8 pad00C0[0xD0 - 0xC0];
    vu0_q fD0;
    u8 pad00E0[0x634 - 0xE0];
    Moby *f634;
    u8 pad0638[0x1480 - 0x638];
    f32 f1480;
    f32 f1484;
    f32 f1488;
    u8 pad148C[0x1870 - 0x148C];
    s32 f1870;
    f32 f1874;
    f32 f1878;
    u8 pad187C[0x18D0 - 0x187C];
    vu0_q f18D0[3];
    vu0_q f1900[7];
    u8 f1970[0x1A30 - 0x1970];
    vu0_q f1A30;
    u8 pad1A40[0x1A50 - 0x1A40];
    u16 f1A50;
    void *f1A54;
    vu0_q *f1A58;
    vu0_q *f1A5C;
    u8 pad1A60[0x1A94 - 0x1A60];
    f32 f1A94;
    u8 pad1A98[0x1A9C - 0x1A98];
    s32 f1A9C;
    Hero *f1AA0;
    u8 pad1AA4[0x1AA8 - 0x1AA4];
    s32 f1AA8;
    u8 pad1AAC[0x1AFC - 0x1AAC];
    f32 f1AFC;
    u8 pad1B00[0x2318 - 0x1B00];
    Slot f2318[6];
    u8 pad24F8[0x2659 - 0x24F8];
    u8 f2659;
    u8 pad265A[0x266D - 0x265A];
    u8 f266D;
    u8 pad266E[0x26E8 - 0x266E];
    s16 f26E8[2];
    u8 pad26EC[0x2D30 - 0x26EC];
    s32 f2D30[9];
    u8 pad2D54[0x2D78 - 0x2D54];
    Rate f2D78[4];
    u8 pad2DB8[0x2E24 - 0x2DB8];
    f32 f2E24;
    f32 f2E28;
    s16 f2E2C;
    u8 pad2E2E[0x2E48 - 0x2E2E];
    f32 f2E48;
    f32 f2E4C;
    u8 pad2E50[0x2E58 - 0x2E50];
    s32 f2E58;
    u8 pad2E5C[0x2E60 - 0x2E5C];
    s32 f2E60;
    u8 pad2E64[0x2E84 - 0x2E64];
    s8 f2E84;
    u8 pad2E85[0x2ED5 - 0x2E85];
    s8 f2ED5;
    u8 pad2ED6[0x2EF0 - 0x2ED6];
    Moby *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2F70 - 0x2F18];
    vu0_q f2F70;
    vu0_q f2F80;
    u8 pad2F90[0x2FC0 - 0x2F90];
    f32 f2FC0;
};

extern Game D_00171BC0;
extern Setup D_00171DB8;
extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 D_0021EEA8;
extern s32 current_challenge_index;
u16 D_00220CB0[1] = {0x1002};
extern s32 overlay_camera_focus[2];
extern Moby *moby_array;
extern Moby *moby_list_start;
extern vu0_q D_00239860[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004426C8(vu0_q *, s32, void *, f32);
extern void func_00458270(void *, vu0_q *, f32, f32, void *);
extern void func_00462688(s32);
extern void func_004626D0(Moby *);
extern Moby *func_0046C1F0(s32, s32);
extern s32 func_00472E70(s32, s32);
extern s32 moby_change_class(Moby *, s32);
extern void func_0047C2F0(void *, void *);
extern void func_0047F490(Moby *, s32);
extern void func_005123E8(Hero *, Moby *);
extern void func_00513AC8(Hero *);
extern void func_00514498(Hero *);
extern void func_0051DAC0(Hero *, s32);
extern void func_00523A60(Hero *, s32);
extern void func_00524408(Hero *, s32, s32);
extern void aim_search_update(void *);
extern void func_00528248(Hero *);
extern void func_005283E0(Hero *);
extern void func_00528508(Hero *);

/* The vector of ones of the lengths. GCC gives the hoisted ones their stack slot by the line this stands on. */
static __inline__ vu0_q ones(void) {
    return vu0_ones_here();
}

/* Sine and cosine of an angle. */
static __inline__ void sin_cos(f32 angle, f32 *s, f32 *c) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    *s = sc[0];
    *c = sc[1];
}

/* Two floats side by side. */
static __inline__ void set_pair(vu0_q *pair, const f32 *x, const f32 *y) {
    *pair = vu0_quad_floats(*x, *y);
}

/* A row (x, y, z, 0) from three floats. */
static __inline__ void set_row(vu0_q *row, const f32 *x, const f32 *y, const f32 *z) {
    vu0_q xy;
    vu0_q zw = vu0_z_and_zero(*z);

    set_pair(&xy, x, y);
    *row = vu0_join(xy, zw);
}

/* x and y times by. */
static __inline__ void scale_pair(f32 *a, f32 *b, f32 by, f32 x, f32 y) {
    *a = x * by;
    *b = y * by;
}

/* The three rows of the rotation of the Euler angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    vu0_q row;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    f32 x, y, z;

    sin_cos(angle[0], &sx, &cx);
    sin_cos(angle[1], &sy, &cy);
    sin_cos(angle[2], &sz, &cz);
    scale_pair(&sxsy, &cxsy, sy, sx, cx);
    x = cy * cz;
    y = cy * sz;
    z = -sy;
    set_row(&row, &x, &y, &z);
    part->fC0[0] = row;
    x = cz * sxsy - cx * sz;
    y = cx * cz + sxsy * sz;
    z = cy * sx;
    set_row(&row, &x, &y, &z);
    part->fC0[1] = row;
    x = cxsy * cz + sx * sz;
    y = -cz * sx + cxsy * sz;
    z = cx * cy;
    set_row(&row, &x, &y, &z);
    part->fC0[2] = row;
}

/* Steps of a vector: a worker over addresses and a front over values. */
static __inline__ void add_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q plus(vu0_q a, vu0_q b) {
    vu0_q r;

    add_to(&r, &a, &b);
    return r;
}

static __inline__ void take_from(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q less(vu0_q a, vu0_q b) {
    vu0_q r;

    take_from(&r, &a, &b);
    return r;
}

static __inline__ void scaled_to(vu0_q *r, const vu0_q *v, const vu0_q *s) {
    *r = vu0_scale_xyz(*v, *s);
}

static __inline__ vu0_q times(vu0_q v, vu0_q s) {
    vu0_q r;

    scaled_to(&r, &v, &s);
    return r;
}

static __inline__ void set_vector(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

static __inline__ void move_by(vu0_q *place, const vu0_q *way) {
    *place = plus(*place, *way);
}

static __inline__ void move_to(vu0_q *place, const vu0_q *goal) {
    *place = vu0_add_xyz(*place, less(*goal, *place));
}

static __inline__ void unit_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
    vu0_normalize_by(out, ones());
}

static __inline__ void scale_to(vu0_q *out, const vu0_q *v, vu0_q x) {
    *out = times(*v, x);
}

/* Sets a hero up for a new life: finds or makes his moby, puts it on the ground at its start, and resets his state, his
   camera and his rates. */
void hero_init_state(Hero *hero, Moby *moby, vu0_q *position, vu0_q *rotation, s32 player_index) {
    s32 kept[6];
    vu0_q way, from;
    struct {
        vu0_q q;
    } to;
    s32 i;

    for (i = 0; i < 6; i++) {
        Slot *slot = &hero->f2318[i];
        kept[i] = slot->f0;
    }
    hero->f14->f28(hero);
    hero->f2F10 = player_index;
    func_00513AC8(hero);
    for (i = 0; i < 6; i++) {
        Slot *slot = &hero->f2318[i];
        kept[i] = slot->f0;
    }
    if (D_0021EEA8 != 0) {
        hero->fD0 = *(vu0_q *)overlay_camera_focus;
        hero->f2659 = 2;
    }
    if (moby != 0) {
        hero->f2EF0 = moby;
        hero->f2EF0->f10 = *position;
        hero->f2EF0->fF0.q = *rotation;
        hero->fA0.q = *position;
        hero->fB0.q = *rotation;
    } else {
        Moby *other, *list;

        for (i = 0, list = moby_array; list + i < moby_list_start; i++) {
            other = list + i;
            if (other->fBC == 0x171C) {
                vu0_q way, from;
                struct {
                    vu0_q q;
                } to;

                if (player_index == 0) {
                    moby_change_class(other, 0x23F7);
                    hero->f2EF0 = &moby_array[i];
                    hero->f2EF0->f74 |= D_00220CB0[0];
                    hero->f2F14 = 1;
                    func_0047F490(hero->f2EF0, 1);
                } else {
                    vu0_q at, lift, side;
                    s32 tries = 0;
                    Moby *copy = func_0046C1F0(0x23F7, 0xF0);

                    func_0047C2F0(copy, 0);
                    hero->f2EF0 = copy;
                    copy->f74 |= D_00220CB0[0];
                    func_004626D0(copy);
                    func_00462688(D_00171BC0.f34);
                    scale_to(&side, &moby_array[i].fC0[1], vu0_float_x(player_index * 0.45f * 2.0f));
                    at = plus(moby_array[i].f10, side);
                    set_vector(&hero->f2EF0->fF0.q, &moby_array[i].fF0.q);
                    lift = times(moby_array[i].fC0[2], vu0_const_x(0x3EF1EB84));
                    move_by(&at, &lift);
                    while (func_004426C8(&at, 0x24, hero->f2EF0, 0.45f) && tries < 4) {
                        tries++;
                        move_to(&at, &D_00239860[1]);
                    }
                    at = less(at, lift);
                    hero->f2EF0->f10 = at;
                    hero->fA0.q = hero->f2EF0->f10;
                }
                euler_basis(hero->f2EF0, hero->f2EF0->fF0.f);
                hero->fB0.q = hero->f2EF0->fF0.q;
                to.q = vu0_resize_by(&hero->f2EF0->fC0[2], -3.0f, ones());
                set_vector(&way, &hero->f2EF0->fC0[2]);
                unit_to(&way, &way);
                from = way;
                move_by(&from, &hero->f2EF0->f10);
                move_by(&to.q, &hero->f2EF0->f10);
                if (coll_test_line(&from, &to.q, 2, hero->f2EF0, 0)) {
                    hero->f2EF0->f10 = D_00239860[0];
                }
                hero->fA0.q = hero->f2EF0->f10;
                break;
            } else if (other->fBC == 0x23F7) {
                vu0_q way, from;
                struct {
                    vu0_q q;
                } to;

                if (player_index == 0) {
                    hero->f2EF0 = other;
                    hero->f2EF0->f74 |= D_00220CB0[0];
                    hero->f2F14 = 1;
                    func_0047F490(hero->f2EF0, 1);
                } else {
                    s32 here, elsewhere;
                    Moby *copy = func_0046C1F0(0x23F7, 0xF0);

                    func_0047C2F0(copy, 0);
                    hero->f2EF0 = copy;
                    copy->f74 |= D_00220CB0[0];
                    func_004626D0(copy);
                    func_00462688(D_00171BC0.f34);
                    elsewhere = current_level != 0x1F;
                    here = current_challenge_index == 2;
                    if (elsewhere) {
                        here = 0;
                    }
                    if (here) {
                        vu0_q xy = vu0_pair_const_q(0x44080000, 0x44084000);
                        vu0_q zw = vu0_pair_const_q(0x42C80000, 0);

                        hero->f2EF0->f10 = vu0_set_xyz(hero->f2EF0->f10, vu0_join(xy, zw));
                        hero->f2EF0->fF0.f[2] = 2.6f;
                        hero->fA0.q = hero->f2EF0->f10;
                    } else {
                        vu0_q at, lift, side;
                        s32 tries = 0;

                        scale_to(&side, &moby_array[i].fC0[1], vu0_float_x(player_index * 0.45f * 2.0f));
                        at = plus(moby_array[i].f10, side);
                        set_vector(&hero->f2EF0->fF0.q, &moby_array[i].fF0.q);
                        lift = times(moby_array[i].fC0[2], vu0_const_x(0x3EF1EB84));
                        move_by(&at, &lift);
                        while (func_004426C8(&at, 0x24, hero->f2EF0, 0.45f) && tries < 4) {
                            tries++;
                            move_to(&at, &D_00239860[1]);
                        }
                        at = less(at, lift);
                        hero->f2EF0->f10 = at;
                        hero->fA0.q = hero->f2EF0->f10;
                    }
                }
                euler_basis(hero->f2EF0, hero->f2EF0->fF0.f);
                hero->fB0.q = hero->f2EF0->fF0.q;
                to.q = vu0_resize_by(&hero->f2EF0->fC0[2], -3.0f, ones());
                set_vector(&way, &hero->f2EF0->fC0[2]);
                unit_to(&way, &way);
                from = way;
                move_by(&from, &hero->f2EF0->f10);
                move_by(&to.q, &hero->f2EF0->f10);
                if (coll_test_line(&from, &to.q, 2, hero->f2EF0, 0)) {
                    hero->f2EF0->f10 = D_00239860[0];
                }
                hero->fA0.q = hero->f2EF0->f10;
                break;
            }
        }
    }
    hero->f2EF0->f34 |= 8;
    func_005123E8(hero, hero->f2EF0);
    euler_basis(hero->f2EF0, hero->f2EF0->fF0.f);
    to.q = vu0_resize_by(&hero->f2EF0->fC0[2], -3.0f, ones());
    set_vector(&way, &hero->f2EF0->fC0[2]);
    unit_to(&way, &way);
    from = way;
    move_by(&from, &hero->fA0.q);
    move_by(&to.q, &hero->fA0.q);
    if (coll_test_line(&from, &to.q, 2, hero->f2EF0, 0)) {
        hero->fA0.q = D_00239860[0];
    }
    hero->f2EF0->f34 |= 2;
    hero->f2EF0->f70 = hero->f2EF0->f24->f24 * 1.2f;
    hero->f634 = hero->f2EF0;
    func_0051DAC0(hero, 1);
    func_00514498(hero);
    func_00524408(hero, 0, 0);
    hero->f2ED5 = -1;
    for (i = 1; i >= 0; i--) {
        hero->f26E8[i] = -1;
    }
    if (is_online_game == 0 && D_0021EE58 == 1 && hero->f2F10 == 1) {
        if (D_00171BC0.f27[0] != 0) {
            D_00171BC0.f27[1] = D_00171BC0.f27[0] == D_00171BC0.f27[1];
            if (D_00171BC0.f27[1] != 0) {
                if (D_00171BC0.f27[0] == 2) {
                    D_00171BC0.f27[1] = 3;
                } else {
                    D_00171BC0.f27[1] = 2;
                }
            }
        }
    }
    if (is_online_game != 1 && D_00171BC0.f27[hero->f2F10] != 0) {
        func_00523A60(hero, D_00171BC0.f27[hero->f2F10]);
    }
    for (i = 8; i >= 0; i--) {
        hero->f2D30[i] = -1;
    }
    hero->f2E24 = 2.125f;
    hero->f2E28 = 1.25f;
    hero->f1870 = func_00472E70(150, 250);
    hero->f1874 = 0.007f;
    hero->f1878 = 0.3f;
    hero->f1480 = 1.16f;
    hero->f1484 = vu0_lane_z(hero->fA0.q);
    hero->f1488 = 0.12f;
    hero->f2E48 = 10.0f;
    hero->f2E4C = 13.0f;
    hero->f2E58 = 0;
    hero->f2E60 = 11;
    func_00458270(hero->f1970, &hero->fA0.q, hero->fB0.f[2], 0.0f, hero->f634);
    hero->f1AFC = 1.15f;
    if (hero->f266D != 0) {
        hero->f1A58 = hero->f18D0;
        hero->f1A5C = hero->f1900;
    } else {
        hero->f1A58 = hero->f20;
        hero->f1A5C = hero->f60;
    }
    if (is_online_game == 1 || D_00171DB8.fA8[hero->f2F10] == 0) {
        hero->f1A50 |= 1;
    }
    hero->f1A9C = hero->f2F10;
    hero->f1AA8 = hero->f2F10;
    hero->f1AA0 = hero;
    hero->f1A54 = aim_search_update;
    if (D_00171DB8.fA8[hero->f2F10] == 1) {
        if (current_level == 1) {
            hero->f1A30 = vu0_set_x(hero->f1A30, vu0_const_x(0xC0C00000));
            hero->f1A94 = 6.0f;
        } else {
            hero->f1A30 = vu0_set_x(hero->f1A30, vu0_const_x(0xC0C00000));
            hero->f1A94 = 6.0f;
        }
        hero->f1A30 = vu0_set_z(hero->f1A30, vu0_const_x(0));
        hero->f1A50 &= ~1;
    }
    hero->f2E84 = -1;
    if (D_0021EEA8 != 0) {
        hero->fD0 = *(vu0_q *)overlay_camera_focus;
    }
    func_00528248(hero);
    hero->f2FC0 = 1.0f;
    func_005283E0(hero);
    func_00528508(hero);
    hero->f2E2C = 1;
    hero->f2D78[0].kind = 1;
    hero->f2D78[0].f4 = 10.0f;
    hero->f2D78[0].f8 = 5.5f;
    hero->f2D78[1].kind = 2;
    hero->f2D78[1].f4 = 10.0f;
    hero->f2D78[1].f8 = 5.5f;
    hero->f2D78[2].kind = 4;
    hero->f2D78[2].f4 = 8.0f;
    hero->f2D78[2].f8 = 5.0f;
    hero->f2D78[3].kind = 0x67;
    hero->f2D78[3].f4 = 8.0f;
    hero->f2D78[3].f8 = 5.0f;
    hero->f2F70 = hero->fA0.q;
    hero->f2F80 = hero->fB0.q;
}
