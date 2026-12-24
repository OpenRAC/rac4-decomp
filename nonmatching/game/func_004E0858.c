/* Not matching yet: BYTES 152/4384 (tools/try_func.py func_004E0858 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    s16 s1A;
    s32 s1C;
} SoundDef;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;                  /* 0x10 */
    u8 b20;                     /* 0x20 */
    u8 pad21[0xC0 - 0x21];
    vu0_q mtx[3];               /* 0xC0 */
} SoundMoby;

typedef struct {
    u32 handle;                 /* 0x00 */
    SoundDef *info;             /* 0x04 */
    s32 pad08;
    s16 vol;                    /* 0x0C */
    u16 occ_index;              /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 b13;                     /* 0x13 */
    s32 s14;                    /* 0x14 */
    s32 s18;                    /* 0x18 */
    SoundMoby *moby;            /* 0x1C */
    vu0_q pos;                  /* 0x20 */
    vu0_q offs;                 /* 0x30 */
    s32 s40;                    /* 0x40 */
    u8 pad44[0xC];
    s32 timer;                  /* 0x50 */
    s32 flags;                  /* 0x54 */
    s16 s58;                    /* 0x58 */
    s16 s5A;                    /* 0x5A */
    u8 occ_history[36];         /* 0x5C */
} SoundSlot;

typedef struct {
    s32 vol[8];                 /* 0x00 */
    s32 prev[8];                /* 0x20 */
    u8 b40, b41, b42, b43;      /* 0x40 */
    s32 s44;                    /* 0x44 */
    s32 ring_i;                 /* 0x48 */
    s32 pad4C;
    vu0_q ring[4];              /* 0x50 */
    s32 tbl90[132];             /* 0x90 */
    s32 sA8;                    /* 0x2A0 */
    s16 sAC;                    /* 0x2A4 */
    s16 sAE;                    /* 0x2A6 */
    s32 pad2A8;
    s32 sB4;                    /* 0x2AC */
    u8 pad2B0[0x10];
    SoundSlot slots[52];        /* 0x2C0 */
    vu0_q vecs[6];              /* 0x1CC0 */
    s32 f1D20;                  /* 0x1D20 */
} SoundState;

typedef struct {
    u8 pad0[0x190];
    vu0_q velocity;             /* 0x190 */
} Hero;

typedef struct {
    s32 x0, x4, x8, xC, x10;
} Rev;

extern SoundState D_001D2200;
extern vu0_q D_00229BC0;
extern vu0_q D_0021FCD0;
extern s32 D_002214D0;
extern s32 D_0021EDD4;
extern s32 D_0022A0E0;
extern u8 *D_003367B8[];
extern f32 D_0021DE04;
extern s32 D_0021DE10;
extern s32 D_0021DDB4;
extern u8 D_0021EE18;
extern s32 D_0021EDA0;
extern s32 D_0021DDB8;

extern s32 func_00157F98(void);
extern void func_004E04E0(void);
extern void func_0048A498(void *, f32);
extern void func_001595F8(s32, s32, s32, s32, s32);
extern s32 func_00159670(s32, s32, s32, s32);
extern void func_004DFFA0(vu0_q *, vu0_q *);
extern Hero *func_00510BE8(s32);
extern void func_001585F8(s32, s32);
extern void func_00158630(s32, Rev *);
extern void func_00453608(void *, s32, s32);
extern s32 func_004534D0(s32 *);
extern s32 func_004E0248(SoundSlot *, vu0_q *, vu0_q *, s32);
extern s32 func_004E0058(SoundSlot *, vu0_q *, vu0_q *);
extern s32 func_004E02C0(SoundSlot *, vu0_q *);
extern s32 func_004538F8(u8 *, s32);
extern void func_001587E0(s32);
extern void func_00158920(s32, void *, void *);
extern s32 func_00159988(s32);
extern void func_001589A8(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_00158780(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_004E24A0(s32, s64);
extern void func_004E2458(s32, s64);
extern void func_00489740(void);
extern void func_00439410(void);
extern void func_00439B28(void);

static __inline__ vu0_q sum_apart(vu0_q square, vu0_q ones) {
    vu0_q r;
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %2, %1z" : "=&j"(r) : "j"(square), "j"(ones));
    return r;
}

static __inline__ vu0_q vu0_sum_acc_xyz(vu0_q v, vu0_q ones) {
    vu0_q sum;
    s32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(v), "l"(acc));
    return sum;
}

static __inline__ vu0_q vu0_scale_q_xyz(vu0_q v) {
    __asm__("vmulq.xyz %0, %0, Q" : "+j"(v));
    return v;
}

static __inline__ vu0_q vu0_sum_into2(vu0_q square, vu0_q ones) {
    vu0_q r;
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %2, %1z" : "=j"(r) : "j"(square), "j"(ones));
    return r;
}

static __inline__ vu0_q sum_acc_t(vu0_q v, vu0_q ones) {
    s32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %0, %1z" : "+j"(ones) : "j"(v), "l"(acc));
    return ones;
}

static __inline__ vu0_q sum_ld(vu0_q v, vu0_q ones) {
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(ones) : "j"(v));
    return ones;
}

static __inline__ vu0_q vu0_unit_read_first(vu0_q v) {
    vu0_q saved[2];
    vu0_q r;
    vu0_q sum = vu0_sum_scheduled_xyz(vu0_mul(v, v), vu0_ones());
    vu0_q *unit = &r;
    s32 bits;

    r = v;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum), "m"(saved[0]), "r"(bits));
    if (bits) {
        __asm__("vwaitq" : : );
        *unit = vu0_scale_q_xyz(*unit);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        r = zero;
    }
    return r;
}

static __inline__ f32 sqrt_len(vu0_q sum) {
    vu0_q saved[2], *second = &saved[1];
    vu0_q root;
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(*saved) : "j"(sum));
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    *second = root;
    return vu0_read_x(root);
}

/* sqrt_len with the wait in the same block, for the call sites inside a loop. */
static __inline__ f32 sqrt_len_joined(vu0_q sum) {
    vu0_q saved[2], *second = &saved[1];
    vu0_q root;
    s32 q;
    *saved = sum;
    __asm__ __volatile__("vsqrt Q, %1x\n\tvwaitq" : "=l"(q) : "j"(*saved));
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "l"(q));
    *second = root;
    return vu0_read_x(root);
}

static __inline__ vu0_q sum_into(vu0_q square, vu0_q ones) {
    vu0_q r;
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %2, %1z" : "=j"(r) : "j"(square), "j"(ones));
    return r;
}

static __inline__ s32 closer(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static __inline__ vu0_q rotate3(vu0_q v, vu0_q x, vu0_q y, const vu0_q *z) {
    __asm__("vmulax.xyzw ACC, %0, %2x\n\tlqc2 %0, %3\n\tvmadday.xyzw ACC, %1, %2y\n\tvmaddaz.xyzw ACC, %0, %2z\n\tvmaddw.xyzw %0, $vf0, %2w"
            : "+&j"(x), "+&j"(y) : "j"(v), "m"(*z));
    return x;
}

static __inline__ vu0_q rotate_by_matrix(vu0_q v, const vu0_q *mtx) {
    return rotate3(v, mtx[0], mtx[1], &mtx[2]);
}

static __inline__ vu0_q sub_z(vu0_q v, vu0_q f) {
    __asm__("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(f));
    return v;
}

static __inline__ vu0_q add_z(vu0_q v, vu0_q f) {
    __asm__("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(f));
    return v;
}

static __inline__ void copy(vu0_q *d, vu0_q *a) {
    *d = *a;
}

static __inline__ void turn(vu0_q *d, vu0_q *a, vu0_q *m) {
    *d = vu0_turn(*a, m);
}

static __inline__ void add_ab(vu0_q *d, vu0_q *a, vu0_q *b) {
    *d = vu0_add_xyz(*a, *b);
}

static __inline__ void f32_z(vu0_q *d, s32 dir) {
    *d = sub_z(*d, vu0_lit_x(1.0f));
}

static __inline__ void f32_z2(vu0_q *d, s32 dir) {
    *d = add_z(*d, vu0_lit_x(1.0f));
}

static __inline__ void sub_ab(vu0_q *d, vu0_q *a, vu0_q *b) {
    *d = vu0_sub_xyz(*a, *b);
}

static __inline__ void sub_ba(vu0_q *d, vu0_q *a, vu0_q *b) {
    vu0_q from = *b;
    *d = vu0_sub_xyz(*a, from);
}

static __inline__ void scale_by(vu0_q *d, vu0_q *a, f32 f) {
    *d = vu0_scale_xyz(*a, vu0_float_x(f));
}

static __inline__ void scale_by2(vu0_q *a, f32 f) {
    vu0_q v = *a;
    *a = vu0_scale_xyz(v, vu0_float_x(f));
}

static __inline__ vu0_q scale_by3(vu0_q a, f32 f) {
    return vu0_scale_xyz(a, vu0_float_x(f));
}

static __inline__ vu0_q scale_by4(f32 f, vu0_q a) {
    return vu0_scale_xyz(a, vu0_float_x(f));
}

static __inline__ vu0_q div_by(vu0_q v, f32 f) {
    vu0_q k; f = 1.0f / f; __asm__("move %0, %1" : "=r"(k) : "r"(f)); __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(k)); return v;
}

static __inline__ vu0_q sum3(vu0_q v) {
    vu0_q ones = vu0_ones();
    vu0_q sum;
    s32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(v), "l"(acc));
    return sum;
}

static __inline__ vu0_q sum4(vu0_q a, vu0_q b) {
    vu0_q v = vu0_mul(a, b);
    vu0_q ones = vu0_ones();
    vu0_q sum;
    s32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(v), "l"(acc));
    return sum;
}

static __inline__ void unit(vu0_q *v) {
    vu0_q saved[2];
    vu0_q sum = sum3(vu0_mul(*v, *v));
    s32 bits;

    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum), "m"(saved[0]), "r"(bits));
    if (bits) {
        __asm__("vwaitq" : : );
        *v = vu0_scale_q_xyz(*v);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        *v = zero;
    }
}

static __inline__ void unit2(vu0_q *d, vu0_q *a) {
    *d = vu0_unit_read_first(*a);
}

static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q part[1], saved = sum4(a, b);
    part[0] = saved;
    return vu0_read_x(saved);
}

static __inline__ void reverb(s32 core, s32 a, s32 b, s32 c, s32 d, s32 e) {
    Rev r;
    r.x0 = a;
    r.x4 = b;
    r.x8 = c;
    r.xC = d;
    r.x10 = e;
    func_00158630(core, &r);
}

static __inline__ f32 dot_p(vu0_q *a, vu0_q *b) {
    return dot_xyz(*a, *b);
}

static __inline__ s32 is_wet(void) {
    if (D_0022A0E0 != 0) {
        return 1;
    }
    return 0;
}

static __inline__ s32 closer2(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static __inline__ s64 level_muted(void) {
    s32 muted = 0;
    if (D_0021DE10 == 0 || D_0021DE10 >= 0x28) {
        muted = 1;
    }
    return muted;
}

/* Per-frame sound update: reverb and group volumes and fades, the listener's velocity, then each of the
   52 slots' position, distance volume, occlusion and pitch, sent to the sound driver. */
s32 func_004E0858(void) {
    vu0_q probe;
    vu0_q to_listener;
    s32 i;
    s32 dampened = 0;
    vu0_q velocity;
    f32 water;
    SoundSlot *slots = D_001D2200.slots;

    if (D_0021EDD4 != 1) {
        dampened = is_wet();
    }
    water = 0.0f;
    if (dampened) {
        water = *(f32 *)(D_003367B8[0] + 0x2E0);
    }
    func_00157F98();
    func_004E04E0();
    func_0048A498(&D_002214D0, D_0021DE04);
    {
        u8 reverb_flags = D_001D2200.b43;
        if (reverb_flags & 8) {
            func_001595F8(2, 0, 0, 0, 0);
        } else if (reverb_flags & 0x13) {
            func_001595F8(2, D_001D2200.b40, D_001D2200.sB4, D_001D2200.b41, D_001D2200.b42);
        } else if (reverb_flags & 4) {
            func_00159670(2, D_001D2200.sB4, 0xC, 3);
        }
    }
    D_001D2200.b43 = 0;
    if (!(D_0021EDD4 != 0 && level_muted()) && (D_0021DDB4 == 0 || D_0021DDB4 == 2) && D_0021EE18 == 0) {
        func_004DFFA0(&probe, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        Hero *hero;
        vu0_q delta;
        n = 0;
        velocity = 0;
        h = D_001D2200.ring_i + 1;
        h %= 4;
        D_001D2200.ring_i = h;
        D_001D2200.ring[h] = D_00229BC0;
        base = 0.0f;
        hero = func_00510BE8(0);
        if (hero != 0) {
            base = sqrt_len(vu0_dot_xyz(hero->velocity, hero->velocity));
        }
        j = D_001D2200.ring_i;
        k = (j + 3) % 4;
        while (k != D_001D2200.ring_i) {
            f32 len;
            vu0_q from = D_001D2200.ring[k];
            delta = vu0_sub_xyz(D_001D2200.ring[j], from);
            len = sqrt_len_joined(sum3(vu0_square(delta)));
            if (!closer2(len, base + 1.0f)) {
                break;
            }
            j = k;
            velocity = vu0_add_xyz(velocity, delta);
            k = (j + 3) % 4;
            n++;
        }
        if (n >= 2) {
            velocity = div_by(velocity, n);
        
        }
    }
    if (D_0021EDA0 != 0 || D_001D2200.sAC > 0) {
        f32 div = 1.0f;
        f32 v = D_001D2200.vol[0];
        s32 r;
        if (D_0021EDA0 == 0) {
            if (D_001D2200.sAC == 2) {
                D_001D2200.sAC = 3;
                D_001D2200.sAE = 30;
            }
        } else if (D_001D2200.sAC == 0) {
            if (D_0021EDA0 == 2) {
                D_001D2200.sAC = 2;
            } else {
                D_001D2200.sAC = 1;
                D_001D2200.sAE = 30;
            }
        }
        D_001D2200.sAE--;
        switch (D_001D2200.sAC) {
        case 3:
            div = D_001D2200.sAE / 30.0f * 3.0f + 1.0f;
            if (D_001D2200.sAE <= 0) {
                D_001D2200.sAC = 0;
            }
            break;
        case 1:
            div = (1.0f - D_001D2200.sAE / 30.0f) * 3.0f + 1.0f;
            if (D_001D2200.sAE <= 0) {
                D_001D2200.sAC = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        func_001585F8(0, r);
        func_001585F8(3, r);
    } else if (D_0021DDB4 == 2) {
        D_001D2200.vol[1] = 0;
        func_001585F8(1, 0);
        D_001D2200.vol[0] >>= 1;
        func_001585F8(0, D_001D2200.vol[0]);
        D_001D2200.vol[3] >>= 1;
        func_001585F8(3, D_001D2200.vol[3]);
    } else {
        if (D_001D2200.f1D20 & 2) {
            s32 v = D_001D2200.vol[1];
            if (dampened) {
                v = v * 3 / 5;
            }
            D_001D2200.vol[1] = v;
            func_001585F8(1, v);
        }
        if (D_001D2200.f1D20 & 1) {
            func_001585F8(0, D_001D2200.vol[0]);
        }
        if (D_001D2200.f1D20 & 8) {
            func_001585F8(3, D_001D2200.vol[3]);
        }
    }
    if (D_001D2200.f1D20 & 0x10) {
        func_001585F8(4, D_001D2200.vol[4]);
    }
    if (D_001D2200.f1D20 & 4) {
        if (D_001D2200.vol[2] < 5) {
            func_00158630(0, 0);
            func_00158630(1, 0);
        } else {
            reverb(0, 6, 0x3B, 0x6666, 0x8000, 0x8000);
            reverb(1, 7, 0x3B, 0x8CCC, 0x8000, 0x8000);
        }
        func_001585F8(7, D_001D2200.vol[2]);
        func_001585F8(6, D_001D2200.vol[2]);
        func_001585F8(8, D_001D2200.vol[2]);
    }
    if (D_001D2200.f1D20 & 0x20) {
        func_001585F8(5, D_001D2200.vol[5]);
    }

    {
    s32 flags[52];
    s32 vols[52];
    f32 approach[52];
    func_00453608(flags, 0, 0xD0);
    func_00453608(vols, 0, 0xD0);
    func_00453608(approach, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        SoundMoby *m;
        s32 moby_gone;
        if (slots[i].state != 7) {
            if (slots[i].handle == 0) {
                continue;
            }
            if (slots[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        m = slots[i].moby;
        moby_gone = 0;
        if (m != 0 && (m->b20 == 0xFE || slots[i].moby->b20 == 0xFD)) {
            moby_gone = 1;
        }
        if (moby_gone) {
            slots[i].moby = 0;
        }
        if (func_004534D0(&D_001D2200.slots[i].timer) == 0) {
            continue;
        }
        if (slots[i].state == 4 || (slots[i].state != 6 && moby_gone && slots[i].info->b18 != 0)) {
            flags[i] = 0x20;
            continue;
        }
        if (D_0021DDB4 == 0 || D_0021DDB4 == 2 || D_0021DDB4 == 6 || D_0021DDB4 == 4 || D_0021DDB4 == 9 || slots[i].state == 7) {
            s32 r;
            vu0_q delta;
            vu0_q offset;
            if (slots[i].flags & 0x100) {
                copy(&slots[i].pos, &D_00229BC0);
            }
            if (slots[i].moby != 0 && !(slots[i].flags & 8)) {
                if (slots[i].flags & 0x40) {
                    vu0_q p;
                    turn(&p, &slots[i].offs, m->mtx);
                    add_ab(&p, &p, &m->pos);
                    sub_ab(&delta, &p, &slots[i].pos);
                    copy(&slots[i].pos, &p);
                } else {
                    f32_z(&slots[i].pos, -1);
                    sub_ab(&delta, &slots[i].moby->pos, &slots[i].pos);
                    copy(&slots[i].pos, &slots[i].moby->pos);
                    f32_z2(&slots[i].pos, 1);
                }
            } else {
                delta = D_0021FCD0;
            }
            sub_ab(&to_listener, &D_00229BC0, &slots[i].pos);
            sub_ab(&offset, &delta, &velocity);
            unit(&to_listener);
            approach[i] = dot_xyz(to_listener, offset);
            if (!(slots[i].flags & 0x10)) {
                r = func_004E0248(&slots[i], &slots[i].pos, 0, 0);
                vols[i] = r * slots[i].vol / 1024;
                if (!(slots[i].info->b19 & 2)) {
                    flags[i] |= 8;
                }
            } else {
                vols[i] = slots[i].vol;
                r = 0x400;
                if (slots[i].flags & 0x200) {
                    flags[i] |= 8;
                }
            }
            if (dampened && !(slots[i].info->b19 & 4) && closer(water, *((f32 *)&slots[i].pos + 2))) {
                vols[i] /= 2;
            }
            flags[i] |= 1;
            if (r < 0x20 && vols[i] < 0x20 && (slots[i].flags & 4)) {
                flags[i] = 0x20;
                continue;
            }
            if (((u8)slots[i].flags ^ 1) & 1) {
                flags[i] |= 2;
                if (!(slots[i].flags & 0x20) && !(slots[i].info->b19 & 0x10)) {
                    flags[i] |= 4;
                }
            }
        } else {
            flags[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        if (D_0021EDD4 == 1 || !(flags[i] & 8)) {
            continue;
        }
        if (slots[i].state == 7) {
            s32 j, k, m, n;
            if ((D_0021DDB4 != 0 && D_0021DDB4 != 2) || D_0021EE18 != 0) {
                continue;
            }
            n = 0;
            if (D_0021DDB8 != D_001D2200.sA8) {
                for (j = 0; j < 6; j++) {
                    func_004DFFA0(&D_001D2200.vecs[j], 0);
                }
                D_001D2200.sA8 = D_0021DDB8;
            }
            for (k = 0, j = 0; k < 36; j++, k += 6) {
                slots[i].occ_history[k] = func_004E0058(&slots[i], &D_001D2200.vecs[j], 0);
                for (m = 1; m < 6; m++) {
                    slots[i].occ_history[k + m] = slots[i].occ_history[k];
                }
                if (slots[i].occ_history[k] != 0) {
                    n += 6;
                }
            }
            if (n >= 36) {
                vols[i] = 0;
            } else if (n >= 19) {
                vols[i] = (36 - n) * vols[i] / 18;
            }
        } else {
            s32 c;
            if ((D_0021DDB4 == 0 || D_0021DDB4 == 2) && D_0021EE18 == 0) {
                s32 t2;
                slots[i].occ_index = (slots[i].occ_index + 1) % 36;
                t2 = (i ^ D_0021DDB8) & 1;
                if (!(slots[i].flags & 4)) {
                    t2 = (i & 3) == (D_0021DDB8 & 3);
                }
                if (t2) {
                    slots[i].occ_history[slots[i].occ_index] = func_004E0058(&slots[i], &probe, 0);
                } else {
                    slots[i].occ_history[slots[i].occ_index] = slots[i].occ_history[(slots[i].occ_index + 35) % 36];
                }
            }
            c = func_004538F8(slots[i].occ_history, 36);
            if (c >= 36) {
                vols[i] = 0;
            } else if (c >= 19) {
                vols[i] = (36 - c) * vols[i] / 18;
            }
        }
    }

    for (i = 0; i < 52; i++) {
        s32 h;
        if (flags[i] == 0) {
            continue;
        }
        h = slots[i].handle;
        slots[i].handle = 0xFFFFFFFF;
        if (flags[i] & 0x20) {
            if (slots[i].state == 7) {
                slots[i].moby = 0;
                slots[i].s40 = 0;
                slots[i].state = 0;
                continue;
            }
            func_001587E0(h);
            slots[i].state = 6;
            func_00158920(h, func_004E24A0, &D_001D2200.slots[i]);
            D_001D2200.slots[i].s5A = D_001D2200.slots[i].b13;
        } else if (flags[i] & 0x10) {
            func_00158920(h, func_004E24A0, &D_001D2200.slots[i]);
            D_001D2200.slots[i].s5A = D_001D2200.slots[i].b13;
        } else {
            s32 pan = 0;
            s32 pitch = 0;
            s32 s14 = slots[i].s14;
            s32 mode = 1;
            if ((flags[i] & 2) && !(slots[i].flags & 0x100)) {
                pan = func_004E02C0(&slots[i], &slots[i].pos);
                mode = 7;
            }
            if (flags[i] & 4) {
                f32 dd;
                mode |= 8;
                dd = approach[i];
                if (slots[i].flags & 2) {
                    dd *= 500.0f;
                } else {
                    dd *= 300.0f;
                }
                pitch = func_00159988((s32)dd);
            }
            if (s14 != 0) {
                mode |= 0x10;
            }
            if (slots[i].s18 != 0) {
                pitch += slots[i].s18;
                mode |= 8;
            }
            if (dampened && !(slots[i].info->b19 & 8)) {
                mode |= 8;
                pitch -= 0x5F4;
            }
            if (slots[i].state != 7) {
                func_001589A8(h, mode, vols[i] > 0x400 ? 0x400 : vols[i], pan, pitch, s14, func_004E24A0, &D_001D2200.slots[i]);
                D_001D2200.slots[i].s5A = D_001D2200.slots[i].b13;
            } else {
                SoundDef *info = slots[i].info;
                s32 c;
                if (info == 0 || (c = D_001D2200.tbl90[info->s1C]) == -1 || c == 0) {
                    slots[i].moby = 0;
                    slots[i].s40 = 0;
                    slots[i].state = 0;
                } else {
                    slots[i].state = 1;
                    func_00158780(D_001D2200.tbl90[info->s1C], info->s1A, vols[i] > 0x400 ? 0x400 : vols[i], pan, pitch, s14,
                                  func_004E2458, &D_001D2200.slots[i]);
                }
            }
        }
    }

    }
    func_00489740();
    func_00439410();
    func_00439B28();
    func_00157F98();
    D_001D2200.s44 = 0;
    D_001D2200.f1D20 = 0;
    return 0;
}
