/* Not matching yet: SIZE ours 4712 / disc 4716 (tools/try_func.py func_L01_0041D370 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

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
    f32 f10;
    u8 pad14[0x20 - 0x14];
    Moby0041D370 *target;
    s32 f24;
    f32 f28;
    s16 light;
    s16 f2E;
    Moby0041D370 *prevTarget;
    s32 f34;
    s32 f38;
    s32 rumble;
    Player0041D370 *hero;
    f32 f44;
    s32 f48;
    s32 f4C;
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

extern s32 D_0021E824;
typedef struct { u8 f0, f1, f2, f3, f4, f5, f6, f7; } Flags0041D370;
extern Flags0041D370 D_00220640;
extern Flags0041D370 D_00220648;
extern Slot0041D370 D_00230280[];
extern Stats0041D370 D_0038EAC0;
extern Moby0041D370 *D_00247800[];
extern u8 D_003A53D8[];
extern Light0041D370 D_002676C0[];

extern void func_00510E28(Moby0041D370 *, Player0041D370 **);
extern void func_00473A88(Moby0041D370 *, s32, s32);
extern s32 func_00547D58(void *, s32);
extern void func_L01_0041CAB0(Moby0041D370 *);
extern s32 func_004535A0(f32 *);
extern s32 func_005229A0(Player0041D370 *, s32, s32, s32);
extern s32 func_L00_006CB920(Player0041D370 *, s32);
extern void func_00473980(Moby0041D370 *, s32, s32, s32, f32);
extern void func_0054AEA0(Player0041D370 *);
extern s32 func_0054A788(void *, s32, s32);
extern u32 func_L01_0063B490(f32 *, s32 *, s32, f32);
extern void func_L01_00539B70(s32, void *, u32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_L00_006231E8(s32);
extern Moby0041D370 *func_L01_0068E5D8(Player0041D370 *, vu0_q *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);
extern Moby0041D370 *func_L01_0068E830(Player0041D370 *, vu0_q *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);
extern f32 *func_00476690(Moby0041D370 *);
extern s32 func_00525190(Player0041D370 *);
extern s32 func_004534D0(s32 *);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_005229E0(Player0041D370 *, s32, s32, Shot0041D370 *);
extern void func_00473868(Moby0041D370 *, s32, s32, f32);
extern s32 func_00546940(s32);
extern s32 func_0054A7E0(void *, s32);
extern s32 func_0054A190(s32, s32);
extern void func_00549DC0(void *, s32, s32, s32);
extern s32 func_L00_005A7230(vu0_q *, s32, Moby0041D370 *, s32, f32);
extern s32 func_004776D8(Moby0041D370 *);
extern s32 func_004E1F90(s32, s32, Moby0041D370 *);
extern s32 func_L01_0041CD50(Moby0041D370 *);
extern void func_L01_0041E5E0(Moby0041D370 *, Shot0041D370 *, s32);
extern void func_005165F8(Player0041D370 *, s32);
extern s32 func_00438D38(void *, void *);
extern f32 func_00548580(s32);
extern void func_00438F58(s32, void *);
extern void func_0046C978(Moby0041D370 *, s32, vu0_q *);
extern s32 func_00461130(vu0_q *, f32, f32, f32, f32, f32);
extern s32 func_00453508(s16 *);
extern void func_00461240(s32);

static __inline__ vu0_q vu0_move_xyz_0041D370(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}

static __inline__ vu0_q spin_back(vu0_q v, vu0_q q) {
    vu0_q t;
    f32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=f"(acc) : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %2, %3w" : "=f"(acc) : "0"(acc), "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t) : "f"(acc), "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %1, %2" : "=f"(acc) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %2, $vf0w" : "=f"(acc) : "0"(acc), "j"(v));
    __asm__("vopmsub.xyz %0, %2, %3" : "+j"(v) : "f"(acc), "j"(t), "j"(q));
    return v;
}

static __inline__ f32 vec_dist(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(*a, *b)), vu0_ones(), &saved[0]);
    vu0_q root = vu0_sqrt_slot_x(sum, &saved[0]);
    saved[1] = root;
    return vu0_read_x(root);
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

static __inline__ void set_vec(vu0_q *v, vu0_q x) {
    *v = x;
}

#define CAN_DRAW(hero)                                                                                       \
    ((hero)->f2E20 > 0.0f && (hero)->f25CC != 0x17 && (hero)->f25CC != 0x18 && (hero)->f25CC != 0x19 &&       \
     (hero)->f25CC != 0x1A && held_kind(D_00230280, hero) != 0x17 && held_kind(D_00230280, hero) != 0x13 &&             \
     held_kind(D_00230280, hero) != 0x14 && ((hero)->f266D == 0 || func_L00_006231E8((hero)->vt->m4C(hero)) == 0))

static __inline__ void draw_reticle(Player0041D370 *hero, Moby0041D370 *moby, u32 colour, vu0_q *pos, s32 kind, f32 size, f32 lock) {
    if (hero->f266D != 0) {
        func_L01_00539B70(hero->vt->m4C(hero), moby, colour, size, pos, kind, -1, 4, lock, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

static __inline__ void set_radius(Vars0041D370 *vars, Moby0041D370 *target) {
    f32 *record = func_00476690(target);
    if (record == 0) {
        vars->f28 = 0.1f;
    } else {
        vars->f28 = record[5];
    }
}

static __inline__ void unit_vec(vu0_q *out, const vu0_q *in) {
    vu0_q saved[2];
    vu0_q v = *in;
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), vu0_ones(), &saved[0]);
    vu0_q *unit = out;
    s32 bits;
    f32 q;
    *out = v;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=f"(q) : "j"(sum), "r"(bits), "m"(saved[0]));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r) : "f"(q));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        *out = zero;
    }
}

static __inline__ void axis_quat(vu0_q *quat, const vu0_q *axis, f32 angle, s32 vf15) {
    vu0_q unit;
    vu0_q pair;
    unit_vec(&unit, axis);
    pair = vu0_from_quad(vu0_call_c60(angle, vf15));
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, pair), vu0_clear(), pair);
}

static __inline__ void rotate_about(vu0_q *out, vu0_q in, const vu0_q *axis, f32 angle, s32 vf15) {
    vu0_q quat;
    axis_quat(&quat, axis, angle, vf15);
    *out = spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

static __inline__ f32 mulk(f32 a, f32 k) {
    return a * k;
}

static __inline__ u64 pair_zero(f32 lo, s32 hi) {
    u64 pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

static __inline__ void set_light(s32 slot, const vu0_q *pos, f32 radius, f32 r, f32 g, f32 b, s32 w) {
    Light0041D370 *light = &D_002676C0[slot];
    light->pos = *pos;
    light->pos = vu0_set_w(light->pos, vu0_w_const(0x4100));
    light->color = vu0_move_xyz_0041D370(light->color, vu0_pack(vu0_pair_floats(r, g), pair_zero(b, w)));
}

/* Per-frame update of the held homing rocket launcher. */
void func_L01_0041D370(Moby0041D370 *moby) {
    Vars0041D370 *vars;
    Player0041D370 *hero;
    Moby0041D370 *target;
    Moby0041D370 *locked;
    f32 lock;
    f32 dist;
    f32 frac;
    s32 level;
    s32 n;
    s32 i;
    s32 vf15;
    s32 zero = 0;
    s32 event;
    u32 rate;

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
        func_00510E28(moby, &vars->hero);
        func_00473A88(moby, 1, -1);
        vars->light = -1;
        vars->f34 = 5;
        vars->rumble = -1;
        vars->f2E = 0;
        vars->target = 0;
        vars->prevTarget = 0;
        vars->f38 = 0;
    }
    hero = vars->hero;
    if (hero == 0) {
        return;
    }
    {
        s32 kills = func_00547D58(hero->f26E4, 4);
        if (kills >= 0x62) {
            vars->f4C = 2;
        } else if (kills >= 9) {
            vars->f4C = 1;
        }
    }
    func_L01_0041CAB0(moby);
    func_004535A0(&vars->f10);
    if (hero->f25CC == 1) {
        hero->vt->m3C(hero, 0x1D, 0, 0, 1);
    }
    if (D_00220640.f2 != 0 && hero != 0 && hero->f266D == 0 && func_005229A0(hero, 0, 1, 0) == 0 && func_L00_006CB920(hero, 0) == 0) {
        D_00220648.f3 = 1;
        return;
    }
    if (moby->f55 & 2) {
        if (moby->f54 != 1) {
            func_00473980(moby, 1, 2, 0, 0.0f);
        } else if (D_0021E824 == 1) {
            moby->f48 = 0;
        }
    }
    if (hero->f5F0 != 0) {
        hero->f1848 = hero->f5F0;
    }
    if (hero->f266D == 0) {
        func_0054AEA0(hero);
    }
    target = 0;
    if (hero == 0 || hero->f26E4 == 0) {
        level = 0;
    } else {
        level = func_0054A788(hero->f26E4, 4, 3);
    }
    vars->f44 = 0.0f;
    if (hero->f1AE0 != 0) {
        if (hero->f266D != 0) {
            if (vars->f38 == 0) {
                vars->target = 0;
                vars->f34 = 5;
            }
            vars->f38 = 1;
            if (hero->f2660 != 0) {
                aimDir.q = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
            } else {
                aimDir.q = hero->aimDir;
            }
            aimOrigin.q = (vu0_scale_xyz(hero->f2EF0->rowZ, vu0_const_x(0x3F400000)));
            aimOrigin.q = (vu0_add_xyz(hero->pos, aimOrigin.q));
            frac = 0.85f - (f32)level * 0.076500006f;
            lock = (hero->f1A20 - frac) / (1.0f - frac);
            lock = lock < 1.0f ? lock : 1.0f;
            lock = lock > 0.0f ? lock : 0.0f;
            if (D_0021E824 != 1 && level == 0) {
                lock = 0.0f;
            }
            vars->f44 = lock;
            if (CAN_DRAW(hero)) {
                if (lock != 0.0f && hero->f19FC != 0 && vec_dist(&hero->pos, &hero->f19FC->pos) < 90.0f) {
                    s32 front;
                    target = hero->f19FC;
                    front = vec_dot(vu0_sub_xyz(target->pos, hero->pos), hero->fwd) >= 0.0f;
                    draw_reticle(hero, moby, func_L01_0063B490(&hero->f1B08, &hero->f1B0C, front, 150.0f), 0, 0x27, 0.7f, 0.0f);
                } else {
                    draw_reticle(hero, moby, func_L01_0063B490(&hero->f1B08, &hero->f1B0C, 0, 150.0f), 0, 0x27, 0.7f, 0.0f);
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
        if (D_0021E824 == 1) {
            target = func_L01_0068E5D8(hero, &aimOrigin.q, &aimDir.q, 0.05235988f, 0.29670596f, 75.0f, 0.31415927f, 0.31415927f, 0, 0);
        } else {
            target = func_L01_0068E830(hero, &aimOrigin.q, &aimDir.q, 0.5235988f, 0.6981317f, 75.0f, 0.31415927f, 0.31415927f, 0, 0);
        }
        vars->f44 = 0.5f;
    }
    if (hero->f2660 != 0) {
        target = 0;
        aimDir.q = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
    }
    if (vars->target != 0 && (D_0021E824 == 1 || level > 0 || hero->f1AE0 == 0)) {
        f32 *record = func_00476690(vars->target);
        dist = vec_dist(&hero->pos, &vars->target->pos);
        if (vars->target == 0 || vars->target->f20 == 0xFE || vars->target->f20 == 0xFD || (record != 0 && *record <= 0.0f) || vars->target->f31 == 0 ||
            (hero->f2660 != 0 && func_00525190(hero) == 0) || dist > 90.0f) {
            vars->target = 0;
            vars->f34 = 5;
        } else if (target != vars->target) {
            if (func_004534D0(&vars->f24) != 0) {
                vars->target = 0;
                vars->f34 = 5;
            }
        } else if (CAN_DRAW(hero)) {
            u32 colour;
            vars->f24 = 5;
            frac = ratio(vec_dist(hero->f2EFC, &target->pos), 150.0f);
            set_radius(vars, target);
            reticle.q = (vu0_scale_xyz(target->rowZ, vu0_load_x(vars->f28)));
            reticle.q = vu0_add_xyz(target->pos, reticle.q);
            colour = func_00453C68(0xFF0FFFFF, 0xFF0F0FFF, vars->f44);
            {
                vu0_q d = sub_from(hero->pos, target->pos);
                if ((level != 0 || D_0021E824 == 1) && vec_dot(d, hero->fwd) >= 0.0f) {
                    draw_reticle(hero, moby, colour, &reticle.q, 0x26, fabs_asm(0.9f - frac * 0.65f), 0.0f);
                }
            }
            hero->f1848 = target;
        }
    } else if (hero->f266D != 0 && target == vars->prevTarget) {
        if (func_004534D0(&vars->f34) != 0) {
            vars->target = target;
            vars->f24 = 5;
            set_radius(vars, target);
        }
    } else {
        vars->f34 = 0;
    }
    vars->prevTarget = target;
    locked = vars->target;
    {
    event = func_005229E0(hero, 0, 1, &shot);
    if (event == 8) {
        if (moby->f54 == 0) {
            func_00473868(moby, 1, 4, 0.0f);
        }
        D_0038EAC0.shots[hero->f2F10][func_00546940(4)]++;
        if (D_0021E824 == 1 && hero->f266D == 0) {
            rate = (u8)(shot.f28 / 10U);
            if (rate != 0 && func_0054A7E0(hero->f26E4, 4) != rate && func_0054A190(4, rate) != 0) {
                func_00549DC0(hero->f26E4, rate, -1, 4);
            }
        }
        vars->f48 = 1;
        if (locked == 0) {
            muzzle.q = vu0_scale_xyz(moby->rowY, vu0_const_x(0xBF800000));
            muzzle.q = vu0_add_xyz(muzzle.q, moby->pos);
            muzzle.q = vu0_add_xyz(muzzle.q, vu0_scale_xyz(moby->rowX, vu0_const_x(0x3E8CCCCD)));
            n = func_L00_005A7230(&muzzle.q, 1, hero->f2EF0, 0, 1.0f);
            if (n != 0) {
                for (i = 0; i < n; i++) {
                    Moby0041D370 *m = D_00247800[i];
                    f32 *record = func_00476690(m);
                    if (m->f31 != 0 && m->f32 > 0 && m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && m->oclass != 0xC87 &&
                        m->oclass != 0xECC && m->oclass != 0x20F0 && record != 0 && (*record > 0.0f || func_004776D8(m) != 0)) {
                        if (m->cls == 0 || m->cls->f46 != 5) {
                            vars->target = m;
                            break;
                        }
                    }
                }
            }
        }
        func_004E1F90(0, 0, moby);
        vars->f2E = 0xF;
        func_L01_0041CD50(moby);
        func_L01_0041E5E0(moby, &shot, 0);
        if (vars->f4C != 0) {
            {
                vu0_q out;
                rotate_about(&out, aimDir.q, &hero->f2EF0->rowZ, 0.15271631f, vf15);
                shot.dir[0] = vec_x(out);
                shot.dir[1] = vec_y(out);
                shot.dir[2] = vec_z(out);
                func_L01_0041E5E0(moby, &shot, 1);
            }
            {
                vu0_q out;
                rotate_about(&out, aimDir.q, &hero->f2EF0->rowZ, -0.15271631f, vf15);
                shot.dir[0] = vec_x(out);
                shot.dir[1] = vec_y(out);
                shot.dir[2] = vec_z(out);
                func_L01_0041E5E0(moby, &shot, 1);
            }
        }
        func_005165F8(hero, -1);
        func_00473868(moby, 2, 0, 0.0f);
        vars->rumble = func_00438D38(D_003A53D8, hero->f2F00);
        vars->f10 = func_00548580(4);
    } else if (event == 4) {
        func_004E1F90(1, 0, moby);
    }
    if ((event != 8 || hero->f265A == 0) && vars->rumble >= 0) {
        func_00438F58(vars->rumble, hero->f2F00);
        vars->rumble = -1;
    }
    if (moby->f54 != 2 && vars->f2E > 0) {
        vu0_q lightDir;
        f32 r;
        f32 g;
        f32 b;
        if (vars->f2E >= 0xD) {
            f32 t = (f32)(0xF - vars->f2E);
            r = t * 0.33333334f;
            g = mulk(t * 0.8f, 0.33333334f);
            b = mulk(t * 0.5f, 0.33333334f);
        } else {
            f32 t = (f32)(vars->f2E);
            r = t * 0.083333336f;
            g = mulk(t * 0.8f, 0.083333336f);
            b = mulk(t * 0.5f, 0.083333336f);
        }
        if (hero->f2660 != 0) {
            lightDir = vu0_scale_xyz(vu0_from_quad(moby->rowY), vu0_const_x(0xBF800000));
            func_0046C978(moby, 0, &lightPos);
        } else {
            lightDir = hero->aimDir;
            func_0046C978(moby, 0, &lightPos);
        }
        lightPos = vu0_add_xyz(lightPos, lightDir);
        lightPos = vu0_add_xyz(lightPos, vu0_scale_xyz(hero->f2EF0->rowZ, vu0_const_x(0x3E99999A)));
        if (vars->light == -1) {
            vars->light = func_00461130(&lightPos, 8.0f, 0.0f, r, g, b);
        } else {
            set_light(vars->light, &lightPos, 8.0f, r, g, b, zero);
        }
        func_00453508(&vars->f2E);
    } else if (vars->light != -1) {
        func_00461240(vars->light);
        vars->light = -1;
        vars->f2E = 0;
    }
    if (moby->f54 == 2) {
        if (vars->light != -1) {
            func_00461240(vars->light);
        }
        vars->light = -1;
        vars->f2E = 0;
    }
}
}
}
