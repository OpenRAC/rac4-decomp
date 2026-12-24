/* Not matching yet: BYTES 47/1372 (tools/try_func.py func_L00_006BF300 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x34];
    void (*f34)(Hero *);
    u8 pad38[0x3C - 0x38];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroOps;

typedef struct {
    u8 pad00[0xBC];
    s16 kind;
} Moby;

struct Hero {
    u8 pad0000[0x14];
    HeroOps *ops;
    u8 pad0018[0x20 - 0x18];
    vu0_q basis[4];
    vu0_q inverse[4];
    vu0_q position;
    f32 angle[4];
    u8 pad00C0[0xF0 - 0xC0];
    vu0_q middle;
    u8 pad0100[0x110 - 0x100];
    vu0_q last_position;
    u8 pad0120[0x1E0 - 0x120];
    vu0_q f1E0;
    u8 pad01F0[0x210 - 0x1F0];
    s32 f210;
    u8 pad0214[0x226 - 0x214];
    u8 f226;
    u8 pad0227[0x5F4 - 0x227];
    s16 f5F4;
    u8 pad05F6[0x25CC - 0x5F6];
    s32 state;
    u8 pad25D0[0x25D8 - 0x25D0];
    s32 f25D8;
    u8 pad25DC[0x2659 - 0x25DC];
    u8 f2659;
    u8 pad265A[0x266D - 0x265A];
    u8 local;
    u8 pad266E[0x2672 - 0x266E];
    u8 f2672;
    u8 pad2673[0x28F0 - 0x2673];
    f32 yaw[32];
    u8 pad2970[0x2C70 - 0x2970];
    s32 yaw_index;
    s32 yaw_count;
    u8 pad2C78[0x2E20 - 0x2C78];
    s32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    void *moby;
    s32 f2EF4;
    u8 pad2EF8[0x2FCB - 0x2EF8];
    u8 f2FCB;
};

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Coll;

extern void func_L00_005F4640(void);
extern void func_L00_005F4638(void);
extern void func_L00_0059BB68(s32);
extern void func_L00_0059BB40(s32);
extern s32 func_L00_006CD380(Hero *);
extern void func_0051DBF8(Hero *);
extern void func_L00_006D1B48(Hero *);
extern void func_L00_006BECA0(Hero *, s32);
extern void func_L00_006C7D50(Hero *);
extern void func_L00_006C81E0(Hero *);
extern s32 func_00521358(Hero *, s32, s32);
extern s32 func_L00_005E8330(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004776D8(Moby *);
extern void func_L00_005E85D0(Moby *, void *, s32, f32, vu0_q);
extern void func_00415F40(Moby *, Hero *, s32);
extern s32 D_0021E6B4;
extern u8 D_002204C7[];
extern Coll D_0023EB40;

static __inline__ void euler_basis(Hero *hero, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    hero->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    hero->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    hero->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q axis_w(void) {
    vu0_q v;

    __asm__("vmove.xyzw %0, $vf0" : "=j"(v));
    return v;
}

static __inline__ void identity(Hero *hero) {
    vu0_q w = axis_w();
    vu0_q z = vu0_rotate_lanes(w);
    vu0_q y = vu0_rotate_lanes(z);
    vu0_q x = vu0_rotate_lanes(y);

    hero->inverse[3] = w;
    hero->inverse[0] = x;
    hero->inverse[1] = y;
    hero->inverse[2] = z;
}

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    vu0_q w = vu0_axis_w();

    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = w;
}

static __inline__ vu0_q low_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextlw %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ vu0_q high_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextuw %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ vu0_q upper(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ void transpose(vu0_q *m) {
    vu0_q a = m[0], b = m[1], c = m[2], d = m[3];
    vu0_q ab, cd, ab2, cd2;

    cd = low_pair(d, c);
    ab = low_pair(b, a);
    cd2 = high_pair(d, c);
    ab2 = high_pair(b, a);
    m[0] = pcpyld_asm(cd, ab);
    m[1] = upper(cd, ab);
    m[2] = pcpyld_asm(cd2, ab2);
    m[3] = upper(cd2, ab2);
}

/* Updates one hero for a frame: runs his state, keeps his trail of turns, rebuilds his matrix and its inverse,
 * and kills a hero of this machine whose way since the last frame goes through a wall. */
void func_L00_006BF300(Hero *hero) {
    vu0_q old;

    func_L00_005F4640();
    if (hero->local != 0) {
        func_L00_0059BB68(hero->ops->f4C(hero));
    }
    if (D_0021E6B4 != 1 || D_002204C7[0] == 0 || hero->f2672 == 0) {
        hero->last_position = hero->position;
    }
    if (hero->state == 0x10) {
        hero->f5F4 = 0;
    }
    hero->f2659 = func_L00_006CD380(hero);
    hero->f210 = 0;
    if (D_0021E6B4 != 1 || D_002204C7[0] == 0 || hero->f2672 == 0 || hero->state == 0x14 || hero->state == 0x13 || hero->state == 0x91) {
        hero->ops->f34(hero);
    } else if (hero->state == 7 || hero->state == 0x83 || hero->state == 0x12 || hero->state == 0x69 ||
               hero->state == 0x38 || hero->state == 9 || hero->state == 0x70 || hero->state == 0xA ||
               hero->state == 0x10 || hero->state == 0x1B || hero->state == 0x11 || hero->state == 0xD ||
               hero->state == 0xE || hero->state == 0xB || hero->state == 0xC || hero->state == 0xF ||
               hero->state == 0x67) {
        func_0051DBF8(hero);
    }
    if (hero->local != 0) {
        old = hero->middle;
    }
    hero->yaw[hero->yaw_index] = hero->angle[2];
    hero->yaw_index = (hero->yaw_index + 1) % 32;
    hero->yaw_count = MIN(hero->yaw_count + 1, 32);
    func_L00_006D1B48(hero);
    euler_basis(hero, hero->angle);
    vu0_store_axis3(hero->basis);
    identity(hero);
    copy_rows(hero->inverse, hero->basis);
    transpose(hero->inverse);
    func_L00_006BECA0(hero, 0);
    func_L00_006C7D50(hero);
    func_L00_006C81E0(hero);
    if (hero->local != 0) {
        if ((hero->f226 != 0 || hero->f2FCB != 0) && hero->f2EF4 == 0 && func_00521358(hero, 0, 0) != 0 &&
            hero->f25D8 != 0x98 && func_L00_005E8330(&old, &hero->middle, 2, hero->moby, 0) != 0) {
            if (D_0023EB40.moby != 0 && (func_004776D8(D_0023EB40.moby) != 0 || D_0023EB40.moby->kind == 0x2554 ||
                                         D_0023EB40.moby->kind == 0x2555 || D_0023EB40.moby->kind == 0x2556 ||
                                         D_0023EB40.moby->kind == 0x2557)) {
                func_L00_005E85D0(D_0023EB40.moby, hero->moby, 1, 50.0f, hero->f1E0);
            } else if (D_0023EB40.moby != 0 && D_0023EB40.moby->kind == 0x1099) {
                func_00415F40(D_0023EB40.moby, hero, 0);
            } else if (D_0021E6B4 == 1 || D_0023EB40.moby == 0) {
                hero->f2E20 = 0;
                hero->ops->f3C(hero, 0x76, 0, 0, 0);
                hero->ops->f3C(hero, 0x39, 1, 1, 1);
            }
        }
        func_L00_0059BB40(hero->ops->f4C(hero));
    }
    func_L00_005F4638();
}
