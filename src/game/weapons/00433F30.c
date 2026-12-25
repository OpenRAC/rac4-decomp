/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} MobyClass;

typedef struct {
    vu0_q x0;
    u8 pad10[0x14 - 0x10];
    s16 x14;
    u8 x16;
    u8 x17;
    f32 x18;
    f32 x1C;
    s16 x20;
    u8 x22;
    s8 x23;
    s32 x24;
    s32 x28;
    s16 x2C;
    u8 pad2E[2];
    s16 x30;
    u8 x32;
    u8 x33;
    f32 x34;
    f32 x38;
    f32 x3C;
    Moby *x40;
    u8 pad44[0x4C - 0x44];
    s32 x4C;
    u8 pad50[0x60 - 0x50];
    vu0_q x60;
    f32 x70;
    f32 x74;
    f32 x78;
    f32 x7C;
} Pvar;

struct Moby {
    u8 pad0[0x10];
    vu0_q x10;
    u8 x20;
    u8 pad21[0x23 - 0x21];
    u8 x23;
    MobyClass *x24;
    u8 pad28[0x2C - 0x28];
    u8 x2C;
    u8 pad2D[0x34 - 0x2D];
    u16 x34;
    u8 pad36[0x70 - 0x36];
    f32 x70;
    u8 pad74[0x98 - 0x74];
    s32 x98;
    u8 pad9C[0xAC - 0x9C];
    Pvar *xAC;
    u8 padB0[0xB8 - 0xB0];
    Moby *xB8;
    s16 xBC;
    u8 xBE;
    u8 padBF;
    vu0_q xC0[3];
};

typedef struct {
    s32 pad0;
    s32 x4;
} HeroSub;

struct Hero {
    u8 pad0[0x40];
    vu0_q x40;
    u8 pad50[0xA0 - 0x50];
    vu0_q xA0;
    u8 padB0[0x25CC - 0xB0];
    s32 x25CC;
    u8 pad25D0[0x26E4 - 0x25D0];
    s32 x26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *x2EF0;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 x2F14;
    u8 pad2F18[0x2F28 - 0x2F18];
    HeroSub *x2F28;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q xA0;
    u8 padB0[0x2F14 - 0xB0];
    s32 x2F14;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

typedef struct {
    u8 pad0[0x10];
    u8 x10;
    u8 pad11[0x1C - 0x11];
    Moby *x1C;
} Snd;

typedef struct {
    void (*x0)(s32);
    u8 pad4[0x24 - 4];
    void (*x24)(void);
} Hook;

typedef struct {
    f32 x0;
    u8 pad4[0x14 - 4];
    f32 x14;
} Target;

typedef struct {
    u8 pad0[0x46];
    u8 x46;
} TargetClass;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[3];
    TargetClass *x24;
    u8 pad28[0x34 - 0x28];
    u16 x34;
} ListMoby;

extern s32 is_online_game;
extern Hero *D_0021EDB8;
extern s32 *hero_count_ptr;
extern Player local_heroes[];
extern Moby *found_mobys[];
extern Moby *D_00239758[];
extern vu0_q D_00239760;
extern s32 D_0022121C[1];

extern Hero *hero_get_by_index(s32);
extern void func_00433638(f32 *, f32);
extern f32 angle_add(f32, f32);
extern void func_00433DD0(Moby *);
extern s32 func_004EA370(vu0_q *, vu0_q *, Pvar *, s32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void func_004333C0(Moby *);
extern s32 func_00433318(Pvar *);
extern void func_00433530(Moby *);
extern s32 timer_tick_short(s16 *);
extern void moby_set_state(Moby *, s32, s32);
extern void func_00433690(Moby *);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern void callback_list_append(void *, void (*)(void), Moby *);
extern void func_004363D0(void);
extern void func_004358E8(void);
extern void func_00435DB0(void);
extern void func_00436590(Moby *, vu0_q, vu0_q);
extern s32 func_00433768(Moby *);
extern void func_00461240(s32);
extern Snd *sound_from_handle(s16);
extern void sound_stop_handle(s16);
extern s32 func_004369F0(Moby *, s32);
extern void func_004EA790(Moby *);
extern void moby_delete(Moby *);
extern s32 func_004369B0(s32);
extern void player_moby_list_add(Moby *, s32);
extern s16 sound_play_moby(s32, s32, Moby *);
extern void func_004331B0(Moby *, s32);
extern s32 func_00443A38(vu0_q *, s32, Moby *, s32, f32);
extern Target *func_00476690(Moby *);
extern s32 func_004EA658(Moby *, Moby *);
extern void func_004337B0(Moby *, f32);
extern void func_004EA5F0(Moby *, Moby *, s32);
extern f32 func_00548478(s32, s32, s32, s32);
extern s16 func_0054A7E0(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void func_00436AD8(Moby *, vu0_q, vu0_q, f32, s32, s32);
extern void func_004339C0(Moby *);
extern s32 func_004332B0(u8);
extern void func_004EA168(vu0_q *, vu0_q *, f32);
extern void func_004700B0(Moby *, s32, s32, s32);
extern s32 sound_is_playing_on_moby(Moby *, s16);
extern void func_004EA6D0(Moby *);
extern s8 lerp_int(s32, s32, f32);
extern void moby_update_bounds(Moby *);

static __inline__ s32 entered(Moby *m) {
    if ((m->xBE ^ 1) & 1) {
        m->xBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 out_of_bounds(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f
        || vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

typedef struct {
    u8 f;
} Flag;

static __inline__ s32 active(HeroSub *p) {
    return p->x4 != 0;
}

static __inline__ u8 has_vehicle(Hero *p) {
    Flag r;

    r.f = 0;
    if (p != 0 && p->x25CC != 0x9B) {
        if (p->x2F28 != 0) {
            r.f = active(p->x2F28);
        }
    }
    return r.f;
}

static __inline__ Moby *vehicle(Hero *p) {
    if (has_vehicle(p)) {
        return p->x2EF0;
    }
    return 0;
}

/* Scales the vector to a length; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    return vu0_resize_at(&v, length);
}

/* Squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q product = vu0_square(vu0_sub_xyz(a, b));
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[1]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ s32 within(vu0_q a, vu0_q b, f32 limit) {
    s32 r = 1;
    if (!(distance2(a, b) < limit)) {
        r = 0;
    }
    return (u8)r;
}

/* Frees the moby's sound handle and slot when it is destroyed. */
static __inline__ void release(Moby *moby, Pvar *q) {
    Snd *snd;
    if (q->x24 != -1) {
        func_00461240(q->x24);
    }
    q->x24 = -1;
    snd = sound_from_handle(q->x20);
    if (snd != 0 && moby == snd->x1C && snd->x10 != 0) {
        sound_stop_handle(q->x20);
        q->x20 = -1;
    }
    func_004369F0(moby, q->x16);
}

static __inline__ void destroy(Moby *moby, Pvar *q) {
    release(moby, q);
    if (q->x17 >= 9) {
        func_004EA790(moby);
    }
    moby_delete(moby);
}

/* Updates a deployed homing device: flies it, idles it, arms it and fires at a target, then removes it. */
void func_00433F30(Moby *moby) {
    Pvar *pvars = moby->xAC;
    Hero *hero = hero_get_by_index(pvars->x16);
    vu0_q start_pos = moby->x10;
    f32 full_height;
    f32 full_width;
    f32 scale;
    vu0_q *mtx;
    f32 size;

    if (pvars->x17 >= 0x62) {
        pvars->x2C = 1;
    }
    func_00433638(&pvars->x70, 0.01f);
    func_00433638(&pvars->x7C, 0.006f);
    func_00433638(&pvars->x78, 0.005f);
    func_00433638(&pvars->x74, 0.015f);
    pvars->x34 = angle_add(pvars->x34, 0.0f);
    pvars->x38 = angle_add(pvars->x38, pvars->x3C);
    if (pvars->x17 >= 9 && moby->x20 != 0) {
        func_00433DD0(moby);
    }
    full_height = 1.6f;
    if (is_online_game == 1) {
        full_height = 1.2f;
    }
    full_width = 3.5f;
    if (is_online_game == 1) {
        full_width = 2.2f;
    }
    switch (moby->x20) {
    case 0: {
        vu0_q aim;
        vu0_q p0, p1, p2, p3, p4, p5;
        s32 hit;

        if (entered(moby)) {
            pvars->x14 = 0x14;
        }
        aim = vu0_resize_copy(pvars->x60, 0.2f);
        aim = vu0_add_xyz(aim, moby->x10);
        pvars->x22 = func_004EA370(&pvars->x60, &aim, pvars, pvars->x22 != 0, (1.0f / 300.0f));
        moby->x10 = vu0_add_xyz(moby->x10, pvars->x0);
        if (out_of_bounds(moby->x10)) {
            destroy(moby, pvars);
            return;
        }
        {
            u32 where = (u32)moby->xC0;

            mtx = (vu0_q *)where;
        }
        {
            vu0_q pos = moby->x10;
            vu0_q half = vu0_const_x(0x3F000000);
            vu0_q step;

            p0 = vu0_sub_xyz(pos, vu0_scale_xyz(mtx[2], half));
            step = vu0_scale_xyz(pvars->x0, vu0_const_x(0x40400000));
            p1 = vu0_sub_xyz(vu0_add_xyz(pos, step), vu0_scale_xyz(mtx[2], half));
            p2 = vu0_sub_xyz(vu0_add_xyz(pos, mtx[1]), vu0_scale_xyz(mtx[2], half));
            p3 = vu0_sub_xyz(vu0_add_xyz(vu0_add_xyz(pos, mtx[1]), step), vu0_scale_xyz(mtx[2], half));
            p4 = vu0_sub_xyz(vu0_sub_xyz(pos, mtx[1]), vu0_scale_xyz(mtx[2], half));
            p5 = vu0_sub_xyz(vu0_add_xyz(vu0_sub_xyz(pos, mtx[1]), step), vu0_scale_xyz(mtx[2], half));
        }
        hit = 0;
        if (coll_test_line(&p0, &p1, 0x82, 0, 0) != 0
            || coll_test_line(&p2, &p3, 0x82, 0, 0) != 0
            || coll_test_line(&p4, &p5, 0x82, 0, 0) != 0) {
            hit = 2;
        }
        func_004333C0(moby);
        if (func_00433318(pvars) == 0) {
            func_00433530(moby);
        }
        if (hit == 0) {
            Moby *ride = vehicle(hero);
            s32 restore = 0;
            Hook *hook;

            if (ride != 0 && ride->x98 != 0) {
                ride->x98 = 0;
                restore = 1;
            }
            hook = class_vtable_get(0x260A, 0, 4);
            if (hook != 0) {
                hook->x0(0);
            }
            if (coll_test_line(&start_pos, &moby->x10, 0x1000, moby->xB8, 0) != 0) {
                Moby *h = D_00239758[0];
                if (h != 0 && h->x20 != 0xFE && h->x20 != 0xFD) {
                    if (h->xBC != 0x253A && h->xBC != 0x2554 && h->xBC != 0x2555 && h->xBC != 0x2556) {
                        if (h->xBC != 0x2557) {
                            hit = 1;
                        }
                    }
                } else {
                    hit = 2;
                }
            }
            if (hook != 0) {
                hook->x0(1);
            }
            if (restore) {
                ride->x98 = ride->x24->x10;
            }
        }
        if (timer_tick_short(&pvars->x14) != 0 || hit != 0) {
            vu0_q n;
            vu0_q side, wide;
            vu0_q top;
            vu0_q move;
            vu0_q up;
            vu0_q *m;

            move = vu0_resize_copy(pvars->x60, 0.1f);
            moby->x10 = vu0_add_xyz(moby->x10, move);
            moby_set_state(moby, 1, -1);
            {
                vu0_q way = pvars->x60;

                vu0_normalize(&way);
                n = way;
            }
            {
                s32 acc;
                vu0_q ahead;
                f32 length = vu0_load_f(&pvars->x18);

                /* FAKEMATCH: no instruction; it takes the second place beside the lqc2 of moby->xC0[0] in sched2's first cycle, so the lwc1 of
                 * the length goes behind the lq of n. */
                __asm__("" : "=l"(acc));
                ahead = vu0_from_quad(n);
                side = vu0_cross_on_acc(moby->xC0[0], ahead, moby->xC0[0], acc);
                top = vu0_cross_on_acc(ahead, side, ahead, acc);
                side = vu0_resize_self_acc(side, length, &acc);
                /* FAKEMATCH: no instruction; the reload's plain qmfc2 of side shares the VU0 unit with the vmove, so sched2 issues the mfc1
                 * first. One line, because a line label in front of the vrsqrt costs a second nop. */
                __asm__("" : "=r"(wide) : "0"(side)); up = vu0_resize_at_line(&n, vu0_load_f(&pvars->x1C), &acc);
            }
            m = moby->xC0;
            m[0] = top;
            m[2] = up;
            m[1] = wide;
        }
        func_00433690(moby);
        if (func_0047BDC0(vu0_set_w(moby->x10, vu0_w_const(0x40C0)), 96.0f, 0) >= 0) {
            callback_list_append(D_0022121C, func_004363D0, moby);
            func_00436590(moby, moby->x10, start_pos);
        }
        break;
    }
    case 1:
        if (entered(moby)) {
            pvars->x14 = 0;
        }
        if (func_004369B0(pvars->x16) == 0) {
            player_moby_list_add(moby, pvars->x16);
        }
        pvars->x4C = 0;
        pvars->x34 = 0.0f;
        pvars->x38 = 0.0f;
        pvars->x40 = 0;
        pvars->x23 = 0x14;
        sound_play_moby(1, 0, moby);
        moby_set_state(moby, 2, -1);
        break;
    case 2: {
        vu0_q move;

        if (out_of_bounds(moby->x10)) {
            release(moby, pvars);
            moby_delete(moby);
            return;
        }
        func_00433690(moby);
        func_004333C0(moby);
        if (full_width <= pvars->x18 && full_height <= pvars->x1C) {
            moby_set_state(moby, 7, -1);
        }
        move = vu0_resize_copy(pvars->x60, 0.01f);
        moby->x10 = vu0_add_xyz(moby->x10, move);
        if (func_00433768(moby) != 0) {
            callback_list_append(D_0022121C, func_004358E8, moby);
            func_00436590(moby, moby->x10, start_pos);
        }
        break;
    }
    case 4: {
        f32 t;
        s32 first = entered(moby);

        if (first) {
            pvars->x28++;
            pvars->x30 = 0x28;
            sound_play_moby(2, 0, moby);
            func_004331B0(moby, 1);
            if (pvars->x17 >= 9) {
                s32 i;
                s32 count = func_00443A38(&moby->x10, 1, D_0021EDB8->x2EF0, 0, 16.0f);
                for (i = 0; i < count; i++) {
                    Moby *m = found_mobys[i];
                    Target *tg = func_00476690(m);

                    if (m != vehicle(hero) && m != 0 && m->x20 != 0xFE && m->x20 != 0xFD && m->x24 != 0
                        && ((TargetClass *)m->x24)->x46 == 5 && (m->x34 & 0x1000)
                        && func_004EA658(moby, m) != 0 && tg != 0 && tg->x0 > 0.0f && !(m->x34 & 2)) {
                        pvars->x40 = m;
                    }
                }
            }
            if (is_online_game == 0) {
                Hook *hook = class_vtable_get(0x2682, 0, 0x28);
                if (hook != 0 && hook->x24 != 0) {
                    hook->x24();
                }
            }
        }
        t = (f32)pvars->x30 / 40.0f;
        if (timer_tick_short(&pvars->x30) != 0) {
            moby->x20 = 3;
            pvars->x30 = 0x28;
            if (pvars->x17 >= 9 && pvars->x40 != 0 && pvars->x40->x20 != 0xFE && pvars->x40->x20 != 0xFD) {
                Target *tg = func_00476690(pvars->x40);
                if (tg != 0 && tg->x0 > 0.0f && !(pvars->x40->x34 & 2)) {
                    vu0_q dir;
                    vu0_q way;
                    f32 range;

                    dir = pvars->x40->x10;
                    dir = vu0_add_xyz(dir, vu0_scale_xyz(hero->x40, vu0_load_x(tg->x14)));
                    sound_play_moby(5, 0, moby);
                    way = vu0_sub_xyz(dir, moby->x10);
                    dir = way;
                    dir = resized(dir, 1.25f);
                    func_004EA5F0(moby, pvars->x40, 0x23);
                    range = func_00548478(hero->x26E4, 8, 0, 1);
                    func_00436AD8(moby, moby->x10, dir, range, func_0054A7E0(hero->x26E4, 8),
                                  alpha_mod_installed_count(hero->x26E4, 8, 4));
                    break;
                }
            }
            pvars->x40 = 0;
        } else if (pvars->x17 >= 9) {
            if (pvars->x40 != 0 && pvars->x40->x20 != 0xFE && pvars->x40->x20 != 0xFD && func_00433768(moby) != 0) {
                callback_list_append(D_0022121C, func_00435DB0, moby);
                func_004337B0(moby, t * 0.4f);
            }
        }
    }
    case 3:
    case 7: {
        Hero *r = hero_get_by_index(pvars->x16);
        s32 team;
        s32 i;
        s32 found;
        Player *player;
        vu0_q *m;
        vu0_q *pos;
        Hook *hook;
        vu0_q from;
        vu0_q to;

        if (r != 0) {
            team = r->x2F14;
        } else {
            team = pvars->x33;
        }
        found = 0;
        for (i = 0, player = &local_heroes[0]; i < *hero_count_ptr; i++, player = &local_heroes[i]) {
            if (player->x2F14 != team && distance2(player->xA0, moby->x10) < 25.0f) {
                found = 1;
                break;
            }
        }
        if (is_online_game != 1 || found != 0) {
            func_004339C0(moby);
        }
        if (moby->x20 == 7) {
            moby_set_state(moby, 3, -1);
            if (is_online_game == 1) {
                if (pvars->x17 != 0) {
                    pvars->x14 = 0x5DC;
                } else {
                    pvars->x14 = 0x384;
                }
            } else {
                pvars->x14 = (s32)((f32)func_004332B0(pvars->x17) * 60.0f);
            }
        }
        pos = &moby->x10;
        from = *pos;
        m = moby->xC0;
        to = vu0_sub_xyz(from, vu0_scale_xyz(m[2], vu0_float_x(full_height)));
        hook = class_vtable_get(0x260A, 0, 4);
        if (hook != 0) {
            hook->x0(0);
        }
        if (coll_test_line(&from, &to, 0, 0, 0) == 0) {
            func_004EA168(pos, &pvars->x0, (1.0f / 180.0f));
            pvars->x0 = vu0_resize_copy(pvars->x0, 0.116666675f);
            moby->x10 = vu0_add_xyz(moby->x10, pvars->x0);
        } else if ((is_online_game != 1 || coll_test_line(&from, &to, 0x2002, 0, 0) != 0) && pvars->x32 == 0
                   && within(D_00239760, moby->x10, full_height * full_height * 0.85f)) {
            moby->x10 = vu0_add_xyz(moby->x10, vu0_scale_xyz(m[2], vu0_const_x(0x3C888889)));
        } else {
            pvars->x32 = 1;
        }
        if (hook != 0) {
            hook->x0(1);
        }
        if (pvars->x14 < 0xB4) {
            if (pvars->x23 > 0) {
                func_004700B0(moby, 0xFF, 0, 0);
            } else {
                func_004700B0(moby, 0, 0, 0);
            }
            if (pvars->x23 == 0x14) {
                sound_play_moby(3, 0, moby);
            }
            if (--pvars->x23 < -0x13) {
                pvars->x23 = 0x14;
            }
        }
        if (timer_tick_short(&pvars->x14) != 0) {
            moby_set_state(moby, 5, -1);
        }
        func_004333C0(moby);
        if (sound_is_playing_on_moby(moby, pvars->x20) == 0) {
            pvars->x20 = sound_play_moby(0, 4, moby);
        }
        if (func_00433768(moby) != 0) {
            callback_list_append(D_0022121C, func_004358E8, moby);
        }
        if (pvars->x17 >= 9) {
            func_004EA6D0(moby);
        }
        break;
    }
    case 5: {
        f32 t;

        if (entered(moby)) {
            pvars->x14 = 0x14;
        }
        t = (f32)pvars->x14 / 20.0f;
        if (timer_tick_short(&pvars->x14) != 0) {
            destroy(moby, pvars);
            return;
        }
        if (func_00433768(moby) != 0) {
            moby->x23 = lerp_int(0, 0x32, t);
            callback_list_append(D_0022121C, func_004358E8, moby);
        }
        break;
    }
    }
    size = pvars->x18;
    scale = moby->x70;
    moby->x2C = 0xFF;
    moby->x70 = size * scale;
    moby->x98 = moby->x24->x10;
    moby_update_bounds(moby);
    moby->x70 = scale;
    moby->x98 = 0;
}
