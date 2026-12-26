/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} MobyClass;

typedef struct {
    vu0_q velocity;
    u8 pad10[0x14 - 0x10];
    s16 state_timer;
    u8 owner_index;
    u8 phase;
    f32 width;
    f32 height;
    s16 sound_handle;
    u8 x22;
    s8 x23;
    s32 light_handle;
    s32 x28;
    s16 x2C;
    u8 pad2E[2];
    s16 x30;
    u8 x32;
    u8 x33;
    f32 x34;
    f32 x38;
    f32 x3C;
    Moby *target;
    u8 pad44[0x4C - 0x44];
    s32 x4C;
    u8 pad50[0x60 - 0x50];
    vu0_q x60;
    f32 x70;
    f32 x74;
    f32 x78;
    f32 x7C;
} HomingDeviceVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x23 - 0x21];
    u8 alpha;
    MobyClass *class_data;
    u8 pad28[0x2C - 0x28];
    u8 hit_slot;
    u8 pad2D[0x34 - 0x2D];
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    HomingDeviceVars *pvars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 class_id;
    u8 xBE;
    u8 padBF;
    vu0_q basis[3];
};

typedef struct {
    s32 pad0;
    s32 x4;
} HeroSub;

struct Hero {
    u8 pad0[0x40];
    vu0_q x40;
    u8 pad50[0xA0 - 0x50];
    vu0_q position;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
    u8 pad25D0[0x26E4 - 0x25D0];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 team;
    u8 pad2F18[0x2F28 - 0x2F18];
    HeroSub *net_player;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2F14 - 0xB0];
    s32 team;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

typedef struct {
    u8 pad0[0x10];
    u8 x10;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} SoundInstance;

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
extern Hero *D_0021EE38;
extern s32 *hero_count_ptr;
extern Player local_heroes[];
extern Moby *found_mobys[];
extern Moby *coll_hit_moby[];
extern vu0_q coll_hit_point;
extern s32 D_0022131C[1];

extern Hero *hero_get_by_index(s32);
extern void homing_device_advance_phase(f32 *, f32);
extern f32 angle_add_pal(f32, f32);
extern void homing_device_spawn_smoke(Moby *);
extern s32 gravity_apply_magnetic_surface(vu0_q *, vu0_q *, HomingDeviceVars *, s32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void homing_device_grow(Moby *);
extern s32 homing_device_is_full_size(HomingDeviceVars *);
extern void homing_device_settle_to_surface(Moby *);
extern s32 timer_tick_short(s16 *);
extern void func_00474368(Moby *, s32, s32);
extern void homing_device_update_light(Moby *);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern void callback_list_append_pal(void *, void (*)(void), Moby *);
extern void homing_device_draw_glow(void);
extern void shield_draw(void);
extern void homing_device_draw_sheets(void);
extern void homing_device_emit_shot_sparks(Moby *, vu0_q, vu0_q);
extern s32 homing_device_is_visible(Moby *);
extern void point_light_remove(s32);
extern SoundInstance *sound_from_handle(s16);
extern void sound_stop_handle(s16);
extern s32 player_moby_list_remove(Moby *, s32);
extern void target_claims_release(Moby *);
extern void moby_delete_pal(Moby *);
extern s32 player_moby_list_full(s32);
extern void player_moby_list_add(Moby *, s32);
extern s16 sound_play_moby_pal(s32, s32, Moby *);
extern void homing_device_add_experience(Moby *, s32);
extern s32 coll_sphere_mobys(vu0_q *, s32, Moby *, s32, f32);
extern Target *moby_get_damage_vars_pal(Moby *);
extern s32 target_claim_is_free(Moby *, Moby *);
extern void homing_device_spawn_sparks(Moby *, f32);
extern void target_claim(Moby *, Moby *, s32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern s16 weapon_get_omega_mod(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void homing_device_fire_shot(Moby *, vu0_q, vu0_q, f32, s32, s32);
extern void homing_device_damage_nearby(Moby *);
extern s32 homing_device_get_duration_seconds(u8);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern void target_claims_release_expired(Moby *);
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
    if (p != 0 && p->state != 0x9B) {
        if (p->net_player != 0) {
            r.f = active(p->net_player);
        }
    }
    return r.f;
}

static __inline__ Moby *vehicle(Hero *p) {
    if (has_vehicle(p)) {
        return p->moby;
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
static __inline__ void release(Moby *moby, HomingDeviceVars *q) {
    SoundInstance *snd;
    if (q->light_handle != -1) {
        point_light_remove(q->light_handle);
    }
    q->light_handle = -1;
    snd = sound_from_handle(q->sound_handle);
    if (snd != 0 && moby == snd->moby && snd->x10 != 0) {
        sound_stop_handle(q->sound_handle);
        q->sound_handle = -1;
    }
    player_moby_list_remove(moby, q->owner_index);
}

static __inline__ void destroy(Moby *moby, HomingDeviceVars *q) {
    release(moby, q);
    if (q->phase >= 9) {
        target_claims_release(moby);
    }
    moby_delete_pal(moby);
}

/* Updates a deployed homing device: flies it, idles it, arms it and fires at a target, then removes it. */
void homing_device_update(Moby *moby) {
    HomingDeviceVars *pvars = moby->pvars;
    Hero *hero = hero_get_by_index(pvars->owner_index);
    vu0_q start_pos = moby->position;
    f32 full_height;
    f32 full_width;
    f32 scale;
    vu0_q *mtx;
    f32 size;

    if (pvars->phase >= 0x62) {
        pvars->x2C = 1;
    }
    homing_device_advance_phase(&pvars->x70, 0.01f);
    homing_device_advance_phase(&pvars->x7C, 0.006f);
    homing_device_advance_phase(&pvars->x78, 0.005f);
    homing_device_advance_phase(&pvars->x74, 0.015f);
    pvars->x34 = angle_add_pal(pvars->x34, 0.0f);
    pvars->x38 = angle_add_pal(pvars->x38, pvars->x3C);
    if (pvars->phase >= 9 && moby->state != 0) {
        homing_device_spawn_smoke(moby);
    }
    full_height = 1.6f;
    if (is_online_game == 1) {
        full_height = 1.2f;
    }
    full_width = 3.5f;
    if (is_online_game == 1) {
        full_width = 2.2f;
    }
    switch (moby->state) {
    case 0: {
        vu0_q aim;
        vu0_q p0, p1, p2, p3, p4, p5;
        s32 hit;

        if (entered(moby)) {
            pvars->state_timer = 0x11;
        }
        aim = vu0_resize_copy(pvars->x60, 0.2f);
        aim = vu0_add_xyz(aim, moby->position);
        pvars->x22 = gravity_apply_magnetic_surface(&pvars->x60, &aim, pvars, pvars->x22 != 0, 0.0048f);
        moby->position = vu0_add_xyz(moby->position, pvars->velocity);
        if (out_of_bounds(moby->position)) {
            destroy(moby, pvars);
            return;
        }
        {
            u32 where = (u32)moby->basis;

            mtx = (vu0_q *)where;
        }
        {
            vu0_q pos = moby->position;
            vu0_q half = vu0_const_x(0x3F000000);
            vu0_q step;

            p0 = vu0_sub_xyz(pos, vu0_scale_xyz(mtx[2], half));
            step = vu0_scale_xyz(pvars->velocity, vu0_const_x(0x40400000));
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
        homing_device_grow(moby);
        if (homing_device_is_full_size(pvars) == 0) {
            homing_device_settle_to_surface(moby);
        }
        if (hit == 0) {
            Moby *ride = vehicle(hero);
            s32 restore = 0;
            Hook *hook;

            if (ride != 0 && ride->collision != 0) {
                ride->collision = 0;
                restore = 1;
            }
            hook = class_vtable_get_pal(0x260A, 0, 4);
            if (hook != 0) {
                hook->x0(0);
            }
            if (coll_test_line(&start_pos, &moby->position, 0x1000, moby->parent, 0) != 0) {
                Moby *h = coll_hit_moby[0];
                if (h != 0 && h->state != 0xFE && h->state != 0xFD) {
                    if (h->class_id != 0x253A && h->class_id != 0x2554 && h->class_id != 0x2555 && h->class_id != 0x2556) {
                        if (h->class_id != 0x2557) {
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
                ride->collision = ride->class_data->collision;
            }
        }
        if (timer_tick_short(&pvars->state_timer) != 0 || hit != 0) {
            vu0_q n;
            vu0_q side, wide;
            vu0_q top;
            vu0_q move;
            vu0_q up;
            vu0_q *m;

            move = vu0_resize_copy(pvars->x60, 0.1f);
            moby->position = vu0_add_xyz(moby->position, move);
            func_00474368(moby, 1, -1);
            {
                vu0_q way = pvars->x60;

                vu0_normalize(&way);
                n = way;
            }
            {
                s32 acc;
                vu0_q ahead;
                f32 length = vu0_load_f(&pvars->width);

                /* FAKEMATCH: no instruction; it takes the second place beside the lqc2 of moby->xC0[0] in sched2's first cycle, so the lwc1 of
                 * the length goes behind the lq of n. */
                __asm__("" : "=l"(acc));
                ahead = vu0_from_quad(n);
                side = vu0_cross_on_acc(moby->basis[0], ahead, moby->basis[0], acc);
                top = vu0_cross_on_acc(ahead, side, ahead, acc);
                side = vu0_resize_self_acc(side, length, &acc);
                /* FAKEMATCH: no instruction; the reload's plain qmfc2 of side shares the VU0 unit with the vmove, so sched2 issues the mfc1
                 * first. One line, because a line label in front of the vrsqrt costs a second nop. */
                __asm__("" : "=r"(wide) : "0"(side)); up = vu0_resize_at_line(&n, vu0_load_f(&pvars->height), &acc);
            }
            m = moby->basis;
            m[0] = top;
            m[2] = up;
            m[1] = wide;
        }
        homing_device_update_light(moby);
        if (camera_test_sphere(vu0_set_w(moby->position, vu0_w_const(0x40C0)), 96.0f, 0) >= 0) {
            callback_list_append_pal(D_0022131C, homing_device_draw_glow, moby);
            homing_device_emit_shot_sparks(moby, moby->position, start_pos);
        }
        break;
    }
    case 1:
        if (entered(moby)) {
            pvars->state_timer = 0;
        }
        if (player_moby_list_full(pvars->owner_index) == 0) {
            player_moby_list_add(moby, pvars->owner_index);
        }
        pvars->x4C = 0;
        pvars->x34 = 0.0f;
        pvars->x38 = 0.0f;
        pvars->target = 0;
        pvars->x23 = 0x11;
        sound_play_moby_pal(1, 0, moby);
        func_00474368(moby, 2, -1);
        break;
    case 2: {
        vu0_q move;

        if (out_of_bounds(moby->position)) {
            release(moby, pvars);
            moby_delete_pal(moby);
            return;
        }
        homing_device_update_light(moby);
        homing_device_grow(moby);
        if (full_width <= pvars->width && full_height <= pvars->height) {
            func_00474368(moby, 7, -1);
        }
        move = vu0_resize_copy(pvars->x60, 0.01f);
        moby->position = vu0_add_xyz(moby->position, move);
        if (homing_device_is_visible(moby) != 0) {
            callback_list_append_pal(D_0022131C, shield_draw, moby);
            homing_device_emit_shot_sparks(moby, moby->position, start_pos);
        }
        break;
    }
    case 4: {
        f32 t;
        s32 first = entered(moby);

        if (first) {
            pvars->x28++;
            pvars->x30 = 0x21;
            sound_play_moby_pal(2, 0, moby);
            homing_device_add_experience(moby, 1);
            if (pvars->phase >= 9) {
                s32 i;
                s32 count = coll_sphere_mobys(&moby->position, 1, D_0021EE38->moby, 0, 16.0f);
                for (i = 0; i < count; i++) {
                    Moby *m = found_mobys[i];
                    Target *tg = moby_get_damage_vars_pal(m);

                    if (m != vehicle(hero) && m != 0 && m->state != 0xFE && m->state != 0xFD && m->class_data != 0
                        && ((TargetClass *)m->class_data)->x46 == 5 && (m->mode_flags & 0x1000)
                        && target_claim_is_free(moby, m) != 0 && tg != 0 && tg->x0 > 0.0f && !(m->mode_flags & 2)) {
                        pvars->target = m;
                    }
                }
            }
            if (is_online_game == 0) {
                Hook *hook = class_vtable_get_pal(0x2682, 0, 0x28);
                if (hook != 0 && hook->x24 != 0) {
                    hook->x24();
                }
            }
        }
        t = (f32)pvars->x30 / 33.0f;
        if (timer_tick_short(&pvars->x30) != 0) {
            moby->state = 3;
            pvars->x30 = 0x21;
            if (pvars->phase >= 9 && pvars->target != 0 && pvars->target->state != 0xFE && pvars->target->state != 0xFD) {
                Target *tg = moby_get_damage_vars_pal(pvars->target);
                if (tg != 0 && tg->x0 > 0.0f && !(pvars->target->mode_flags & 2)) {
                    vu0_q dir;
                    vu0_q way;
                    f32 range;

                    dir = pvars->target->position;
                    dir = vu0_add_xyz(dir, vu0_scale_xyz(hero->x40, vu0_load_x(tg->x14)));
                    sound_play_moby_pal(5, 0, moby);
                    way = vu0_sub_xyz(dir, moby->position);
                    dir = way;
                    dir = resized(dir, 1.25f);
                    target_claim(moby, pvars->target, 0x23);
                    range = weapon_get_level_value(hero->inventory, 8, 0, 1);
                    homing_device_fire_shot(moby, moby->position, dir, range, weapon_get_omega_mod(hero->inventory, 8),
                                  alpha_mod_installed_count(hero->inventory, 8, 4));
                    break;
                }
            }
            pvars->target = 0;
        } else if (pvars->phase >= 9) {
            if (pvars->target != 0 && pvars->target->state != 0xFE && pvars->target->state != 0xFD && homing_device_is_visible(moby) != 0) {
                callback_list_append_pal(D_0022131C, homing_device_draw_sheets, moby);
                homing_device_spawn_sparks(moby, t * 0.4f);
            }
        }
    }
    case 3:
    case 7: {
        Hero *r = hero_get_by_index(pvars->owner_index);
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
            team = r->team;
        } else {
            team = pvars->x33;
        }
        found = 0;
        for (i = 0, player = &local_heroes[0]; i < *hero_count_ptr; i++, player = &local_heroes[i]) {
            if (player->team != team && distance2(player->position, moby->position) < 25.0f) {
                found = 1;
                break;
            }
        }
        if (is_online_game != 1 || found != 0) {
            homing_device_damage_nearby(moby);
        }
        if (moby->state == 7) {
            func_00474368(moby, 3, -1);
            if (is_online_game == 1) {
                if (pvars->phase != 0) {
                    pvars->state_timer = 0x4E2;
                } else {
                    pvars->state_timer = 0x2EE;
                }
            } else {
                pvars->state_timer = (s32)((f32)homing_device_get_duration_seconds(pvars->phase) * 50.0f);
            }
        }
        pos = &moby->position;
        from = *pos;
        m = moby->basis;
        to = vu0_sub_xyz(from, vu0_scale_xyz(m[2], vu0_float_x(full_height)));
        hook = class_vtable_get_pal(0x260A, 0, 4);
        if (hook != 0) {
            hook->x0(0);
        }
        if (coll_test_line(&from, &to, 0, 0, 0) == 0) {
            projectile_offset_down(pos, &pvars->velocity, 0.008f);
            pvars->velocity = vu0_resize_copy(pvars->velocity, 0.14000002f);
            moby->position = vu0_add_xyz(moby->position, pvars->velocity);
        } else if ((is_online_game != 1 || coll_test_line(&from, &to, 0x2002, 0, 0) != 0) && pvars->x32 == 0
                   && within(coll_hit_point, moby->position, full_height * full_height * 0.85f)) {
            moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(m[2], vu0_const_x(0x3CA3D70B)));
        } else {
            pvars->x32 = 1;
        }
        if (hook != 0) {
            hook->x0(1);
        }
        if (pvars->state_timer < 0x96) {
            if (pvars->x23 > 0) {
                moby_set_rgb_pal(moby, 0xFF, 0, 0);
            } else {
                moby_set_rgb_pal(moby, 0, 0, 0);
            }
            if (pvars->x23 == 0x11) {
                sound_play_moby_pal(3, 0, moby);
            }
            if (--pvars->x23 < -0x10) {
                pvars->x23 = 0x11;
            }
        }
        if (timer_tick_short(&pvars->state_timer) != 0) {
            func_00474368(moby, 5, -1);
        }
        homing_device_grow(moby);
        if (sound_is_playing_on_moby_pal(moby, pvars->sound_handle) == 0) {
            pvars->sound_handle = sound_play_moby_pal(0, 4, moby);
        }
        if (homing_device_is_visible(moby) != 0) {
            callback_list_append_pal(D_0022131C, shield_draw, moby);
        }
        if (pvars->phase >= 9) {
            target_claims_release_expired(moby);
        }
        break;
    }
    case 5: {
        f32 t;

        if (entered(moby)) {
            pvars->state_timer = 0x11;
        }
        t = (f32)pvars->state_timer / 17.0f;
        if (timer_tick_short(&pvars->state_timer) != 0) {
            destroy(moby, pvars);
            return;
        }
        if (homing_device_is_visible(moby) != 0) {
            moby->alpha = lerp_int(0, 0x32, t);
            callback_list_append_pal(D_0022131C, shield_draw, moby);
        }
        break;
    }
    }
    size = pvars->width;
    scale = moby->scale;
    moby->hit_slot = 0xFF;
    moby->scale = size * scale;
    moby->collision = moby->class_data->collision;
    moby_update_bounds(moby);
    moby->scale = scale;
    moby->collision = 0;
}
