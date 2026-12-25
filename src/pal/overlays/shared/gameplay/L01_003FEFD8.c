/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} Source;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 f21;
    u8 pad22[2];
    Source *f24;
    Moby *f28;
    u8 f2C;
    u8 pad2D[0x31 - 0x2D];
    u8 f31;
    s16 f32;
    u16 f34;
    u8 pad36[2];
    u64 f38;
    u8 pad40[0x67 - 0x40];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[4];
    s16 fB4;
    u8 padB6[6];
    s16 fBC;
    u8 fBE;
    u8 fBF;
    vu0_q fC0;
    u8 padD0[0x10];
    vu0_q fE0;
};

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Physics;

struct Vars {
    u8 pad0[0x50];
    Physics f50;
    u8 pad64[0x120 - 0x64];
    vu0_q f120;
    Moby *f130;
    Moby *f134;
    u8 pad138[4];
    s32 f13C;
    u8 pad140[4];
    s32 f144;
    u64 f148;
    u8 pad150[0xC];
    u8 f15C;
    u8 f15D;
    u8 f15E;
    u8 pad15F[5];
    f32 f164;
    s32 f168;
    s32 f16C;
    u8 pad170[0x19C - 0x170];
    Moby *f19C;
    u8 f1A0[0x208 - 0x1A0];
    f32 f208;
    u8 pad20C[0x220 - 0x20C];
    s32 f220;
    u8 pad224[4];
    s32 f228;
    u8 pad22C;
    u8 f22D;
};

typedef struct {
    u8 pad0[0x20C];
    Moby *f20C;
    Moby *f210;
    u8 pad214[0x2EC - 0x214];
    Moby *f2EC;
    u8 pad2F0[0x2FE - 0x2F0];
    s16 f2FE;
    u8 pad300[0x1DD8 - 0x300];
    Moby *f1DD8;
    u8 pad1DDC[0x25D4 - 0x1DDC];
    s32 f25D4;
    u8 pad25D8[0x2EF0 - 0x25D8];
    Moby *f2EF0;
} Player;

typedef struct {
    u8 pad0[0x20];
    Moby *f20;
    s32 f24;
    u8 pad28[4];
    f32 f2C;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *f3C;
} Slot;

typedef struct {
    vu0_q f0;
    Moby *f10;
    s32 f14;
    s32 f18;
    f32 f1C;
    s32 f20;
} Blast;

extern Slot hit_records[];
extern u8 sphere_hit_mobys[];
extern Player *current_hero;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_L01_0021DE40;
extern Moby *D_L01_00222E34;

extern void func_0046C6B0(void *);
extern s32 crate_init(Moby *);
extern void func_L01_00401200(Moby *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 func_00454328(f32, f32);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void crate_break(Moby *, s32, Hit *);
extern void func_L01_00400648(Moby *);
extern f32 func_00472EB8(f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern void func_L00_005EB908(Moby *, vu0_q, u8 *, s32, Moby *, s32, s32, s32, s32, f32, f32, f32);
extern void func_004E29B8(Moby *, s32);
extern s32 func_00472E70(s32, s32);
extern void crate_set_broken(void *, s32);
extern s32 func_004544C8(vu0_q *, f32);
extern s32 func_00453D80(void *);
extern void func_00474368(void *, s32, s32);
extern Moby *func_L01_003D4210(Moby *, s32);
extern s32 moby_group_get_first(Moby **, s32, s32, s32);
extern s32 moby_group_get_next(Moby **, Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_00470990(Moby *, s32, s32, s32);

/* The square of a vector's length. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector with W set to 1. */
static __inline__ vu0_q as_point(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* The level distance between two points. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* What hit the object itself in this frame, 0 for nothing. */
static __inline__ Hit *struck(Moby *moby, s32 mask, s32 keep) {
    if (moby->f2C == 0xFF || (&hit_records[0] + moby->f2C)->f3C != moby) {
        return 0;
    }
    return moby_damage_get(moby, mask, keep);
}

/* Whether the state was entered just now. */
static __inline__ s32 entered(Moby *moby) {
    s32 now = (moby->fBE ^ 1) & 1;

    if (now) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether nothing stands on the place of a crate of class 0x1FF. */
static __inline__ s32 place_is_free(Moby *moby) {
    s32 clear = 1;
    Moby *other;

    if (moby->fBC == 0x1FF) {
        for (other = D_L01_00222E34; other != 0; other = other->f28) {
            if (other->fBC == 0xCDB && distance_xy(moby->f10, other->f10) < 5.0f) {
                clear = 0;
            }
        }
    }
    return clear;
}

/* Updates a crate: breaks it on damage or contact, runs its fuse, its blast, and its return after a while. */
void func_L01_003FEFD8(Moby *moby) {
    Vars *vars = moby->fAC;
    Physics *physics;
    Hit *hit;
    s32 other_hit;
    s32 breaks;

    if (vars == 0) {
        return;
    }
    if (vars->f228 != 0 && D_0021EE54 == 0 && D_0021EE58 == 1 && moby->fBC == 0x1F7) {
        func_0046C6B0(moby);
        return;
    }
    if (vars->f22D != 0 && D_0021EE54 == 0 && D_0021EE58 == 0) {
        func_0046C6B0(moby);
        return;
    }
    if (moby->f20 == 0 && !crate_init(moby)) {
        return;
    }
    if (moby->f20 == 7) {
        return;
    }
    physics = &vars->f50;
    if (((vars->f13C & 12) && vars->f144 != D_L01_0021DE40) || length2(vars->f120) > 0.0f) {
        func_L01_00401200(moby);
    }
    if (vars->f130 == 0) {
        physics->f10 |= 1;
    }
    other_hit = 0;
    hit = struck(moby, 0x581801, 0);
    if (hit != 0 && hit->f24 == 0x100000) {
        hit = 0;
        other_hit = 1;
    }
    switch (moby->f20) {
    case 1:
        if (entered(moby)) {
            vars->f220 = 0;
        }
        if (moby->fBC == 0x1FF) {
            vars->f208 = vars->f164 = func_00454328(vars->f164, vars->f168 * vars->f16C * 0.017453292f * 0.020000001f);
            joint_layer_update(moby, vars->f1A0, 0, 0.0432f, 0.43200004f);
        }
        if (moby->fBC == 0x1F9) {
            if (current_hero->f210 == moby || current_hero->f20C == moby || (current_hero->f2EC == moby && current_hero->f2FE == 0) ||
                current_hero->f1DD8 == moby || other_hit) {
                if (current_hero->f25D4 == 15) {
                    crate_break(moby, 1, 0);
                    func_L01_00400648(moby);
                } else {
                    moby->f67 = 0;
                    moby->f20 = 5;
                }
                goto done;
            }
        }
        if (hit == 0 || !(hit->f2C > 0.0f)) {
            goto done;
        }
        breaks = 1;
        if (moby->fBC == 0x1F6 && !(hit->f24 & 0x1000) && hit->f20->fBC != 0x1F9) {
            breaks = 0;
        }
        if (moby->fBC == 0x1F9) {
            moby->f20 = 5;
            if (hit->f24 & 0x1000) {
                moby->f67 = 1;
            } else {
                moby->f67 = (s32)((func_00472EB8(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
            }
            vars->f148 = moby->f38;
            breaks = 0;
        }
        if (breaks) {
            crate_break(moby, moby->fBC == 0x1F9, hit);
            func_L01_00400648(moby);
        }
        break;
    case 2:
        if (--moby->f67 == 0xFF) {
            moby->f2C = 0xFF;
            moby->f20 = 1;
        }
        goto done;
    case 3:
        if (moby->fBC == 0x1F9 && vars->f15E < 18) {
            {
                Blast blast;
                vu0_q center;
                f32 size;
                s32 touched;

                blast.f1C = 2.0f;
                blast.f0 = moby->fC0;
                blast.f10 = moby;
                blast.f20 = 0;
                center = vu0_resize_copy(moby->fE0, 0.5f);
                center = vu0_add_xyz(center, moby->f10);
                size = vars->f15E / 17.0f;
                blast.f14 = 0x1801;
                coll_test_sphere(&center, 0x1000, moby, &blast, size + size);
                blast.f14 = 0x1800;
                touched = coll_test_sphere(&center, 0x1000, current_hero->f2EF0, 0, size * 3.0f);
                if (touched != 0) {
                    func_L00_005EB908(moby, center, sphere_hit_mobys, touched, current_hero->f2EF0, 0x800, 0, 0x1800, -1, 4.0f, 1.0f, 1.0f);
                }
                vars->f15E++;
            }
        } else if (vars->f15C != 0) {
            moby->f98 = 0;
            moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
            func_004E29B8(moby, 1);
            moby->fB4 = moby->fB4 < 2 ? moby->fB4 : 1;
            moby->f20 = 6;
            if (vars->f15D != 0xFF) {
                vars->f15D = func_00472E70(30, 60);
            }
        } else {
            crate_set_broken(moby, 1);
            return;
        }
        break;
    case 6: {
        vu0_q point;
        Moby *member;

        vars->f220++;
        if (vars->f15D == 0xFF) {
            goto done;
        }
        point = moby->f10;
        point = vu0_add_z(point, vu0_lit_x(0.5f));
        point = as_point(point);
        if (func_004544C8(&point, moby->f32) == -1 && !(moby->fBC == 0x1F5 && vars->f19C != 0) && func_00453D80(&vars->f15D) &&
            place_is_free(moby)) {
            moby->fBF = 0;
            if (moby->f21 == 0xFF) {
                func_00474368(moby, 1, -1);
                moby->f34 &= 0xFFBE;
                moby->f34 |= moby->f24->f44 & 0x1000;
                moby->f98 = moby->f24->f10;
                if (moby->fBC == 0x1F5) {
                    vars->f19C = func_L01_003D4210(moby, 0);
                }
                goto done;
            }
            moby_group_get_first(&member, moby->f21, 0, 0);
            while (member != 0) {
                if (moby != member && !(distance_xy(moby->f10, member->f10) > 0.1f) && member->f20 == 1) {
                    Vars *below = member->fAC;

                    if (below->f130 == 0) {
                        moby->f10 = member->f10;
                        moby->f10 = vu0_add_z(moby->f10, vu0_lit_x(1.0f));
                        below->f130 = moby;
                        vars->f134 = member;
                        vars->f130 = 0;
                        moby->f20 = 1;
                        moby->f31 = 1;
                        moby->f34 &= 0xFFFE;
                        moby->f98 = moby->f24->f10;
                        moby->f34 |= 0x1000;
                        break;
                    }
                }
                moby_group_get_next(&member, member, 0, 0);
            }
            if (moby->f20 != 1) {
                f32 height = collision_ground_height(moby->f10, 0, 0, 0.5f, 32.0f);

                moby->f10 = vu0_set_z(moby->f10, vu0_float_x(height));
                moby->f20 = 1;
                vars->f130 = 0;
                vars->f134 = 0;
                moby->f31 = 1;
                moby->f34 &= 0xFFFE;
                moby->f98 = moby->f24->f10;
            }
        }
        break;
    }
    case 5:
        if (moby->f67 == 0) {
            moby->f67 = 149;
            vars->f148 = moby->f38;
        } else if (moby->f67 >= 13 && hit != 0) {
            moby->f67 = (s32)((func_00472EB8(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
        }
        if (moby->f67 % 50 == 47 || moby->f67 == 11) {
            func_004E2EF0(1, 32, moby);
        }
        if (moby->f67 % 50 >= 34 || moby->f67 < 12) {
            func_00470990(moby, 200, 64, 64);
        } else {
            moby->f38 = vars->f148;
        }
        if (moby->f67 == 1 || current_hero->f25D4 == 22) {
            moby->f38 = vars->f148;
            crate_break(moby, 1, 0);
            func_L01_00400648(moby);
        }
        moby->f2C = 0xFF;
        moby->f67--;
        goto done;
    case 4:
        if (func_00453D80(&moby->f67)) {
            moby->f20 = 1;
            moby->f34 &= 0xFFFE;
        }
        break;
    default:
        goto done;
    }
    moby->f2C = 0xFF;
done:
    if (vars->f19C != 0 && (vars->f19C->f20 == 0xFE || vars->f19C->f20 == 4)) {
        vars->f19C = 0;
    }
}
