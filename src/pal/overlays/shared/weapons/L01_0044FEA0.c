/* cflags: @divpad -mvu0-use-vf0-vf7 -ffast-math */
/* PAL counterpart of func_L01_0044ECC0. */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;            /* 0x10 */
    u8 state;             /* 0x20 */
    u8 pad21[2];
    u8 f23;
    MobyClass *cls;       /* 0x24 */
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 flags;            /* 0x34 */
    u8 pad36[0x44 - 0x36];
    f32 frame;            /* 0x44 */
    u8 pad48[0x54 - 0x48];
    u8 seq;               /* 0x54 */
    u8 pad55[0x15];
    u16 timer;            /* 0x6A */
    u8 pad6C[4];
    f32 scale;            /* 0x70 */
    u8 pad74[0x38];
    void *vars;           /* 0xAC */
    u8 padB0[8];
    Moby *parent;         /* 0xB8 */
    u8 padBC[2];
    u8 once;              /* 0xBE */
    u8 padBF;
    vu0_q rows[3];        /* 0xC0 */
    Vec rot;              /* 0xF0 */
};

typedef struct {
    u8 pad0[0x20];
    vu0_q m20[3];
    u8 pad50[0x10];
    vu0_q m60[3];
    u8 pad90[0x10];
    vu0_q pos;            /* 0xA0 */
    u8 padB0[0x50];
    Vec scale;            /* 0x100 */
    u8 pad110[0x25CC - 0x110];
    s32 state;            /* 0x25CC */
    u8 pad25D0[0x266D - 0x25D0];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    s32 f26E4;
    u8 pad26E8[0x2E34 - 0x26E8];
    s16 f2E34;
    u8 pad2E36[0x2EF0 - 0x2E36];
    Moby *moby;           /* 0x2EF0 */
    u8 pad2EF4[0xC];
    u8 *f2F00;          /* 0x2F00 */
    u8 pad2F04[0xC];
    s32 index;            /* 0x2F10 */
    u8 pad2F14[0x9C];
    f32 f2FB0;
} Hero;

typedef struct {
    u8 pad0[0xD0];
    vu0_q fD0;            /* 0xD0 */
    u8 padE0[0x20];
    vu0_q f100;           /* 0x100 */
    u8 pad110[0x20];
    vu0_q f130;           /* 0x130 */
    u8 pad140[0x1D0];
    vu0_q f310;           /* 0x310 */
    void *anim;           /* 0x320 */
    void *nextAnim;       /* 0x324 */
    u8 f328;
    u8 f329;
    u8 pad32A;
    u8 f32B;
    f32 f32C;
    u8 pad330[4];
    s32 f334;
    f32 f338;
    Moby *child;          /* 0x33C */
    f32 f340;
    Hero *owner;          /* 0x344 */
    s32 f348;
    u8 pad34C[0x28];
    s32 f374;
    s32 f378;
    u16 f37C;
    s16 f37E;
    u8 f380[0x50];
    u8 f3D0[0x200];
    u8 f5D0[0x10];
} Vars;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    f32 f14;
    u32 f18;
    f32 f1C;
} DrawParams;

typedef struct {
    u8 pad0[0xB4];
    s32 fB4[20];
    s32 f104[20];
    s32 f154[20];
    u8 pad1A4[0x218 - 0x1A4];
    s32 f218[0x22];
} Stats;

/* A point in memory of its own. */
typedef struct {
    vu0_q q;
} Place;

extern s32 game_frame_count;
extern s32 D_L01_0021E8A4;
extern s32 D_L01_0021E8A8;
s32 D_002216B0 = 0x19;
s32 D_002216B4 = 0x12;
s32 D_002216B8 = 0x19;
s32 D_002216C4 = 0;
u8 flail_swing_hit = 0;
extern Stats hero_stats[];
extern s32 D_L01_00222B98;
extern s32 D_L01_00222B9C;
extern s32 D_L01_00222C28;
extern Vec D_L01_00242460;
extern Vec D_L01_00242480;
extern DrawParams D_L01_003A6910;
extern u8 D_L01_003A6850[];
extern u8 D_L01_003A6870[];
extern u8 D_L01_003A6890[];
extern u8 D_L01_003A68B0[];
extern u8 D_L01_003A68D0[];
extern u8 D_L01_003A68F0[];
extern void func_00439550(s32, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004426C8(vu0_q *, f32, s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_004534E0(s32 a0, vu0_q v, u8 *p, DrawParams *q, u8 *r, s32 b, u8 *c);
extern f32 func_00454208(f32 x, f32 y);
extern void func_0046D258(void *, s32, void *);
extern void moby_update_bounds(void *);
extern void func_L01_00591BD8(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern s32 color_cycle_get(s32);
extern void func_004E0E88(s32 *, void *, s32);
extern void sound_stop_handle(s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void hero_find_moby_owner(void *, Hero **);
extern s32 func_00523BD8(Hero *, s32, s32, u8 *);
extern s32 func_005492C0(s32, s32);
extern f32 func_005499E0(s32, s32, s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern s32 func_0054B6F8(s32, s32);
extern u8 func_0054BD48(s32, s32);
extern s32 func_L00_005EACE0(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_L01_0044FB28(vu0_q, vu0_q);
extern void func_L01_0044FDD8(void *);
extern void func_L01_0044FE10(void *);
extern void func_L01_004511A0(void *);
extern void func_L01_00452098(void *);
extern void func_L01_00452E98(void *);
extern void func_L01_0055BAE8(void *, vu0_q, void *);
extern s32 func_L01_0055A550(void *, void *, f32);
extern void func_L01_0055A620(void *, void *, s32);
extern s32 func_L01_00626740(s32, void *);

/* Whether this is the first frame of the moby's state; marks it as seen. */
static __inline__ s32 once(Moby *moby) {
    if ((moby->once ^ 1) & 1) {
        moby->once |= 1;
        return 1;
    }
    return 0;
}

/* The larger of two floats. */
static __inline__ f32 at_least(f32 a, f32 b) {
    return a < b ? b : a;
}

/* The matrix by turned by m; one ACC for all rows. */
static __inline__ void multiply(vu0_q *out, const vu0_q *m, const vu0_q *by) {
    vu0_q a = by[0], b = by[1], c = by[2];
    vu0_q x = m[0], y = m[1], z = m[2];
    s32 acc;

    out[0] = vu0_turn_row(a, x, y, z, acc);
    out[1] = vu0_turn_row(b, x, y, z, acc);
    out[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Sets a moby's rows from its angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes, xy;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    xy = vu0_quad_floats(cy * cz, cy * sz);
    part->rows[0] = vu0_join(xy, vu0_z_and_zero(-sy));
    xy = vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz);
    part->rows[1] = vu0_join(xy, vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    part->rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* A vector written through its address. */
static __inline__ void set_vec(vu0_q *out, vu0_q v) {
    *out = v;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_vec(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The length of v on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Whether a changed flag is set. */
static __inline__ u8 is_other(s32 changed) {
    return changed != 0;
}

/* Adds one to the hero's count of uses. */
static __inline__ void count_use(s32 i, s32 kind) {
    if (i < 2) {
        hero_stats[i].fB4[kind]++;
    }
}

/* Adds one to the hero's count of uses of a weapon of level n. */
static __inline__ void count_level(s32 i, s32 n) {
    if (i < 2) {
        hero_stats[i].f218[n]++;
    }
}

/* Scales the second part of the weapon about its hero by the hero's size, along the axes of his hand. */
static __inline__ void squeeze(Vars *v, Hero *hero) {
    vu0_q rows[3];
    f32 size[4];

    rows[2] = vu0_rotated_axis();
    rows[1] = vu0_rotate_lanes(rows[2]);
    rows[0] = vu0_rotate_lanes(rows[1]);
    *(vu0_q *)size = hero->scale.q;
    size[0] = at_least(size[0], 0.0001f);
    size[1] = at_least(size[1], 0.0001f);
    size[2] = at_least(size[2], 0.0001f);
    rows[0] = vu0_resize_at(&rows[0], size[0]);
    rows[1] = vu0_resize_at_slot(&rows[1], size[1]);
    rows[2] = vu0_resize_at_slot(&rows[2], size[2]);
    {
        vu0_q turn[3];

        multiply(turn, rows, hero->m60);
        multiply(turn, hero->m20, turn);
        multiply(v->child->rows, turn, v->child->rows);
        v->child->pos = vu0_add_xyz(vu0_turn(vu0_sub_xyz(v->child->pos, hero->pos), turn), hero->pos);
    }
}

/* Counts a use of the weapon, and one at its level. */
static __inline__ void count_stats(Vars *v) {
    count_use(v->owner->index, 0xF);
    if (func_0054BD48(v->owner->f26E4, 0xF) != 0) {
        Hero *owner = v->owner;

        count_level(owner->index, func_0054BD48(owner->f26E4, 0xF));
    }
}

/* Adds one to the hero's count of swings in the air. */
static __inline__ void count_air(s32 i, s32 kind) {
    if (i < 2) {
        hero_stats[i].f104[kind]++;
    }
}

/* Adds one to the hero's count of swings. */
static __inline__ void count_swing(s32 i, s32 kind) {
    if (i < 2) {
        hero_stats[i].f154[kind]++;
    }
}

/* Updates the hero's melee weapon for a frame: sets it up, runs its two states (held and swung), turns its tip, throws
   sparks where the tip touches something, and draws its trail. */
void func_L01_0044FEA0(Moby *moby) {
    Vars *v = moby->vars;
    Hero *owner;
    s32 fired = 0;
    s32 result;
    s32 slam;
    u8 info[0x50];
    vu0_q quad;

    if (v->child != 0) {
        v->child->f23 = moby->f23;
        if (moby->flags & 1) {
            v->child->flags |= 0x41;
        } else {
            v->child->flags &= 0xFFBE;
        }
    }
    if (v->owner != 0) {
        s32 n = func_005492C0(v->owner->f26E4, 0xF);

        if (n >= 98) {
            v->f37E = 2;
        } else if (n >= 9) {
            v->f37E = 1;
        }
    }
    if (moby->state == 0) {
        moby->scale = moby->cls->f24 * 1.75f;
        moby->f32 = moby->f30 = 0xFF;
        moby->flags |= 0x100;
        func_L01_00591BD8(moby, 1, 1);
        hero_find_moby_owner(moby, &v->owner);
        moby->parent = v->owner->moby;
        moby_attach_to_joint(v->owner->moby, moby, 0, 0);
        moby->flags &= 0xFFFD;
        v->f32C = func_005499E0(v->owner->f26E4, 0xF, 0, v->owner->f2FB0);
        v->f328 = 0;
        moby_update_bounds(moby);
        func_L01_0044FE10(moby);
        v->f334 = -1;
        func_004534E0((s32)&D_L01_00222C28, v->child->pos, v->f380, &D_L01_003A6910, v->f3D0, 0x20, v->f5D0);
        v->f310 = v->child->pos;
    }
    v->f338 = collision_ground_height(moby->parent->pos, 2, 0, 0.5f, 32.0f);
    owner = v->owner;
    result = func_00523BD8(owner, 0, 1, info);
    if (result == 4 && !func_L01_00626740(6, moby)) {
        v->f334 = func_004E2EF0(6, 0, moby);
    }
    if (result == 8) {
        s32 changed = owner->f266D != 0;

        if (changed) {
            if (D_L01_0021E8A4 == 1 && !is_other(changed)) {
                u8 level = info[0x28] / 10;

                if (level != 0 && func_0054BD48(owner->f26E4, 0xF) != level && func_0054B6F8(0xF, level) != 0) {
                    omega_mod_unlock(owner->f26E4, level, -1, 0xF);
                }
            } else {
                count_stats(v);
            }
        }
    }

    switch (moby->state) {
    case 1:
        if (once(moby)) {
            v->nextAnim = D_L01_003A6850;
            if (v->f374 >= 0) {
                func_00439550(v->f374, v->owner->f2F00);
                v->f374 = -1;
            }
            if (D_L01_0021E8A4 != 1) {
                if (flail_swing_hit) {
                    count_air(v->owner->index, 0xF);
                } else {
                    count_swing(v->owner->index, 0xF);
                }
            }
            flail_swing_hit = 0;
        }
        if ((D_002216B8 * 5 + 2) / 6 < moby->timer) {
            v->anim = D_L01_003A6850;
        }
        if (1.75f < v->f340) {
            math_approach(&v->f340, 1.75f, 0.16000001f);
            v->child->scale = v->child->cls->f24 * v->f340;
        }
        if (v->owner->state == 0x91 || v->owner->state == 0x14) {
            D_002216B8 = D_002216B0;
            func_L01_00591BD8(moby, 2, -1);
        }
        break;
    case 2:
        if (once(moby)) {
            v->nextAnim = D_L01_003A6870;
            if (v->owner->state == 0x14) {
                v->nextAnim = D_L01_003A68D0;
            }
            v->f329 = 0;
        }
        slam = 0x91;
        if (v->f340 < 5.5f) {
            math_approach(&v->f340, 5.5f, 0.14000002f);
            v->child->scale = v->child->cls->f24 * v->f340;
        }
        if (v->owner->state == slam) {
            void *p = v->nextAnim;

            if (p != D_L01_003A6870 && p != D_L01_003A6890 && p != D_L01_003A68B0) {
                v->nextAnim = D_L01_003A6870;
                moby->timer = 0;
            }
        }
        if (v->owner->moby->seq == 0x30 && v->anim != D_L01_003A6890) {
            v->anim = D_L01_003A6890;
            v->nextAnim = D_L01_003A6890;
        }
        if (v->owner->moby->seq == 0x32) {
            v->anim = D_L01_003A68F0;
            v->nextAnim = D_L01_003A68F0;
            func_004E0E88(&v->f334, moby, 3);
        } else {
            sound_stop_handle(v->f334);
        }
        if (v->owner->moby->seq == 0x33) {
            v->anim = D_L01_003A68B0;
            v->nextAnim = D_L01_003A68B0;
        } else {
            v->f329 = 0;
        }
        if (v->owner->moby->seq == 0x33 && v->owner->moby->frame < 8.0f) {
            v->f329 = 0;
        }
        if ((D_002216B8 * 5 + 2) / 6 < moby->timer) {
            v->anim = v->nextAnim;
        }
        if (v->owner->state != 0x91 && v->owner->state != 0x14) {
            D_002216B8 = D_002216B4;
            func_L01_00591BD8(moby, 1, -1);
        }
        break;
    }

    func_L01_004511A0(moby);
    if (func_L01_0055A550(&D_L01_00222C28, v->f380, 0.1f) != 0) {
        if (D_L01_0021E8A4 != 0 || D_L01_0021E8A8 != 1 || moby->state == 2) {
            func_00449A28(&D_L01_00222B98, func_L01_00452E98, moby);
        }
    }
    if (moby->state == 1 && (D_002216B8 * 5 + 2) / 6 < moby->timer) {
        moby_attach_to_joint(moby, v->child, 1, 0);
        if (D_L01_0021E8A4 == 1 && v->owner != 0 && v->owner->f2E34 != 0) {
            squeeze(v, v->owner);
        }
        func_0046D258(v->child, 0, &quad);
        if ((u32)(v->owner->moby->seq - 7) < 2 || v->owner->state == 0x7D) {
            if (game_frame_count > v->f348) {
                if (func_004426C8(&quad, 0.3f, 0, (s32)moby->parent) != 0) {
                    vu0_q up, away, sparks;

                    up = unit_of(D_L01_00242480.q);
                    away = unit_of(vu0_sub_xyz(D_L01_00242460.q, v->f310));
                    sparks = unit_of(vu0_add_xyz(vu0_scale_xyz(away, vu0_const_x(0x40400000)), up));
                    func_L01_0044FB28(D_L01_00242460.q, sparks);
                    fired = 1;
                    v->f310 = D_L01_00242460.q;
                }
            }
        }
    } else {
        vu0_q d;

        v->child->flags &= 0xFFBE;
        d = vu0_sub_xyz(v->child->pos, v->f100);
        if (v->owner->moby->seq == 0x2F) {
            d = vu0_sub_xyz(v->f100, v->fD0);
        }
        v->child->rot.f[1] = -func_00454208(length_xy(d), vec_z(d));
        v->child->rot.f[2] = func_00454208(vec_x(d), vec_y(d));
        euler_basis(v->child, v->child->rot.f);
        if (func_L00_005EACE0(&v->child->pos, &v->f130, 2, moby, 0) != 0) {
            Place pos, hit;
            vu0_q up;

            pos.q = owner->moby->pos;
            hit.q = D_L01_00242460.q;
            up = vu0_resize_at(&owner->moby->rows[2], 1.15f);
            pos.q = vu0_add_xyz(pos.q, up);
            if (coll_test_line(&pos.q, &v->f130, 2, moby, 0) != 0) {
                vu0_q diff = vu0_sub_xyz(v->child->pos, hit.q);

                if (0.1f < length_of(diff)) {
                    diff = vu0_resize_at(&diff, 0.1f);
                    v->child->pos = hit.q;
                    v->child->pos = vu0_add_xyz(v->child->pos, diff);
                }
            } else {
                v->child->pos = v->f130;
            }
        } else {
            v->child->pos = v->f130;
        }
        moby_update_bounds(v->child);
    }
    if (moby->state == 2) {
        v->f37C++;
        func_L01_00452098(moby);
    } else {
        v->f37C = 0;
        v->f32B = 0;
    }
    if (moby->state == 2) {
        func_L01_0055A620(&D_L01_00222C28, v->f380, 0x25);
    } else {
        func_L01_0055A620(&D_L01_00222C28, v->f380, 0x11);
    }
    D_L01_003A6910.f14 = v->f340 * 0.3f;
    D_L01_003A6910.f1C = v->f340 * 0.1f;
    if (v->f37E == 2) {
        u32 c = color_cycle_get(0x30);

        D_L01_003A6910.f10 = c;
        D_L01_003A6910.f18 = c & 0xFFFFFF;
    }
    if (moby->state == 2 && game_frame_count != D_002216C4) {
        func_L01_0055BAE8(&D_L01_00222C28, v->child->pos, v->f380);
        D_002216C4 = game_frame_count;
        if (func_L01_0055A550(&D_L01_00222C28, v->f380, 0.1f) != 0) {
            if (D_L01_0021E8A4 != 0 || D_L01_0021E8A8 != 1) {
                func_00449A28(&D_L01_00222B9C, func_L01_0044FDD8, moby);
            }
        }
    }
    if (fired) {
        if (v->f378 == -1) {
            v->f378 = func_004E2EF0(7, 4, moby);
        }
    } else if (v->f378 != -1 && v->f348 < game_frame_count) {
        sound_stop_handle(v->f378);
        v->f378 = -1;
    }
    if (moby->timer <= 0xFFFE) {
        moby->timer++;
    }
    v->f348 = game_frame_count;
}
