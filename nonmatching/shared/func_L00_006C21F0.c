/* Not matching yet: BYTES 42/1560 (32 words differ) (tools/try_func.py func_L00_006C21F0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct Other Other;

typedef struct {
    u8 pad0[0x10];
    Other *f10;
} Info;

struct Other {
    u8 pad0[0x24];
    Info *f24;
    u8 pad28[0x98 - 0x28];
    Other *f98;
};

typedef struct {
    u8 pad0[0xAC];
    Other **vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[2];
    vu0_q basis[4];
} Moby;

typedef struct {
    u8 pad0[0x20];
    vu0_q basis[4];
    u8 pad60[0xA0 - 0x60];
    vu0_q position;
    u8 padB0[0x1D0 - 0xB0];
    vu0_q f1D0;
    vu0_q f1E0;
    f32 f1F0;
    f32 f1F4;
    u8 pad1F8[0x204 - 0x1F8];
    f32 radius;
    u8 pad208[0x20C - 0x208];
    s32 f20C;
    u8 pad210[0x226 - 0x210];
    u8 f226;
    u8 pad227[0x270 - 0x227];
    vu0_q f270;
    u8 pad280[0x39E - 0x280];
    s16 f39E;
    s16 f3A0;
    u8 pad3A2[0x3D6 - 0x3A2];
    s16 f3D6;
    u8 pad3D8[0x22F0 - 0x3D8];
    Moby *f22F0;
    u8 pad22F4[0x2314 - 0x22F4];
    s32 f2314;
    u8 pad2318[0x25C4 - 0x2318];
    f32 f25C4;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 f25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    s32 f25D8;
    u8 pad25DC[0x2659 - 0x25DC];
    u8 f2659;
    u8 pad265A[0x266D - 0x265A];
    u8 f266D;
    u8 pad266E[0x2E18 - 0x266E];
    s16 f2E18;
    u8 pad2E1A[0x2EF0 - 0x2E1A];
    Moby *f2EF0;
} Hero;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Hit;

extern s32 D_0021DDB4;
extern f32 D_0021DDE8;
extern s32 D_0021DE10[1];
extern s32 D_0021E708;
extern s32 D_0021EA58[1];
extern Hit D_0023EB40;
extern vu0_q D_0023EB70[];
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern s32 func_00444710(vu0_q *, s32, f32);
extern void func_00524680(Hero *, vu0_q *, vu0_q *, f32);
extern s32 func_L00_005A5730(vu0_q *, f32, f32, s32, void *);
extern void func_L00_006CEDE0(Hero *);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q vu0_sqrt_2(vu0_q sum, vu0_q *saved) {
    return vu0_sqrt_into(sum, saved, sum);
}
static __inline__ f32 length(vu0_q v, vu0_q *saved) {
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static __inline__ s32 longer(f32 length, f32 limit) {
    return limit < length;
}

static __inline__ f32 scaled(f32 a, f32 b) {
    return a * 0.45f * b;
}
static __inline__ s32 is_state(Hero *hero, s32 state) {
    return hero->f25CC == state;
}
static __inline__ Moby *held(Hero *hero) {
    if (hero->f2314 == 2) return hero->f22F0;
    return 0;
}
static __inline__ s32 hanging(Hero *hero) {
    if (hero->f25CC == 0x7E || (hero->f25CC == 0x99 && hero->f25D8 == 0x7E)) {
        return 13;
    }
    return 0;
}
static __inline__ s32 gripping(Hero *hero, s32 kind) {
    if (hero->f25CC == 0x68 || hero->f25CC == 0x7A) {
        return 3;
    }
    return kind;
}
static __inline__ f32 step(f32 x) { return x * 0.45f; }
/* How far a vector goes up in a matrix. */
static __inline__ vu0_q along(const vu0_q *m, vu0_q v) {
    s32 acc;

    return vu0_sum_acc(vu0_mul(m[2], v), vu0_ones(), acc);
}

/* Pushes the hero out of what it touches, up to eight times, around the middle of its body in the current state. Returns
   1 when that is done, -1 when it was moved too far; at the 15th attempt it then goes only its own radius that way. */
s32 func_L00_006C21F0(Hero *hero, s32 attempt) {
    vu0_q saved[3];
    vu0_q offset;
    vu0_q start;
    vu0_q moved;
    s32 tilted;
    vu0_q *contact;
    s32 kind;
    s32 flags;
    s32 tries;
    s32 i;
    s32 hit;
    s32 acc;

    if (D_0021DE10[0] == 31 && D_0021EA58[0] == 0 && D_0021DDB4 == 2) {
        return 1;
    }
    if (hero->f3A0 != 0) {
        return 1;
    }
    start = hero->position;
    qzero(&offset);
    if (hero->f2E18 != 0) {
        func_L00_006CEDE0(hero);
        hero->f2E18 = 0;
    }
    tilted = 0;
    saved[0] = along(hero->basis, hero->f270);
    if (-0.92f < vu0_read_x(saved[0])) {
        tilted = 1;
    }
    switch (hero->f25D4) {
    case 0x11:
        break;
    case 0xF:
        offset = vu0_zero();
        offset = vu0_set_z(offset, vu0_const_x(0x3F4CCCCD));
        offset = vu0_turn(offset, hero->f2EF0->basis);
        break;
    default:
        if (hero->f2659 != 0 || hero->f3D6 != 0 || tilted) {
            if (hero->f2659 == 1 || hero->f3D6 != 0) {
                offset = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F19999A, 0));
                offset = saved[0] = vu0_turn4(offset, hero->basis);
            } else if (D_0021E708 != 0) {
                func_00524680(hero, &offset, &offset, 0.77f);
            } else {
                offset = join(vu0_pair_const_q(0, 0), vu0_load_pair(hero->f1F4, 0));
                offset = saved[0] = vu0_turn4(offset, hero->basis);
            }
        } else {
            offset = vu0_set_z(offset, vu0_load_x(hero->f1F4));
        }
        break;
    }
    kind = 0;
    hero->position = vu0_add_xyz(hero->position, offset);
    if (hero->f25CC == 0x7E || (hero->f25CC == 0x99 && hero->f25D8 == 0x7E)) {
        kind = 13;
    }
    if (hero->f25CC == 0x68 || hero->f25CC == 0x7A) {
        kind = 3;
    }
    contact = D_0023EB70;
    flags = (kind << 8) | 0x24;
    tries = hero->f266D != 0 ? 8 : 1;
    for (i = 0; i < tries; i++) {
        if (hero->f25D4 == 0x11) {
            if (func_004420A0(&hero->position, 0.6f, flags, hero->f2EF0) == 0) {
                break;
            }
        } else if (hero->f25D4 == 0xF) {
            if (func_004420A0(&hero->position, step(D_0021DDE8) * hero->f25C4, flags, hero->f2EF0) == 0) {
                break;
            }
        } else {
            if (hero->f2659 != 0 || tilted) {
                vu0_q *position = &hero->position;

                hit = func_004420A0(position, hero->radius, flags, hero->f2EF0);
                if (hero->f39E == 0) {
                    hit |= func_00444710(position, 0, hero->radius);
                }
            } else {
                f32 height = hero->f1F0 - hero->f1F4;
                Other *other = 0;
                Moby *moby;
                s32 linked;
                vu0_q *position;

                height = height > 0.05f ? height : 0.05f;
                moby = held(hero);
                if (moby != 0 && moby->fBC == 0x2094) {
                    other = *moby->vars;
                }
                linked = 0;
                if (other != 0) {
                    linked = other->f98 != 0;
                    other->f98 = 0;
                }
                position = &hero->position;
                hit = func_L00_005A5730(position, hero->radius, height, flags, hero->f2EF0);
                if (hero->f39E == 0) {
                    hit |= func_00444710(position, 0, hero->radius);
                }
                if (other != 0 && linked) {
                    other->f98 = other->f24->f10;
                }
            }
            if (hit == 0) {
                break;
            }
        }
        hero->position = contact[0];
        hero->f1D0 = contact[1];
        hero->f1E0 = contact[-1];
        hero->f226 = 1;
        hero->f20C = D_0023EB40.f18;
    }
    hero->position = vu0_sub_xyz(hero->position, offset);
    moved = vu0_sub_xyz(hero->position, start);
    if ((u8)longer(length(moved, &saved[1]), hero->radius * 2.0f)) {
        if (attempt == 15) {
            moved = vu0_max_x(moved, vu0_const_x(0xC4000000));
            moved = vu0_min_x(moved, vu0_const_x(0x44000000));
            moved = vu0_max_y(moved, vu0_const_x(0xC4000000));
            moved = vu0_min_y(moved, vu0_const_x(0x44000000));
            moved = vu0_max_z(moved, vu0_const_x(0xC4000000));
            moved = vu0_min_z(moved, vu0_const_x(0x44000000));
            hero->position = vu0_to_quad(vu0_add_xyz(start, vu0_resize_in(moved, hero->radius, saved)));
        }
        return -1;
    }
    return 1;
}
