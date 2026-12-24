/* Not matching yet: SIZE ours 6068 / disc 6064 (tools/try_func.py func_0045A7F0 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
typedef int u128 __attribute__((mode(TI)));

typedef struct { vu0_q a, b; } CamPair;
typedef struct { vu0_q a, b, m[3]; } Cam;
typedef struct { vu0_q r[4]; } Mat;

typedef struct {
    vu0_q q0;
    vu0_q q10;
    vu0_q q20;
    vu0_q q30;
    s32 state;        /* 0x40 */
    s32 f44;
    u8 pad48[0x54 - 0x48];
    s32 f54;
    s32 step;         /* 0x58 */
    s32 frames;       /* 0x5C */
    s32 delay;        /* 0x60 */
    u8 pad64[0x68 - 0x64];
    s32 f68;
    f32 f6C;
    s32 f70;
    u8 pad74[0x7C - 0x74];
    s16 hide;         /* 0x7C */
    s16 f7E;
    u8 pad80[4];
    s16 result;       /* 0x84 */
    u8 pad86[0x8C - 0x86];
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
} Type1;

typedef struct { u8 pad0[8]; s32 f8; u8 pad0C[4]; s32 f10; u8 pad14[0x1C4 - 0x14]; s32 f1C4; u8 pad1C8[4]; s32 f1CC; } Type2;
typedef struct { u8 pad0[0x100]; u8 f100[0x40]; u8 pad140[8]; f32 f148; f32 f14C; u8 pad150[0x1A4 - 0x150]; s32 f1A4; u8 pad1A8[0x1C0 - 0x1A8]; s32 f1C0; s32 f1C4; } Type3;
typedef struct Type4 Type4;
struct Type4 { u8 pad0[0xA8]; void (*fA8)(Type4 *); u8 padAC[0x10]; s16 fBC; u8 padBE[0x100 - 0xBE]; };

extern Type1 D_00239660;
extern Type2 D_00171948;
extern Type3 *D_0021DDCC;
extern u8 D_00171DF5[];
extern s32 D_00171B2C[];
extern u8 D_0046C610[];
extern s32 D_00221324;
extern u8 D_00221520;
extern s32 D_00221328;
extern u8 D_0021EE18;
extern u8 D_0021EE19;
extern u8 D_0021FB95;
extern u8 D_002213E0;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_0021EDB8;
extern s32 D_0021DE10;
extern s32 D_0021DE6C;
extern s32 D_0021DE80;
extern s32 *D_0021DDA4;
extern u8 D_0021DD2C;
s32 D_0021ED34 = 0;
f32 D_0021ED38 = 0;
extern s32 D_0021ED64[2];
extern f32 D_002212C0[2];
extern Cam D_00229BC0;
extern f32 func_00475AD0(f32 *, f32 *, f32, f32, f32, f32);
extern void func_0045BFA0(f32 *, s32);
extern void func_0045C3A0(u8 *);
extern void func_0045C4C8(vu0_q *);
extern vu0_q func_004FE080(vu0_q, f32);
extern vu0_q func_004FE228(vu0_q, vu0_q, f32);
extern void func_00476D60(vu0_q *, vu0_q *);
extern Type4 *D_002213F4;
extern Type4 *D_0022140C;

extern s32 func_004E0858(void);
extern s32 func_0049F010(s32);
extern s32 func_0045E038(s32);
extern void func_0049E790(s32, s32, void *, s32, f32, s32, s32, s32);
extern void func_00505AD8(s32);
extern void func_004968E8(void);
extern void func_00496928(s32);
extern void func_004E5550(void);
extern void func_004494E8(s32, s32);
extern s32 func_0047F768(s32, s32);
extern s32 func_00465C08(void);
extern void func_00465F10(s32);
extern s32 func_00496308(void);
extern void func_00465DF8(s32);
extern s32 func_00465E80(s32);
extern void func_00464AF8(s32);
extern void func_004661D8(void);
extern void func_0045C580(void);
extern void func_004598E8(void);
extern void func_004E21D8(s32, s32, s32);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern void func_0047F548(s32);
extern void func_0045D168(void);
extern void func_0053C8F8(s32);
extern void func_0043D4C0(void);
extern void func_0045C630(s32);



static __inline__ s32 word_x(vu0_q v) {
    s32 word;
    __asm__("qmfc2 %0, %1" : "=r"(word) : "j"(v));
    return word;
}

static __inline__ vu0_q sub_b_first(vu0_q b, vu0_q a) {
    return vu0_sub_xyz(a, b);
}

static __inline__ vu0_q set_x0(vu0_q v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q set_y0(vu0_q v, vu0_q y) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
    return v;
}

static __inline__ vu0_q pcpyud_q(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(b), "r"(a));
    return r;
}

static __inline__ vu0_q pextlw_q(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("pextlw %0, %1, %2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static __inline__ void transpose(Mat *d, const vu0_q *m) {
    vu0_q a, b, c, e;
    vu0_q lo0, lo1, hi0, hi1;
    a = m[0];
    b = m[1];
    c = m[2];
    e = vu0_axis_w();
    d->r[0] = a;
    d->r[1] = b;
    d->r[2] = c;
    d->r[3] = e;
    lo0 = pextlw_q(e, c);
    lo1 = pextlw_q(b, a);
    d->r[0] = pcpyld_asm(lo0, lo1);
    d->r[1] = pcpyud_q(lo1, lo0);
    hi0 = (vu0_q)__builtin_pextuw((u128)b, (u128)a);
    hi1 = (vu0_q)__builtin_pextuw((u128)e, (u128)c);
    d->r[2] = pcpyld_asm(hi1, hi0);
    d->r[3] = pcpyud_q(hi0, hi1);
}

/* a + (b - a) * t */
static __inline__ vu0_q lerp(vu0_q a, vu0_q b, vu0_q t) {
    __asm__("vaddax.xyz ACC, %0, $vf0x" : "+j"(a));
    __asm__("vmsubax.xyz ACC, %0, %1x" : "+j"(a) : "j"(t));
    __asm__("vmaddx.xyz %0, %1, %2x" : "+j"(a) : "j"(b), "j"(t));
    return a;
}

static __inline__ void begin_sqrt(vu0_q sum) {
    __asm__("vsqrt Q, %0x" : : "j"(sum));
}

static __inline__ void wait_q(void) {
    __asm__("vwaitq");
}

/* v's length, read by READ before both words of the scratch are written. */
#define LENGTH(out, v, saved, SUM, READ)                                              \
    {                                                                             \
        vu0_q sum_ = SUM(vu0_square(v), vu0_ones());                              \
        vu0_q root_;                                                              \
        begin_sqrt(sum_);                                                         \
        (saved)[0] = sum_;                                                        \
        wait_q();                                                                 \
        __asm__("vaddq.x %0, $vf0, Q" : "=j"(root_) : "m"((saved)[0]));           \
        out = READ(root_);                                                        \
        (saved)[1] = root_;                                                       \
    }

static __inline__ vu0_q sum3(vu0_q product, vu0_q weight) {
    vu0_q sum;
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %2, %1z" : "=j"(sum) : "j"(product), "j"(weight));
    return sum;
}

static __inline__ vu0_q resize(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q out, r, product, weight, sum, scale;
    s32 acc;
    s32 bits;

    weight = vu0_ones();
    product = vu0_square(v);
    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(bits)); __asm__("vmove.xyzw %0, %1" : "=j"(r) : "j"(v)); __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

static __inline__ s32 is_zero_yz(vu0_q v) {
    s32 zero = vec_y(v) == 0.0f && vec_z(v) == 0.0f;
    return (u8)zero;
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static __inline__ u64 pair_f(f32 lo, f32 hi) {
    u64 pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

/* Cosine and sine of an angle, both in one register, by the VU0 program at 0xC60. */
static __inline__ vu0_q sincos(f32 angle, f32 *slot) {
    vu0_q pair;
    __asm__("mfc1 %0, %1" : "=r"(pair) : "f"(angle));
    __asm__("qmtc2.ni %1, $vf15" : "=m"(slot[0]) : "r"(pair));
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "m"(slot[0]) : "vf15");
    return pair;
}

/* Quaternion from Euler angles (radians). */
static __inline__ vu0_q quat_from_angles(const f32 *ang, f32 *t) {
    f32 ax, ay, bx, by, cx, cy;
    vu0_q a = sincos(ang[0] * 0.5f, &t[4]);
    vu0_q b = sincos(ang[1] * 0.5f, &t[4]);
    vu0_q c = sincos(ang[2] * 0.5f, &t[4]);

    t[0] = vec_x(a);
    t[1] = vec_x((vu0_q)__builtin_prot3w((u128)a));
    ax = t[0];
    ay = t[1];
    t[0] = vec_x(b);
    t[1] = vec_x((vu0_q)__builtin_prot3w((u128)b));
    bx = t[0];
    by = t[1];
    t[0] = vec_x(c);
    t[1] = vec_x((vu0_q)__builtin_prot3w((u128)c));
    cx = t[0];
    cy = t[1];
    return vu0_pack(pair_f(by * (ax * cy) - bx * (ay * cx), by * (ax * cx) + bx * (ay * cy)),
                    pair_f(by * (ay * cx) - bx * (ax * cy), -(by * (ay * cy) + bx * (ax * cx))));
}

/* Rotation matrix rows from a quaternion, by the VU0 program at 0xD28. */
static __inline__ void matrix_from_quat(vu0_q *m, vu0_q q) {
    __asm__("vmove.xyzw $vf15, %0\n\tvcallms 0xD28\n\tvnop" : : "j"(q) : "vf15");
    __asm__("sqc2 $vf27, %0" : "=m"(m[0]));
    __asm__("sqc2 $vf29, %0" : "=m"(m[2]));
    __asm__("sqc2 $vf28, %0" : "=m"(m[1]));
}

/* Per-frame update of the overlay menu: counts down its timers and acts on the current state. */
void func_0045A7F0(void) {
    vu0_q saved[2];
    Mat basis;
    f32 distance;
    vu0_q offset;
    vu0_q sub;
    vu0_q pos;
    vu0_q dir;
    f32 volume;
    s32 i;
    s32 mode;
    Type4 *moby;

    func_004E0858();
    D_00221324 = D_00239660.f94;
    if (D_00239660.f44 != 0) {
        D_00239660.f44--;
    }
    if (D_00239660.hide != 0) {
        D_00239660.hide--;
    }
    switch (D_00239660.state) {
    case 2:
        if ((u32)(D_00171948.f1C4 - 0xF) >= 2 && D_00171948.f1CC != 0xF && func_0049F010(4) != 0) {
            volume = 0.35f;
            if (D_00171DF5[0] == 4) {
                volume = 0.4f;
            }
            func_0049E790(4, func_0045E038(0x3464), D_0046C610, 2, volume, 0, 0, 1);
        }
        func_00505AD8(4);
        func_004968E8();
        func_00496928(4);
        break;
    case 4:
        D_00239660.frames++;
        if (D_00239660.frames >= 0x1F && D_00239660.delay != 0) {
            D_00239660.delay--;
        }
        if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
            D_00171B2C[0] = 0;
            func_004E5550();
        }
        break;
    case 3:
        switch (D_00239660.step) {
        case 0:
            if (D_00239660.f44 == 0) {
                D_00239660.step = 1;
            }
            break;
        case 1:
            if (D_0021DDCC->f1A4 & 0x10) {
                func_0047F768(0, 0);
            } else if (D_0021DDCC->f1A4 & 0x40) {
                func_004494E8(4, 0);
                D_00239660.step = 2;
                D_00239660.frames = 0x258;
                D_00221520 = 0;
            }
            break;
        case 2:
            if (D_00239660.frames == 0 || --D_00239660.frames == 0) {
                D_00221520 = 1;
                D_00239660.step = 3;
            } else if (D_0021DDCC->f1A4 & 0x10) {
                func_004494E8(4, 0);
                D_00221520 = 1;
                func_0047F768(0, 0);
            } else if (D_0021DDCC->f1A4 & 0x40) {
                D_00221520 = 0;
                func_0047F768(0, 0);
            }
            break;
        case 3:
            if (D_0021DDCC->f1A4 & 0x40) {
                func_0047F768(0, 0);
            }
            break;
        default:
            func_0047F768(0, 0);
            break;
        }
        break;
    case 1:
        D_00239660.frames++;
        if (D_00239660.frames >= 0x1F && D_00239660.delay != 0) {
            D_00239660.delay--;
        }
        switch (func_00465C08()) {
        case 3:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                D_00239660.result = 2;
                func_0047F768(0, 0);
            }
            break;
        case 8:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x20)) {
                func_00465F10(1);
                D_00239660.result = 2;
            } else if (D_00239660.f44 == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                if (D_0021EE19 == 0) {
                    func_00465F10(2);
                    if (func_00496308() == 0) {
                        func_00465DF8(1);
                    }
                    func_00465DF8(3);
                    D_00239660.result = 1;
                    if (D_0021EE18 == 0) {
                        if (D_0021EDD4 == 1) {
                            func_0047F768(6, 0);
                        } else {
                            func_0047F768(0, 0);
                        }
                    }
                } else {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            }
            break;
        case 15:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x20)) {
                func_00465F10(1);
                D_00239660.result = 2;
            } else if (D_00239660.f44 == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                if (D_0021EE19 == 0) {
                    func_00465F10(2);
                    func_00465DF8(0);
                    D_00239660.result = 1;
                    if (D_0021EE18 == 0) {
                        func_0047F768(0, 0);
                    }
                } else {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            }
            break;
        case 31:
            if (D_0021DDCC->f1A4 & 0x20) {
                func_00465F10(1);
            } else if (D_0021DDCC->f1A4 & 0x10) {
                func_00465F10(2);
                func_00465DF8(0);
            }
            break;
        case 22:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                func_00465DF8(0);
                func_00465F10(3);
                D_00239660.result = 2;
                {
                    u8 online = D_0021EE18;
                    if (online != 0) {
                        func_0047F768(0, 0);
                    } else {
                        func_0047F768(online, 0);
                    }
                }
            }
            break;
        case 19:
        case 20:
        case 24:
            if (D_00239660.f68 > 0) {
                if (--D_00239660.f68 <= 0) {
                    if (D_00171948.f8 == 2) {
                        {
                            s32 v = D_00171948.f10;
                            if (v == 0) {
                                func_00464AF8(0xB);
                            } else if (v == -1) {
                                D_00171948.f10 = 0;
                                func_00464AF8(0xB);
                            } else if (v == -2) {
                                func_00464AF8(7);
                            } else {
                                func_00464AF8(0xE);
                            }
                        }
                        func_0047F768(0, 0);
                    } else {
                        D_00239660.result = 2;
                        func_004E5550();
                    }
                }
            } else if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                if (D_0021EE19 != 0) {
                    D_00239660.f68 = 0xF;
                } else {
                    func_00465DF8(0);
                    func_00465F10(3);
                    D_00239660.result = 2;
                    func_0047F768(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (func_00465E80(1) == 0 && func_00465E80(3) == 0) {
                func_0047F768(0, 0);
            }
            break;
        case 14:
            if (D_0021EDD4 == 1) {
                if (D_0021FB95 == 0) {
                    func_0047F768(0, 0);
                }
            } else if (D_002213E0 == 0) {
                break;
            }
        case 4:
        case 5:
        case 7:
            if (D_00239660.delay == 0) {
                s32 buttons = D_0021DDCC->f1A4;
                if (D_0021EDD4 == 0 ? buttons & 0x10 : buttons & 0x40) {
                    func_00465DF8(0);
                    D_00239660.result = 1;
                    func_0047F768(0, 0);
                }
            }
            break;
        case 21:
            if (D_0021EE18 != 0 && D_002213E0 == 0) {
                if (D_00239660.delay == 0) {
                    s32 pad = D_0021DDCC->f1A4;
                    if (pad & 0x40) {
                        func_004661D8();
                        func_00465DF8(0);
                        D_00239660.result = 2;
                        func_004E5550();
                    } else if (D_0021EDD4 == 0 && (pad & 0x10)) {
                        func_00465DF8(0);
                        D_00239660.result = 1;
                        func_0047F768(0, 0);
                    }
                }
            } else if (D_0021EE19 != 0) {
                if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            } else if (D_00239660.delay == 0) {
                s32 buttons = D_0021DDCC->f1A4;
                mode = D_0021EDD4;
                if (mode == 0 ? buttons & 0x10 : buttons & 0x40) {
                    if (mode == 1) {
                        func_00465DF8(0);
                        D_00239660.result = 2;
                        func_0047F768(0, 0);
                    } else {
                        func_00465DF8(0);
                        D_00239660.result = 1;
                        func_0047F768(0, 0);
                    }
                }
            }
            break;
        case 26:
        case 27:
            if (D_00239660.delay == 0) {
                s32 pad = D_0021DDCC->f1A4;
                if (pad & 0x40) {
                    func_004661D8();
                    func_00465DF8(0);
                    func_00465F10(3);
                    D_00239660.result = 2;
                    func_004E5550();
                } else if (pad & 0x10) {
                    func_00465F10(3);
                    D_00239660.result = 1;
                    func_0047F768(0, 0);
                }
            }
            break;
        case 6:
            if (D_0021EE18 != 0) {
                if (D_002213E0 == 0) {
                    if (D_00239660.delay == 0) {
                        if (D_0021DDCC->f1A4 & 0x40) {
                            func_004661D8();
                            D_00239660.result = 2;
                            func_00465DF8(0);
                            func_004E5550();
                        }
                        if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                            func_00465DF8(0);
                            D_00239660.result = 1;
                            func_0047F768(0, 0);
                        }
                    }
                } else if (D_00239660.delay == 0) {
                    s32 buttons = D_0021DDCC->f1A4;
                    if (D_0021EDD4 == 1 ? buttons & 0x10 : buttons & 0x40) {
                        func_00465DF8(0);
                        D_00239660.result = 1;
                        func_0047F768(0, 0);
                    }
                }
            } else if (D_0021EE19 != 0) {
                if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x20)) {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            } else {
                mode = D_0021EDD4;
                if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & (mode == 0 ? 0x10 : 0x20))) {
                    func_00465DF8(0);
                    D_00239660.result = 1;
                    func_0047F768(0, 0);
                } else if (mode == 1 && D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                    func_00465DF8(0);
                    D_00239660.result = mode;
                    func_0047F768(0, 0);
                    D_0021DE80 = 7;
                }
            }
            break;
        case 11:
            if (func_00465E80(1) == 0 && func_00465E80(3) == 0) {
                func_0047F768(0, 0);
            }
            break;
        }
        break;
    case 6:
        switch (D_00239660.step) {
        case 0:
            *(CamPair *)&D_00239660 = *(CamPair *)&D_00229BC0;
            D_00239660.step = 1;
            if (D_0021DE10 == 0xB) {
                if (D_002212C0[0] == 200.0f) {
                    D_0021ED34 = 0xAF;
                } else {
                    D_0021ED34 = 0x7D;
                }
            }
            break;
        case 1: {
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            sub = D_00229BC0.a;
            sub = vu0_sub_xyz(sub, *(vu0_q *)D_002212C0);
            LENGTH(*(s32 *)&distance, sub, saved, vu0_sum_xyz, word_x);
            func_00475AD0(&distance, &D_00239660.f6C, (f32)D_0021ED34, 0.041666668f, 0.041666668f, 5.0000005f);
            pos = resize(sub, distance, saved);
            pos = vu0_add_xyz(pos, *(vu0_q *)D_002212C0);
            D_00229BC0.a = pos;
            func_0045BFA0((f32 *)&D_00239660.f70, 0);
            if ((f32)D_0021ED34 <= distance) {
                D_00239660.step = 2;
            }
            break;
        }
        case 2:
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            if (D_0021DDCC->f148 != 0.0f || D_0021DDCC->f14C != 0.0f) {
                vu0_q v = vu0_pack(vu0_pair(0, vu0_word(D_0021DDCC->f148)),
                                   vu0_pair(*(s32 *)&D_0021DDCC->f14C, D_0021ED64[0]));
                offset = vu0_from_quad(v);
                offset = vu0_turn(offset, D_00229BC0.m);
                offset = vu0_from_quad(func_004FE080(offset, 1.0f));
                offset = vu0_scale_xyz(offset, vu0_float_x((f32)-D_0021ED34 * (D_0021ED38 * 0.0174532924f * 0.016666668f)));
                func_0045C4C8(&offset);
            }
            func_0045BFA0((f32 *)&D_00239660.f70, 1);
            func_0045C3A0((u8 *)D_0021DDCC + 0x100);
            break;
        case 3: {
            f32 turn_step;
            f32 a;
            f32 length;
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            a = (f32)D_0021ED34;
            turn_step = a * (D_0021ED38 * 0.0174532924f * 0.016666668f);
            sub = D_00239660.q0;
            sub = vu0_sub_xyz(sub, *(vu0_q *)D_002212C0);
            pos = resize(sub, a, saved);
            pos = vu0_add_xyz(pos, *(vu0_q *)D_002212C0);
            pos = vu0_sub_xyz(pos, D_00229BC0.a);
            dir = pos;
            transpose(&basis, D_00229BC0.m);
            dir = vu0_turn(pos, basis.r);
            dir = set_x0(dir, vu0_const_x(0));
            if (is_zero_yz(dir)) {
                dir = set_y0(dir, vu0_const_x(0x3F800000));
            }
            dir = vu0_from_quad(func_004FE080(dir, turn_step));
            dir = vu0_turn(dir, D_00229BC0.m);
            func_0045C4C8(&dir);
            func_0045BFA0((f32 *)&D_00239660.f70, 1);
            LENGTH(length, dir, saved, sum3, vu0_read_x);
            if (below(length, turn_step - 0.01f)) {
                vu0_q *start;
                D_00221328 = 2;
                start = &D_00239660.q20;
                *start = D_00229BC0.a;
                func_00476D60(D_00229BC0.m, &D_00239660.q30);
                D_00239660.step = 4;
            }
            break;
        }
        case 4:
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            func_00475AD0(&D_00239660.f6C, (f32 *)&D_00239660.f70, 1.0f, 0.00055555557f, 0.00055555557f, 0.025000002f);
            D_00229BC0.a = lerp(D_00239660.q20, D_00239660.q0, vu0_float_x(D_00239660.f6C));
            matrix_from_quat(D_00229BC0.m, func_004FE228(quat_from_angles((f32 *)&D_00239660.q30, (f32 *)saved),
                                                         quat_from_angles((f32 *)&D_00239660.q10, (f32 *)saved), D_00239660.f6C));
            if (1.0f <= D_00239660.f6C) {
                func_0047F768(0, 0);
            }
            break;
        }
        D_00239660.f7E = 1;
        if (D_0021DDCC->f1A4 & 0x500) {
            if (D_00239660.step == 2) {
                D_00239660.f70 = 0;
                D_00239660.f6C = 0;
                D_00239660.step = 3;
            }
        }
        if ((u32)(D_0021DE10 - 0x16) < 2) {
            for (moby = D_002213F4; moby < D_0022140C; moby++) {
                if (moby->fBC == 0xD3D && moby->fA8 != 0) {
                    moby->fA8(moby);
                }
            }
        }
        break;
    case 7:
        if (D_00239660.step != 2) {
            if (D_00239660.step < 3) {
                if (D_00239660.step >= 0) {
                    D_00239660.step++;
                }
            }
        } else {
            func_0047F568(3, 2, D_00239660.f54, 0, 0);
            func_0047F548(3);
            D_00239660.step++;
        }
        break;
    case 8:
        switch (D_00239660.step) {
        case 0:
            func_0045C580();
            D_00239660.step++;
            break;
        case 1:
            if (D_0021DDCC->f1C4 & D_00239660.f8C) {
                D_00239660.result = 2;
                func_0047F768(0, 0);
            } else if (D_0021DDCC->f1C4 & D_00239660.f90) {
                D_00239660.result = 1;
                func_0047F768(0, 0);
            }
            break;
        }
        break;
    case 9:
        switch (D_00239660.step) {
        case 0:
            func_0045C580();
            D_00239660.step++;
            break;
        case 1:
            if (D_0021DDCC->f1C4 & D_00239660.f8C) {
                D_00239660.result = 2;
                func_004E21D8(0x12, 0, 0);
                func_0047F768(0, 0);
            }
            break;
        }
        break;
    case 10:
        switch (D_00239660.step) {
        case 0:
            func_0045C580();
            D_00239660.step++;
            if (D_0021DE6C != 0) {
                D_0021DE6C = D_0021DE6C == 0;
                func_004598E8();
                func_0047F768(D_00239660.f54, 0);
            }
            break;
        case 1:
            if (D_0021DDCC->f1C4 & 0x40) {
                D_00239660.result = 2;
                D_00239660.step++;
            } else if (D_0021DDCC->f1C0 & 0x10) {
                D_00239660.result = 1;
                func_0047F768(D_00239660.f54, 0);
            }
            break;
        case 2:
            D_00239660.frames = 0x384;
            D_00239660.step++;
            D_00239660.delay = 0;
            D_00239660.result = 0;
            D_0021DE6C = D_0021DE6C == 0;
            func_004598E8();
            break;
        case 3:
            if (D_0021DDCC->f1C4 & 0x20) {
                D_00239660.result = 2;
            } else if (D_0021DDCC->f1C4 & 0x10) {
                D_00239660.result = 1;
            }
            if (--D_00239660.frames > 0) {
                if (D_00239660.result == 0) {
                    break;
                }
            }
            D_00239660.step++;
            break;
        case 4:
            if (D_00239660.result >= 0) {
                if (D_00239660.result < 2) {
                    D_0021DE6C = D_0021DE6C == 0;
                    func_004598E8();
                }
            }
            D_00239660.step++;
            break;
        case 5:
            func_0047F768(D_00239660.f54, 0);
            break;
        }
        break;
    case 13:
        D_00239660.f7E = 1;
        func_0045D168();
        for (i = 0; i < D_0021DDA4[0]; i++) {
            func_00496928(i);
        }
        func_00496928(4);
        break;
    case 15:
        if (D_0021EDD4 == 0 && D_0021EDD8 == 0) {
            func_0053C8F8(D_0021EDB8);
    case 11:
            func_0043D4C0();
        }
        break;
    case 16:
        for (i = 0; i < D_0021DDA4[0]; i++) {
            func_00496928(i);
        }
        func_00496928(4);
        if (D_00239660.f98 == 0x582 && D_0021DD2C != 0) {
            func_0045C630(0x582);
        }
        break;
    }
}
