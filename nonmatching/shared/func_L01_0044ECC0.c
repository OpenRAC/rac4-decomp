/* Not matching yet: SIZE ours 4244 / disc 4424 (tools/try_func.py func_L01_0044ECC0 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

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
    u8 pad36[0x1E];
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
    u8 pad110[0x2500 - 0x110 - 0x44];
    u8 pad24BC[0x25CC - 0x24BC];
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
    u8 *pad2F00;          /* 0x2F00 */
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
    u8 pad0[0xF0];
    s32 fF0;
    u8 padF4[0x4C];
    s32 f140;
    u8 pad144[0x4C];
    s32 f190;
    u8 pad194[0x84];
    s32 f218[0x22];
} Stats;

extern s32 D_0021DDB8;
extern s32 D_0021E824;
extern s32 D_0021E828;
s32 D_00221600 = 0;
s32 D_00221604 = 0;
s32 D_00221608 = 0;
s32 D_00221614 = 0;
u8 D_00221620 = 0;
extern Stats D_0020B480[];
extern s32 D_00222A98;
extern s32 D_00222A9C;
extern s32 D_00222B28;
extern Vec D_00242360;
extern Vec D_00242380;
extern DrawParams D_003A6910;
extern u8 D_003A6850[];
extern u8 D_003A6870[];
extern u8 D_003A6890[];
extern u8 D_003A68B0[];
extern u8 D_003A68D0[];
extern u8 D_003A68F0[];

extern void func_00438F58(s32, void *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004420A0(vu0_q *, f32, s32, s32);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_00452CB8(s32 a0, vu0_q v, u8 *p, DrawParams *q, u8 *r, s32 b, u8 *c);
extern f32 func_004539F0(f32 x, f32 y);
extern void func_0046C978(void *, s32, void *);
extern void func_004706F0(void *);
extern void func_00473A88(void *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern f32 func_004757A0(f32 *, f32, f32);
extern void func_00479820(void *, void *, s32, s32);
extern s32 func_0047ED10(s32);
extern void func_004DFF28(s32 *, void *, s32);
extern void func_004E1AE8(s32);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_00510E28(void *, Hero **);
extern s32 func_005229E0(Hero *, s32, s32, u8 *);
extern s32 func_00547D58(s32, s32);
extern f32 func_00548478(s32, s32, s32, s32);
extern void func_00549DC0(s32, s32, s32, s32);
extern s32 func_0054A190(s32, s32);
extern u8 func_0054A7E0(s32, s32);
extern s32 func_L00_005E8330(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_L01_0044E978(vu0_q, vu0_q);
extern void func_L01_0044EBF8(void *);
extern void func_L01_0044FE10(void *);
extern void func_L01_0044FF78(void *);
extern void func_L01_00450E28(void *);
extern void func_L01_00451C30(void *);
extern void func_L01_00558F50(void *, vu0_q, void *);
extern s32 func_L01_0055A550(void *, void *, f32);
extern void func_L01_0055A620(void *, void *, s32);
extern s32 func_L01_00626740(s32, void *);

static __inline__ s32 once(Moby *moby) {
    if ((moby->once ^ 1) & 1) {
        moby->once |= 1;
        return 1;
    }
    return 0;
}

/* x * v.x + y * v.y + z * v.z */
static __inline__ vu0_q transform3(vu0_q v, vu0_q x, vu0_q y, vu0_q z) {
    vu0_q r;
    __asm__("vmulax.xyzw ACC, %1, %4x\n\tvmadday.xyzw ACC, %2, %4y\n\tvmaddz.xyzw %0, %3, %4z"
            : "=j"(r) : "j"(x), "j"(y), "j"(z), "j"(v));
    return r;
}

/* rows applied to a position, keeping its w */
static __inline__ vu0_q transform_point3(vu0_q v, vu0_q x, vu0_q y, vu0_q z) {
    vu0_q r;
    __asm__("vmulax.xyzw ACC, %1, %4x\n\tvmadday.xyzw ACC, %2, %4y\n\tvmaddaz.xyzw ACC, %3, %4z\n\tvmaddw.xyzw %0, $vf0, %4w"
            : "=j"(r) : "j"(x), "j"(y), "j"(z), "j"(v));
    return r;
}

static __inline__ void sin_cos(f32 angle, f32 *out) {
    vu0_q v = vu0_mp_c60(angle);
    out[0] = vec_x(v);
    out[1] = vec_y(v);
}

static __inline__ void euler_matrix(Moby *moby) {
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc;

    sin_cos(moby->rot.f[0], t);
    sa = t[0];
    ca = t[1];
    sin_cos(moby->rot.f[1], t);
    sb = t[0];
    cb = t[1];
    sin_cos(moby->rot.f[2], t);
    sc = t[0];
    cc = t[1];
    moby->rows[1] = vu0_pack(vu0_pair(vu0_word(sa * sb * cc - ca * sc), vu0_word(ca * cc + sa * sb * sc)),
                             vu0_pair(vu0_word(sa * cb), 0));
    moby->rows[2] = vu0_pack(vu0_pair(vu0_word(ca * sb * cc + sa * sc), vu0_word(ca * sb * sc - cc * sa)),
                             vu0_pair(vu0_word(ca * cb), 0));
    moby->rows[0] = vu0_pack(vu0_pair(vu0_word(cb * cc), vu0_word(cb * sc)), vu0_pair(vu0_word(-sb), 0));
}

static __inline__ void normalize(vu0_q *v) {
    vu0_q saved, cleared;
    vu0_q sum = vu0_sum_xyz(vu0_square(*v), vu0_ones());

    vu0_unit_direction(v, &saved, &cleared, sum, *v);
}

static __inline__ void count_stats(Vars *v) {
    s32 i = v->owner->index;

    if (i < 2) {
        D_0020B480[i].fF0++;
    }
    if (func_0054A7E0(v->owner->f26E4, 0xF) != 0) {
        Hero *owner = v->owner;
        s32 n = func_0054A7E0(owner->f26E4, 0xF);

        i = owner->index;
        if (i < 2) {
            D_0020B480[i].f218[n]++;
        }
    }
}

/* Update the hero's held weapon object: follow the hero, run its two states and draw its effects. */
void func_L01_0044ECC0(Moby *moby)
{
    Vars *v = moby->vars;
    Hero *owner;
    Moby *child;
    s32 fired = 0;
    s32 result;
    u8 info[0x50];
    Vec quad;

    if (v->child != 0) {
        v->child->f23 = moby->f23;
        if (moby->flags & 1) {
            v->child->flags |= 0x41;
        } else {
            v->child->flags &= 0xFFBE;
        }
    }
    if (v->owner != 0) {
        s32 n = func_00547D58(v->owner->f26E4, 0xF);

        if (n >= 98) {
            v->f37E = 2;
        } else if (n >= 9) {
            v->f37E = 1;
        }
    }
    if (moby->state == 0) {
        moby->f32 = 0xFF;
        moby->f30 = 0xFF;
        moby->scale = moby->cls->f24 * 1.75f;
        moby->flags |= 0x100;
        func_00473A88(moby, 1, 1);
        func_00510E28(moby, &v->owner);
        moby->parent = v->owner->moby;
        func_00479820(v->owner->moby, moby, 0, 0);
        moby->flags &= 0xFFFD;
        v->f32C = func_00548478(v->owner->f26E4, 0xF, 0, v->owner->f2FB0);
        v->f328 = 0;
        func_004706F0(moby);
        func_L01_0044FE10(moby);
        v->f334 = -1;
        func_00452CB8((s32)&D_00222B28, v->child->pos, v->f380, &D_003A6910, v->f3D0, 0x20, v->f5D0);
        v->f310 = v->child->pos;
    }
    v->f338 = func_00473FE8(moby->parent->pos, 2, 0, 0.5f, 32.0f);
    owner = v->owner;
    result = func_005229E0(owner, 0, 1, info);
    if (result == 4 && !func_L01_00626740(6, moby)) {
        v->f334 = func_004E1F90(6, 0, moby);
    }
    if (result == 8) {
        s32 alt = owner->f266D != 0;

        if (alt) {
            if (D_0021E824 != 1 || alt) {
                count_stats(v);
            } else {
                u8 ammo = info[0x28] / 10;

                if (ammo != 0 && func_0054A7E0(owner->f26E4, 0xF) != ammo && func_0054A190(0xF, ammo) != 0) {
                    func_00549DC0(owner->f26E4, ammo, -1, 0xF);
                }
            }
        }
    }

    switch (moby->state) {
    case 1:
        if (once(moby)) {
            v->nextAnim = D_003A6850;
            if (v->f374 >= 0) {
                func_00438F58(v->f374, v->owner->pad2F00);
                v->f374 = -1;
            }
            if (D_0021E824 != 1) {
                if (D_00221620) {
                    s32 i = v->owner->index;

                    if (i < 2) {
                        D_0020B480[i].f140++;
                    }
                } else {
                    s32 i = v->owner->index;

                    if (i < 2) {
                        D_0020B480[i].f190++;
                    }
                }
            }
            D_00221620 = 0;
        }
        if (D_00221608 < moby->timer) {
            v->anim = D_003A6850;
        }
        if (1.75f < v->f340) {
            func_004757A0(&v->f340, 1.75f, 0.13333334f);
            v->child->scale = v->child->cls->f24 * v->f340;
        }
        if (v->owner->state == 0x91 || v->owner->state == 0x14) {
            func_00473A88(moby, 2, -1);
            D_00221608 = D_00221600;
        }
        break;
    case 2:
        if (once(moby)) {
            v->nextAnim = D_003A6870;
            if (v->owner->state == 0x14) {
                v->nextAnim = D_003A68D0;
            }
            v->f329 = 0;
        }
        if (v->f340 < 5.5f) {
            func_004757A0(&v->f340, 5.5f, 0.11666667f);
            v->child->scale = v->child->cls->f24 * v->f340;
        }
        if (v->owner->state == 0x91) {
            void *p = v->nextAnim;

            if (p != D_003A6870 && p != D_003A6890 && p != D_003A68B0) {
                v->nextAnim = D_003A6870;
                moby->timer = 0;
            }
        }
        if (v->owner->moby->seq == 0x30 && v->anim != D_003A6890) {
            v->nextAnim = D_003A6890;
            v->anim = D_003A6890;
        }
        if (v->owner->moby->seq == 0x32) {
            v->nextAnim = D_003A68F0;
            v->anim = D_003A68F0;
            func_004DFF28(&v->f334, moby, 3);
        } else {
            func_004E1AE8(v->f334);
        }
        if (v->owner->moby->seq == 0x33) {
            v->nextAnim = D_003A68B0;
            v->anim = D_003A68B0;
        } else {
            v->f329 = 0;
        }
        if (v->owner->moby->seq == 0x33 && *(f32 *)((u8 *)v->owner->moby + 0x44) < 8.0f) {
            v->f329 = 0;
        }
        if (D_00221608 < moby->timer) {
            v->anim = v->nextAnim;
        }
        if (v->owner->state != 0x91 && v->owner->state != 0x14) {
            func_00473A88(moby, 1, -1);
            D_00221608 = D_00221604;
        }
        break;
    }

    func_L01_0044FF78(moby);
    if (func_L01_0055A550(&D_00222B28, v->f380, 0.1f) != 0) {
        if (D_0021E824 != 0 || D_0021E828 != 1 || moby->state == 2) {
            func_004493E8(&D_00222A98, func_L01_00451C30, moby);
        }
    }
    if (moby->state == 1 && D_00221608 < moby->timer) {
        vu0_q ax, ay, az;
        vu0_q r0, r1, r2;

        func_00479820(moby, v->child, 1, 0);
        if (D_0021E824 == 1 && v->owner != 0 && v->owner->f2E34 != 0) {
            Vec size;

            az = vu0_rotated_axis();
            ay = vu0_rotate_lanes(az);
            ax = vu0_rotate_lanes(ay);
            owner = v->owner;
            size.q = owner->scale.q;
            size.f[0] = size.f[0] > 0.0001f ? size.f[0] : 0.0001f;
            size.f[1] = size.f[1] > 0.0001f ? size.f[1] : 0.0001f;
            size.f[2] = size.f[2] > 0.0001f ? size.f[2] : 0.0001f;
            ax = vu0_resize_at(&ax, size.f[0]);
            ay = vu0_resize_at(&ay, size.f[1]);
            az = vu0_resize_at(&az, size.f[2]);
            r0 = transform3(owner->m60[0], ax, ay, az);
            r1 = transform3(owner->m60[1], ax, ay, az);
            r2 = transform3(owner->m60[2], ax, ay, az);
            r0 = transform3(r0, owner->m20[0], owner->m20[1], owner->m20[2]);
            r1 = transform3(r1, owner->m20[0], owner->m20[1], owner->m20[2]);
            r2 = transform3(r2, owner->m20[0], owner->m20[1], owner->m20[2]);
            child = v->child;
            child->rows[0] = transform3(child->rows[0], r0, r1, r2);
            child->rows[1] = transform3(child->rows[1], r0, r1, r2);
            child->rows[2] = transform3(child->rows[2], r0, r1, r2);
            v->child->pos = vu0_add_xyz(transform_point3(vu0_sub_xyz(v->child->pos, owner->pos), r0, r1, r2), owner->pos);
        }
        func_0046C978(v->child, 0, &quad);
        owner = v->owner;
        if ((u32)(owner->moby->seq - 7) < 2 || owner->state == 0x7D) {
            if (v->f348 < D_0021DDB8) {
                if (func_004420A0(&quad.q, 0.3f, 0, (s32)moby->parent) != 0) {
                    Vec dir, aim, out;

                    dir.q = D_00242380.q;
                    normalize(&dir.q);
                    aim.q = vu0_sub_xyz(D_00242360.q, v->f310);
                    normalize(&aim.q);
                    out.q = vu0_add_xyz(vu0_scale_f(aim.q, 3.0f), dir.q);
                    normalize(&out.q);
                    func_L01_0044E978(D_00242360.q, out.q);
                    fired = 1;
                    v->f310 = D_00242360.q;
                }
            }
        }
    } else {
        Vec d;
        f32 len;

        v->child->flags &= 0xFFBE;
        d.q = vu0_sub_xyz(v->child->pos, v->f100);
        if (v->owner->moby->seq == 0x2F) {
            d.q = vu0_sub_xyz(v->f100, v->fD0);
        }
        len = vec_x(d.q) * vec_x(d.q) + vec_y(d.q) * vec_y(d.q);
        v->child->rot.f[1] = -func_004539F0(__builtin_sqrtf(len), vec_z(d.q));
        v->child->rot.f[2] = func_004539F0(vec_x(d.q), vec_y(d.q));
        euler_matrix(v->child);
        if (func_L00_005E8330(&v->child->pos, &v->f130, 2, moby, 0) != 0) {
            Vec pos, vel, up;

            pos.q = owner->moby->pos;
            vel.q = D_00242360.q;
            up.q = owner->moby->rows[2]; up.q = vu0_resize_at(&up.q, 1.15f);
            pos.q = vu0_add_xyz(pos.q, up.q);
            if (func_00441088(&pos.q, &v->f130, 2, moby, 0) != 0) {
                Vec diff;
                f32 dist;

                diff.q = vu0_sub_xyz(v->child->pos, vel.q);
                dist = vec_x(diff.q) * vec_x(diff.q) + vec_y(diff.q) * vec_y(diff.q) + vec_z(diff.q) * vec_z(diff.q);
                dist = __builtin_sqrtf(dist);
                if (0.1f < dist) {
                    v->child->pos = vel.q;
                    v->child->pos = vu0_add_xyz(v->child->pos, ({ vu0_q t_ = diff.q; t_ = vu0_resize_at(&t_, 0.1f); t_; }));
                }
            } else {
                v->child->pos = v->f130;
            }
        } else {
            v->child->pos = v->f130;
        }
        func_004706F0(v->child);
    }
    if (moby->state == 2) {
        v->f37C++;
        func_L01_00450E28(moby);
    } else {
        v->f37C = 0;
        v->f32B = 0;
    }
    if (moby->state == 2) {
        func_L01_0055A620(&D_00222B28, v->f380, 0x2D);
    } else {
        func_L01_0055A620(&D_00222B28, v->f380, 0x14);
    }
    D_003A6910.f14 = v->f340 * 0.3f;
    D_003A6910.f1C = v->f340 * 0.1f;
    if (v->f37E == 2) {
        u32 c = func_0047ED10(0x30);

        D_003A6910.f10 = c;
        D_003A6910.f18 = c & 0xFFFFFF;
    }
    if (moby->state == 2 && D_0021DDB8 != D_00221614) {
        func_L01_00558F50(&D_00222B28, v->child->pos, v->f380);
        D_00221614 = D_0021DDB8;
        if (func_L01_0055A550(&D_00222B28, v->f380, 0.1f) != 0) {
            if (D_0021E824 != 0 || D_0021E828 != 1) {
                func_004493E8(&D_00222A9C, func_L01_0044EBF8, moby);
            }
        }
    }
    if (fired) {
        if (v->f378 == -1) {
            v->f378 = func_004E1F90(7, 4, moby);
        }
    } else if (v->f378 != -1 && v->f348 < D_0021DDB8) {
        func_004E1AE8(v->f378);
        v->f378 = -1;
    }
    if (moby->timer <= 0xFFFE) {
        moby->timer++;
    }
    v->f348 = D_0021DDB8;
}
