/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby0041D370 Moby0041D370;
typedef struct Player0041D370 Player0041D370;

typedef struct {
    u8 pad0[0x3C];
    void (*m3C)(Player0041D370 *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*m4C)(Player0041D370 *);
} PlayerVt0041D370;

struct Player0041D370 {
    u8 pad0[0x14];
    PlayerVt0041D370 *vt;
    u8 pad18[0x8];
    vu0_q fwd;
    u8 pad30[0x70];
    vu0_q pos;
    u8 padB0[0x540 - 0xB0];
    u8 pad540[0x80];
    vu0_q aimDir;
    u8 pad5D0[0x5F0 - 0x5D0];
    Moby0041D370 *f5F0;
    u8 pad5F4[0x1848 - 0x5F4];
    Moby0041D370 *f1848;
    u8 pad184C[0x19FC - 0x184C];
    Moby0041D370 *f19FC;
    u8 pad1A00[0x20];
    f32 f1A20;
    u8 pad1A24[0x1AE0 - 0x1A24];
    s32 f1AE0;
    u8 pad1AE4[0x1B08 - 0x1AE4];
    f32 f1B08;
    s32 f1B0C;
    u8 pad1B10[0x25CC - 0x1B10];
    s32 f25CC;
    u8 pad25D0[0x8A];
    u8 f265A;
    u8 pad265B[5];
    u8 f2660;
    u8 pad2661[0xC];
    u8 f266D;
    u8 pad266E[0x76];
    void *f26E4;
    u8 pad26E8[0x738];
    f32 f2E20;
    u8 pad2E24[0xCC];
    Moby0041D370 *f2EF0;
    u8 pad2EF4[8];
    vu0_q *f2EFC;
    void *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
};

typedef struct {
    u8 pad0[0x10];
    f32 reload_timer;
    u8 pad14[0x20 - 0x14];
    Moby0041D370 *target;
    s32 lose_delay;
    f32 f28;
    s16 light;
    s16 flash_frames;
    Moby0041D370 *prevTarget;
    s32 lock_delay;
    s32 f38;
    s32 rumble;
    Player0041D370 *hero;
    f32 lock_amount;
    s32 f48;
    s32 upgrade_tier;
} Vars0041D370;

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Class0041D370;

struct Moby0041D370 {
    u8 pad0[0x10];
    vu0_q pos;
    u8 f20;
    u8 pad21[3];
    Class0041D370 *cls;
    u8 pad28[9];
    u8 f31;
    s16 f32;
    u8 pad34[0x48 - 0x34];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 f54;
    u8 f55;
    u8 pad56[0xAC - 0x56];
    Vars0041D370 *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 oclass;
    u8 padBE[2];
    vu0_q rowX;
    vu0_q rowY;
    vu0_q rowZ;
};

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} Weapon0041D370;

typedef struct {
    u8 pad0[0x50];
    Weapon0041D370 *weapon;
    u8 pad54[0x470 - 0x54];
} Slot0041D370;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[0x40 - 0x29];
    f32 dir[4];
} Shot0041D370;

typedef struct { vu0_q q; } Quad0041D370;

typedef struct {
    vu0_q color;
    vu0_q pos;
} Light0041D370;

typedef struct {
    u8 pad0[0x210];
    u16 shots[8][9];
} Stats0041D370;

extern s32 D_0021EE54;
typedef struct { u8 f0, f1, f2, f3, f4, f5, f6, f7; } Flags0041D370;
extern Flags0041D370 D_L01_002206F0;
extern Flags0041D370 D_L01_002206F8;
extern Slot0041D370 cameras[];
extern Stats0041D370 D_00354630;
extern Moby0041D370 *sphere_hit_mobys[];
extern u8 D_L01_003A53D8[];
extern Light0041D370 D_0023F980[];

extern void hero_find_moby_owner(Moby0041D370 *, Player0041D370 **);
extern void func_00474368(Moby0041D370 *, s32, s32);
extern s32 func_005492C0(void *, s32);
extern void func_L01_0041D6B0(Moby0041D370 *);
extern s32 func_00453DB8(f32 *);
extern s32 func_00523B98(Player0041D370 *, s32, s32, s32);
extern s32 func_L00_006CF328(Player0041D370 *, s32);
extern void func_00474260(Moby0041D370 *, s32, s32, s32, f32);
extern void func_0054C408(Player0041D370 *);
extern s32 alpha_mod_installed_count(void *, s32, s32);
extern u32 hud_pulse_color(f32 *, s32 *, s32, f32);
extern void func_L01_0053C428(s32, void *, u32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_L01_005DC118(s32);
extern Moby0041D370 *func_L01_00693958(Player0041D370 *, vu0_q *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);
extern Moby0041D370 *func_L01_00693BB0(Player0041D370 *, vu0_q *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);
extern f32 *func_00476F70(Moby0041D370 *);
extern s32 func_00526388(Player0041D370 *);
extern s32 func_00453CE8(s32 *);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_00523BD8(Player0041D370 *, s32, s32, Shot0041D370 *);
extern void func_00474148(Moby0041D370 *, s32, s32, f32);
extern s32 func_00547E88(s32);
extern s32 func_0054BD48(void *, s32);
extern s32 func_0054B6F8(s32, s32);
extern void omega_mod_unlock(void *, s32, s32, s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby0041D370 *, s32, f32);
extern s32 func_00478000(Moby0041D370 *);
extern s32 func_004E2EF0(s32, s32, Moby0041D370 *);
extern s32 func_L01_0041D950(Moby0041D370 *);
extern void func_L01_0041F1E8(Moby0041D370 *, Shot0041D370 *, s32);
extern void func_005176C8(Player0041D370 *, s32);
extern s32 func_00439330(void *, void *);
extern f32 func_00549AE8__pal(s32);
extern void func_00439550(s32, void *);
extern void func_0046D258(Moby0041D370 *, s32, vu0_q *);
extern s32 point_light_add(vu0_q *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(s16 *);
extern void func_00461A80(s32);

static __inline__ f32 vec_dist(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(*a, *b)), vu0_ones(), &saved[0]);
    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ vu0_q sub_from(vu0_q b, vu0_q a) {
    return vu0_sub_xyz(a, b);
}

static __inline__ f32 vec_dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);
    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ s32 held_kind(Slot0041D370 *slots, Player0041D370 *hero) {
    s32 id = hero->vt->m4C(hero);
    return slots[id].weapon->f86;
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

#define CAN_DRAW(hero)                                                                                       \
    ((hero)->f2E20 > 0.0f && (hero)->f25CC != 0x17 && (hero)->f25CC != 0x18 && (hero)->f25CC != 0x19 &&       \
     (hero)->f25CC != 0x1A && held_kind(D_00230380, hero) != 0x17 && held_kind(D_00230380, hero) != 0x13 &&             \
     held_kind(D_00230380, hero) != 0x14 && ((hero)->f266D == 0 || func_L01_005DC118((hero)->vt->m4C(hero)) == 0))

static __inline__ void draw_reticle(Player0041D370 *hero, Moby0041D370 *moby, u32 colour, vu0_q *pos, s32 kind, f32 size, f32 lock) {
    if (hero->f266D != 0) {
        func_L01_0053C428(hero->vt->m4C(hero), moby, colour, size, pos, kind, -1, 4, lock, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

static __inline__ void set_radius(Vars0041D370 *vars, Moby0041D370 *target) {
    f32 *record = func_00476F70(target);
    if (record == 0) {
        vars->f28 = 0.1f;
    } else {
        vars->f28 = record[5];
    }
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;
    vu0_normalize(&r);
    return r;
}

static __inline__ void axis_quat(vu0_q *quat, const vu0_q *axis, f32 angle) {
    vu0_q unit = unit_of(*axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

static __inline__ void rotate_about(vu0_q *out, vu0_q in, const vu0_q *axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

static __inline__ f32 mulk(f32 a, f32 k) {
    return a * k;
}

static __inline__ void set_light(s32 slot, const vu0_q *pos, f32 r, f32 g, f32 b) {
    Light0041D370 *light = &D_0023F980[slot];
    light->pos = *pos;
    light->pos = vu0_set_w(light->pos, vu0_w_const(0x4100));
    light->color = vu0_set_xyz(light->color, vu0_join(vu0_quad_floats(r, g), vu0_z_and_zero(b)));
}

/* Per-frame update of the held homing rocket launcher. */
void rocket_launcher_update(Moby0041D370 *moby) {
    Vars0041D370 *vars;
    Player0041D370 *hero;
    Moby0041D370 *target;
    f32 lock;
    f32 dist;
    f32 fraction;
    s32 lock_mod_count;
    s32 n;
    s32 i;
    s32 event;
    u32 rate;


    /* Never used. On the disc the slots 0x0 to 0x1F, which the distances below use, lie under all the locals of the block. */
    { vu0_q unused[2]; }
    {
        Shot0041D370 shot;
        Quad0041D370 aimOrigin;
        Quad0041D370 aimDir;
        Quad0041D370 reticle;
        Quad0041D370 muzzle;
        vu0_q lightPos;

        vars = moby->pvars;
        if (moby->f20 == 0) {
            hero_find_moby_owner(moby, &vars->hero);
            func_00474368(moby, 1, -1);
            vars->light = -1;
            vars->lock_delay = 4;
            vars->rumble = -1;
            vars->flash_frames = 0;
            vars->target = 0;
            vars->prevTarget = 0;
            vars->f38 = 0;
        }
        hero = vars->hero;
        if (hero == 0) {
            return;
        }
        {
            s32 weapon_level = func_005492C0(hero->f26E4, 4);
            if (weapon_level >= 0x62) {
                vars->upgrade_tier = 2;
            } else if (weapon_level >= 9) {
                vars->upgrade_tier = 1;
            }
        }
        func_L01_0041D6B0(moby);
        func_00453DB8(&vars->reload_timer);
        if (hero->f25CC == 1) {
            hero->vt->m3C(hero, 0x1D, 0, 0, 1);
        }
        if (D_L01_002206F0.f2 != 0 && hero != 0 && hero->f266D == 0 && func_00523B98(hero, 0, 1, 0) == 0 && func_L00_006CF328(hero, 0) == 0) {
            D_L01_002206F8.f3 = 1;
            return;
        }
        if (moby->f55 & 2) {
            if (moby->f54 != 1) {
                func_00474260(moby, 1, 2, 0, 0.0f);
            } else if (D_0021EE54 == 1) {
                moby->f48 = 0;
            }
        }
        if (hero->f5F0 != 0) {
            hero->f1848 = hero->f5F0;
        }
        if (hero->f266D == 0) {
            func_0054C408(hero);
        }
        target = 0;
        if (hero == 0 || hero->f26E4 == 0) {
            lock_mod_count = 0;
        } else {
            lock_mod_count = alpha_mod_installed_count(hero->f26E4, 4, 3);
        }
        vars->lock_amount = 0.0f;
        if (hero->f1AE0 != 0) {
            if (hero->f266D != 0) {
                if (vars->f38 == 0) {
                    vars->target = 0;
                    vars->lock_delay = 4;
                }
                vars->f38 = 1;
                if (hero->f2660 != 0) {
                    aimDir.q = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
                } else {
                    aimDir.q = hero->aimDir;
                }
                aimOrigin.q = (vu0_scale_xyz(hero->f2EF0->rowZ, vu0_const_x(0x3F400000)));
                aimOrigin.q = (vu0_add_xyz(hero->pos, aimOrigin.q));
                fraction = 0.85f - (f32)lock_mod_count * 0.076500006f;
                lock = (hero->f1A20 - fraction) / (1.0f - fraction);
                lock = lock < 1.0f ? lock : 1.0f;
                lock = lock > 0.0f ? lock : 0.0f;
                if (D_0021EE54 != 1 && lock_mod_count == 0) {
                    lock = 0.0f;
                }
                vars->lock_amount = lock;
                if (CAN_DRAW(hero)) {
                    if (lock != 0.0f && hero->f19FC != 0 && vec_dist(&hero->pos, &hero->f19FC->pos) < 90.0f) {
                        s32 front;
                        target = hero->f19FC;
                        front = vec_dot(vu0_sub_xyz(target->pos, hero->pos), hero->fwd) >= 0.0f;
                        draw_reticle(hero, moby, hud_pulse_color(&hero->f1B08, &hero->f1B0C, front, 150.0f), 0, 0x27, 0.7f, 0.0f);
                    } else {
                        draw_reticle(hero, moby, hud_pulse_color(&hero->f1B08, &hero->f1B0C, 0, 150.0f), 0, 0x27, 0.7f, 0.0f);
                    }
                }
            }
        } else if (hero->f266D != 0) {
            vars->f38 = 0;
            if (hero->f2660 != 0) {
                aimDir.q = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
            } else {
                aimDir.q = hero->aimDir;
            }
            aimOrigin.q = (vu0_scale_xyz(hero->f2EF0->rowZ, vu0_const_x(0x3F400000)));
            aimOrigin.q = (vu0_add_xyz(hero->pos, aimOrigin.q));
            if (D_0021EE54 == 1) {
                target = func_L01_00693958(hero, &aimOrigin.q, &aimDir.q, 0.05235988f, 0.29670596f, 75.0f, 0.31415927f, 0.31415927f, 0, 0);
            } else {
                target = func_L01_00693BB0(hero, &aimOrigin.q, &aimDir.q, 0.5235988f, 0.6981317f, 75.0f, 0.31415927f, 0.31415927f, 0, 0);
            }
            vars->lock_amount = 0.5f;
        }
        if (hero->f2660 != 0) {
            target = 0;
            aimDir.q = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
        }
        if (vars->target != 0 && (D_0021EE54 == 1 || lock_mod_count > 0 || hero->f1AE0 == 0)) {
            f32 *record = func_00476F70(vars->target);
            dist = vec_dist(&hero->pos, &vars->target->pos);
            if (vars->target == 0 || vars->target->f20 == 0xFE || vars->target->f20 == 0xFD || (record != 0 && *record <= 0.0f) || vars->target->f31 == 0 ||
                (hero->f2660 != 0 && func_00526388(hero) == 0) || dist > 90.0f) {
                vars->target = 0;
                vars->lock_delay = 4;
            } else if (target != vars->target) {
                if (func_00453CE8(&vars->lose_delay) != 0) {
                    vars->target = 0;
                    vars->lock_delay = 4;
                }
            } else if (CAN_DRAW(hero)) {
                u32 colour;
                vars->lose_delay = 4;
                fraction = ratio(vec_dist(hero->f2EFC, &target->pos), 150.0f);
                set_radius(vars, target);
                reticle.q = (vu0_scale_xyz(target->rowZ, vu0_load_x(vars->f28)));
                reticle.q = vu0_add_xyz(target->pos, reticle.q);
                colour = func_00454480(0xFF0FFFFF, 0xFF0F0FFF, vars->lock_amount);
                {
                    vu0_q d = sub_from(hero->pos, target->pos);
                    if ((lock_mod_count != 0 || D_0021EE54 == 1) && vec_dot(d, hero->fwd) >= 0.0f) {
                        draw_reticle(hero, moby, colour, &reticle.q, 0x26, fabs_asm(0.9f - fraction * 0.65f), 0.0f);
                    }
                }
                hero->f1848 = target;
            }
        } else if (hero->f266D != 0 && target == vars->prevTarget) {
            if (func_00453CE8(&vars->lock_delay) != 0) {
                vars->target = target;
                vars->lose_delay = 4;
                set_radius(vars, target);
            }
        } else {
            vars->lock_delay = 0;
        }
        vars->prevTarget = target;
        target = vars->target;
        event = func_00523BD8(hero, 0, 1, &shot);
        if (event == 8) {
            if (moby->f54 == 0) {
                func_00474148(moby, 1, 3, 0.0f);
            }
            D_00354630.shots[hero->f2F10][func_00547E88(4)]++;
            if (D_0021EE54 == 1 && hero->f266D == 0) {
                rate = (u8)(shot.f28 / 10U);
                if (rate != 0 && func_0054BD48(hero->f26E4, 4) != rate && func_0054B6F8(4, rate) != 0) {
                    omega_mod_unlock(hero->f26E4, rate, -1, 4);
                }
            }
            vars->f48 = 1;
            if (target == 0) {
                muzzle.q = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
                muzzle.q = vu0_add_xyz(muzzle.q, moby->pos);
                muzzle.q = vu0_add_xyz(muzzle.q, vu0_scale_xyz(moby->rowX, vu0_const_x(0x3E8CCCCD)));
                n = coll_test_sphere(&muzzle.q, 1, hero->f2EF0, 0, 1.0f);
                if (n != 0) {
                    for (i = 0; i < n; i++) {
                        Moby0041D370 *m = sphere_hit_mobys[i];
                        f32 *record = func_00476F70(m);
                        if (m->f31 != 0 && m->f32 > 0 && m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && m->oclass != 0xC87 &&
                            m->oclass != 0xECC && m->oclass != 0x20F0 && record != 0 && (*record > 0.0f || func_00478000(m) != 0)) {
                            if (m->cls == 0 || m->cls->f46 != 5) {
                                vars->target = m;
                                break;
                            }
                        }
                    }
                }
            }
            func_004E2EF0(0, 0, moby);
            vars->flash_frames = 0xC;
            func_L01_0041D950(moby);
            func_L01_0041F1E8(moby, &shot, 0);
            if (vars->upgrade_tier != 0) {
                {
                    vu0_q out;
                    rotate_about(&out, aimDir.q, &hero->f2EF0->rowZ, 0.30543262f);
                    shot.dir[0] = vec_x(out);
                    shot.dir[1] = vec_y(out);
                    shot.dir[2] = vec_z(out);
                    func_L01_0041F1E8(moby, &shot, 1);
                }
                {
                    vu0_q out;
                    rotate_about(&out, aimDir.q, &hero->f2EF0->rowZ, -0.30543262f);
                    shot.dir[0] = vec_x(out);
                    shot.dir[1] = vec_y(out);
                    shot.dir[2] = vec_z(out);
                    func_L01_0041F1E8(moby, &shot, 1);
                }
            }
            func_005176C8(hero, -1);
            func_00474148(moby, 2, 0, 0.0f);
            vars->rumble = func_00439330(D_L01_003A53D8, hero->f2F00);
            vars->reload_timer = func_00549AE8__pal(4);
        } else if (event == 4) {
            func_004E2EF0(1, 0, moby);
        }
        if ((event != 8 || hero->f265A == 0) && vars->rumble >= 0) {
            func_00439550(vars->rumble, hero->f2F00);
            vars->rumble = -1;
        }
        if (moby->f54 != 2 && vars->flash_frames > 0) {
            vu0_q lightDir;
            f32 r;
            f32 g;
            f32 b;
            if (vars->flash_frames >= 0xB) {
                f32 t = (f32)(0xC - vars->flash_frames);
                r = t * 0.5f;
                g = mulk(t * 0.8f, 0.5f);
                b = mulk(t * 0.5f, 0.5f);
            } else {
                f32 t = (f32)(vars->flash_frames);
                r = t * 0.1f;
                g = mulk(t * 0.8f, 0.1f);
                b = mulk(t * 0.5f, 0.1f);
            }
            if (hero->f2660 != 0) {
                lightDir = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
                func_0046D258(moby, 0, &lightPos);
            } else {
                lightDir = hero->aimDir;
                func_0046D258(moby, 0, &lightPos);
            }
            lightPos = vu0_add_xyz(lightPos, lightDir);
            lightPos = vu0_add_xyz(lightPos, vu0_scale_xyz(hero->f2EF0->rowZ, vu0_const_x(0x3E99999A)));
            if (vars->light == -1) {
                vars->light = point_light_add(&lightPos, 8.0f, 0.0f, r, g, b);
            } else {
                set_light(vars->light, &lightPos, r, g, b);
            }
            timer_tick_short(&vars->flash_frames);
        } else if (vars->light != -1) {
            func_00461A80(vars->light);
            vars->light = -1;
            vars->flash_frames = 0;
        }
        if (moby->f54 == 2) {
            if (vars->light != -1) {
                func_00461A80(vars->light);
            }
            vars->light = -1;
            vars->flash_frames = 0;
        }
    }
}
