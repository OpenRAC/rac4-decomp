/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf7  */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

#ifndef MIN
#define MIN(a, b) min_f(a, b)
#endif
#ifndef MAX
#define MAX(a, b) max_f(a, b)
#endif
#define CLAMP(x, lo, hi) MAX(MIN(x, hi), lo)
#define ABSF(x) fabs_asm(x)
typedef union { vu0_q q; f32 f[4]; } Vec;
typedef struct { f32 x, y, z, w; } Axes;
typedef struct { f32 sine, cosine; } SinCos;
typedef struct { u8 pad0[0x50]; } HitQuery;
typedef struct { vu0_q f0; u8 pad10[0x30]; } LedgeHit;
typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x34];
    u8 f54;
    u8 pad55[0x67];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

struct Hero;
typedef struct { f32 rate; } TickScale;
typedef struct {
    u8 pad0[0x38];
    void (*f38)(struct Hero *);
    void (*f3C)(struct Hero *, s32, s32, s32, s32);
} HeroMethods;
typedef struct { f32 f0, f4, f8; u8 padC[0x38]; f32 f44, f48; u8 pad4C[0x64]; } Joint;
typedef struct { u8 pad0[0x18]; f32 f18; } HeroAim;
typedef struct { u8 pad0[0x1D4]; s32 f1D4; } HeroPad;
typedef struct { s32 count; u8 pad4[0xC]; Vec points[1]; } Path;
typedef struct { u8 pad0[0x10]; Path *f10; u8 pad14[4]; s32 f18; u8 pad1C[4]; } Rail;
typedef struct { u8 pad0[0x10]; u8 f10; u8 pad11[0xB]; Moby *f1C; } Sound;
typedef struct { u8 pad0[0x2E]; s8 f2E; } Gadget;
typedef struct { u8 pad0[0x18]; s32 f18; u8 pad1C[0x10]; } AttackRow;
typedef struct { u8 pad0[0xC]; s32 fC; u8 pad10[0x290]; } PlayerStats;
typedef struct { u8 pad0[0xA8]; u8 fA8[0x100]; } GameSettings;

typedef struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0x88];
    Vec fA0;
    Vec fB0;
    f32 fC0;
    f32 fC4;
    u8 padC8[0x28];
    vu0_q fF0;
    f32 f100;
    f32 f104;
    f32 f108;
    u8 pad10C[0x24];
    vu0_q f130;
    u8 pad140[0x10];
    Vec f150;
    Vec f160;
    vu0_q f170;
    u8 pad180[0x20];
    vu0_q f1A0;
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0x4C];
    f32 f204;
    u8 pad208[0x68];
    vu0_q f270;
    vu0_q f280;
    u8 pad290[0x38];
    f32 f2C8;
    f32 f2CC;
    u8 pad2D0[0xC];
    f32 f2DC;
    u8 pad2E0[0x4];
    f32 f2E4;
    u8 pad2E8[0x16];
    s16 f2FE;
    u8 pad300[0x60];
    s32 f360;
    u8 pad364[0xC];
    s32 f370;
    s32 f374;
    s32 f378;
    s32 f37C;
    u8 pad380[0x20];
    s16 f3A0;
    u8 pad3A2[0x10];
    s16 f3B2;
    u8 pad3B4[0x6];
    s16 f3BA;
    u8 pad3BC[0x26];
    s16 f3E2;
    u8 pad3E4[0x10];
    s32 f3F4;
    u8 pad3F8[0x2A];
    s16 f422;
    u8 pad424[0x13];
    u8 f437;
    u8 pad438[0x8];
    Vec f440;
    u8 pad450[0x30];
    vu0_q f480;
    vu0_q f490;
    Path *f4A0;
    s32 f4A4;
    f32 f4A8;
    u8 pad4AC[0x4];
    s32 f4B0;
    f32 f4B4;
    s32 f4B8;
    f32 f4BC;
    f32 f4C0;
    s32 f4C4;
    f32 f4C8;
    s32 f4CC;
    s32 f4D0;
    Path *f4D4;
    s32 f4D8;
    f32 f4DC;
    s32 f4E0;
    f32 f4E4;
    s32 f4E8;
    s32 f4EC;
    f32 f4F0;
    u8 pad4F4[0x10];
    s32 f504;
    u8 pad508[0x4];
    f32 f50C;
    f32 f510;
    f32 f514;
    u8 pad518[0x4];
    f32 f51C;
    u8 pad520[0x18];
    s32 f538;
    s16 f53C;
    u8 pad53E[0xB6];
    s16 f5F4;
    u8 pad5F6[0x2];
    f32 f5F8;
    u8 pad5FC[0x44];
    f32 f640;
    u8 pad644[0x4];
    s32 f648;
    s32 f64C;
    u8 pad650[0x8];
    f32 f658;
    u8 pad65C[0x224];
    Joint f880[4];
    u8 padB40[0xC40];
    f32 f1780;
    f32 f1784;
    u8 pad1788[0x8];
    vu0_q f1790;
    f32 f17A0;
    u8 pad17A4[0x4];
    f32 f17A8;
    u8 pad17AC[0x64];
    vu0_q f1810;
    vu0_q f1820;
    u8 pad1830[0x4];
    s32 f1834;
    s32 f1838;
    f32 f183C;
    f32 f1840;
    u8 pad1844[0x8];
    s16 f184C;
    u8 pad184E[0x122];
    vu0_q f1970;
    u8 pad1980[0x30];
    f32 f19B0;
    u8 pad19B4[0x12C];
    s32 f1AE0;
    u8 pad1AE4[0x12C];
    Vec f1C10;
    vu0_q f1C20;
    u8 pad1C30[0x4];
    s32 f1C34;
    s32 f1C38;
    Moby *f1C3C;
    u8 pad1C40[0x8];
    s32 f1C48;
    u8 pad1C4C[0xB4];
    f32 f1D00;
    u8 pad1D04[0x8];
    u8 f1D0C;
    u8 pad1D0D[0x93];
    vu0_q f1DA0;
    vu0_q f1DB0;
    u8 pad1DC0[0x10];
    f32 f1DD0;
    u8 pad1DD4[0x1C];
    f32 f1DF0;
    u8 pad1DF4[0xC];
    f32 f1E00;
    u8 pad1E04[0x2C];
    s32 f1E30;
    u8 pad1E34[0x8];
    f32 f1E3C;
    u8 pad1E40[0xA];
    s16 f1E4A;
    u8 pad1E4C[0x34];
    f32 f1E80;
    u8 pad1E84[0x4];
    f32 f1E88;
    f32 f1E8C;
    f32 f1E90;
    f32 f1E94;
    f32 f1E98;
    u8 pad1E9C[0x4];
    f32 f1EA0;
    Moby *f1EA4;
    u8 pad1EA8[0x4];
    f32 f1EAC;
    f32 f1EB0;
    s32 f1EB4;
    u8 pad1EB8[0x4];
    f32 f1EBC;
    f32 f1EC0;
    u8 pad1EC4[0x4C];
    Moby *f1F10;
    u8 pad1F14[0x5C];
    s32 f1F70;
    u8 pad1F74[0x395];
    u8 f2309;
    u8 pad230A[0xE];
    s32 f2318;
    u8 pad231C[0x2A8];
    f32 f25C4;
    u8 pad25C8[0x4];
    s32 f25CC;
    s32 f25D0;
    u8 pad25D4[0x4];
    s32 f25D8;
    u8 pad25DC[0x4];
    s32 f25E0;
    u8 pad25E4[0x74];
    u8 f2658;
    u8 f2659;
    u8 pad265A[0x8];
    u8 f2662;
    u8 pad2663[0x1];
    u8 f2664;
    u8 pad2665[0x8];
    u8 f266D;
    u8 pad266E[0x67A];
    f32 f2CE8;
    u8 pad2CEC[0x4];
    vu0_q f2CF0;
    u8 pad2D00[0x30];
    s32 f2D30;
    u8 pad2D34[0x8];
    s32 f2D3C;
    u8 pad2D40[0xC8];
    f32 f2E08;
    u8 pad2E0C[0x10];
    f32 f2E1C;
    u8 pad2E20[0x14];
    s16 f2E34;
    u8 pad2E36[0x1E];
    s16 f2E54;
    u8 pad2E56[0x78];
    u8 f2ECE;
    u8 pad2ECF[0x1];
    u8 f2ED0;
    u8 pad2ED1[0x1F];
    Moby *f2EF0;
    u8 pad2EF4[0x8];
    HeroAim *f2EFC;
    HeroPad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
    u8 pad2F14[0xAC];
    f32 f2FC0;
} Hero;

extern TickScale D_0021DE74;
extern TickScale D_0021DE7C;
extern TickScale D_0021DE80;
typedef struct { s32 v; } S4;
extern S4 D_0021EEA8;
typedef struct { s32 v; } S5;
extern S5 D_0021EE54;
extern s32 D_00221458;
extern Rail *D_00221454;
extern s32 D_L00_00222390[2];
extern f32 D_00229D98[];
extern Moby *D_0023ED00[];
extern f32 D_003D3898[][4];
extern AttackRow D_003D3A68[];
extern u8 D_003D4238[];
extern const f32 D_003D42B0[];
extern PlayerStats D_0020B500[];
extern GameSettings D_00171DB8;

extern s32 func_00439288(u32, void *);
extern s32 func_00453CE8(s32 *);
extern f32 func_00454140(f32);
extern f32 func_00454158(f32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454410(f32, f32);
extern Sound *func_004546C8(s16);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern s32 func_00474800(f32 *, f32 *, f32, f32, f32);
extern void func_00474B88(void *, Moby *, s32, vu0_q, f32);
extern void func_00474BB0(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void func_00474E58(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern f32 func_00476080(f32 *, f32, f32);
extern f32 func_004761C8(f32 *, f32 *, f32, f32, f32, f32);
extern void func_00476268(vu0_q *, vu0_q *, f32 *, f32, f32, f32);
extern f32 func_00476548(f32, f32, s32);
extern f32 func_004765F8(f32, f32, f32 *, s32);
extern f32 func_00476678(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 func_00478000(Moby *);
extern void func_00493080(vu0_q *, vu0_q *, s32, f32, f32);
extern void *func_004936E0(vu0_q *, vu0_q *, s32, f32, f32);
extern s32 func_00496118(Path *, s32, s32, s32);
extern s32 func_00496170(Path *, vu0_q *, s32 *, f32 *, f32, s32);
extern s32 func_00495FB8(Path *, vu0_q *, vu0_q *, s32 *, f32 *, s32, f32, f32, f32);
extern void func_004E2A48(s32);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern vu0_q func_004FF098(vu0_q, f32);
extern vu0_q func_004FF0F0(vu0_q, f32);
extern void func_00514640(Hero *, Axes *, f32 *, f32);
extern f32 func_005147B8(Hero *, void *, s32);
extern void func_00514B48(Hero *, f32, f32, f32);
extern void func_00514B88(Hero *, s32, s32);
extern void func_00514C58(Hero *, s32, s32);
extern void func_00514E68(Hero *, s32, s32);
extern void func_00515078(Hero *, s32, s32, s32);
extern s32 func_00515B70(Hero *, vu0_q *, vu0_q *, void *);
extern s32 func_0051C2B0(Hero *, f32);
extern void func_0051C2E8(Hero *, s32, f32);
extern void func_0051C7E8(Hero *);
extern void func_0051C8B0(Hero *, f32, f32, f32);
extern void func_0051CCC0(Hero *, s32, f32, f32, f32);
extern void func_0051D040(Hero *, f32, f32);
extern void func_0051D090(Hero *, f32);
extern void func_0051D170(Hero *, vu0_q *);
extern void func_0051D1D8(Hero *);
extern void func_0051D3D8(Hero *, s32);
extern void func_0051E840(Hero *, f32);
extern void func_0051ED78(Hero *);
extern void func_0051F378(Hero *);
extern void func_0051FFF8(Hero *, f32, f32, f32);
extern void func_00520170(Hero *);
extern void func_00520D40(Hero *, f32);
extern f32 func_00520DF8(Hero *, vu0_q *, s32);
extern void func_00520ED8(Hero *, s32, Moby *, s32);
extern void func_00520F80(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void func_00521880(Hero *, f32, f32, f32);
extern void func_00521AA0(Hero *);
extern void func_00521CD8(Hero *);
extern void func_00522670(Hero *);
extern void func_00524030(Hero *, s32, s32, s32, f32);
extern void func_005253B8(f32, Hero *, vu0_q *, vu0_q *);
extern void func_00525A30(Hero *, vu0_q *, vu0_q *);
extern f32 func_00525B60(Hero *, vu0_q *);
extern f32 func_00525D80(Hero *, vu0_q *);
extern void func_00525DE8(Hero *, vu0_q *, vu0_q *, f32);
extern void func_00525E98(Hero *, vu0_q *, vu0_q *, f32);
extern s32 func_005283B8(Hero *);
extern void func_0052CCF0(Hero *);
extern void func_0052D450(Hero *);
extern void func_0052DDB8(Hero *);
extern void func_0052E7A8(Hero *);
extern void func_0052F398(Hero *);
extern void func_0052FA18(Hero *);
extern void func_0052FFF8(Hero *);
extern void func_00530660(Hero *);
extern void func_005307F8(Hero *);
extern Gadget *func_00548D28(s32, s32);
extern s32 func_00444060(vu0_q *, s32, Moby *, f32, void *);
extern s32 func_00478098(Moby *);

static __inline__ f32 min_f(f32 a, f32 b) { return a > b ? b : a; }
static __inline__ f32 max_f(f32 a, f32 b) { return a < b ? b : a; }
/* The length of v. */
static __inline__ f32 vec_length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

static __inline__ vu0_q length_s(vu0_q v) {
    vu0_q saved[2];
    return vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved);
}
static __inline__ vu0_q distance_q(const vu0_q *a, const vu0_q *b) {
    return length_s(vu0_sub_xyz(*a, *b));
}
static __inline__ f32 vec_length_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 vec_dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    saved[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 vec_distance_sq(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    saved[0] = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), &saved[0]);
    return vu0_read_x(saved[0]);
}

static __inline__ void vec_copy(vu0_q *v, vu0_q a) { *v = a; }
static __inline__ vu0_q vec_sub(vu0_q a, vu0_q b) { return vu0_sub_xyz(a, b); }

/* vu0_set_z and vu0_set_xyz with the new lanes as the first argument: a call that makes them runs before the vector is read. */
static __inline__ vu0_q vec_set_z(vu0_q lane, vu0_q v) {
    return vu0_set_z(v, lane);
}

static __inline__ vu0_q vec_set_xyz(vu0_q a, vu0_q v) {
    return vu0_set_xyz(v, a);
}

static __inline__ vu0_q vec_set_w(vu0_q v, f32 w) {
    return vu0_set_w(v, vu0_w_float(w));
}

static __inline__ vu0_q set_z(vu0_q v, s32 z) { return vec_set_z(vu0_const_x(0x00000000), v); }
/* vec_polar(angle, length): (cos, sin, 0, 0) of angle times length. */
static __inline__ vu0_q polar_q(vu0_q lanes, f32 length) {
    f32 pair[4];
    vu0_lanes_xy(lanes, pair);
    return vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0));
}
#define vec_polar(angle, length) __extension__({ f32 length_ = (length); polar_q(vu0_call_c60(angle, vf15), length_); })

static __inline__ vu0_q sub_from(vu0_q b, vu0_q a) { return vu0_sub_xyz(a, b); }
static __inline__ s32 solve_time(f32 *t0, f32 *t1, f32 a, f32 b, f32 c) { return func_00474800(t0, t1, a * 0.5f, b, c); }

/* (x, y, 0, 0) from two float words. */
#define vec_const(x, y)                                \
    __extension__({                                    \
        vu0_q xy_ = vu0_pair_const_q(x, y);            \
        vu0_q zw_ = vu0_pair_const_q(0, 0);            \
        vu0_join(xy_, zw_);                            \
    })

/* The heading of v in the xy plane. */
static __inline__ f32 vec_angle_xy(vu0_q v) {
    return func_00454208(vec_x(v), vec_y(v));
}

/* The heading from b to a in the xy plane. */
static __inline__ f32 vec_heading(vu0_q a, vu0_q b) {
    return func_00454208(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* The strength and damping of a joint's spring. */
static __inline__ void set_gains(Hero *p, s32 joint, f32 strength, f32 damping) {
    p->f880[joint].f44 = strength;
    p->f880[joint].f48 = damping;
}

/* Stops the sound in handle when it still plays on moby. */
static __inline__ void stop_sound(s32 *handle, Moby *moby) {
    Sound *sound = func_004546C8(*handle);
    if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
        func_004E2A48(*handle);
        *handle = -1;
    }
}

/* A rate per second squared, a speed or an acceleration, scaled to this frame. */

static __inline__ f32 scaled(f32 rate, f32 value, f32 step) { return rate * value * step; }
static __inline__ f32 ratio(f32 a, f32 b) { return a / b; }

static __inline__ s32 is_waiting(Hero *p) {
    s32 r = p->f25CC == 1 || p->f25CC == 0x1D || p->f2ECE != 0 || p->f2ED0 != 0;
    return (u8)r;
}
static __inline__ s32 more(f32 a, f32 b) { s32 r = a > b; return (u8)r; }
static __inline__ s32 less(f32 a, f32 b) { s32 r = a < b; return (u8)r; }
typedef struct { u8 f; } Flag;
static __inline__ s32 is_below_hop(Hero *p) {
    Flag r;
    r.f = 0;
    if (vec_z(p->fA0.q) < vec_z(p->f440.q)) {
        r.f = p->f4E8 < 0x29;
    }
    return r.f;
}
static __inline__ s32 is_below_rail(Hero *p) {
    s32 r = 0;
    if (vec_z(p->fA0.q) < vu0_lane_z(p->f440.q) && p->f2CC < 1.0f) {
        r = 1;
    }
    return (u8)r;
}
static __inline__ s32 is_below_start(Hero *p) { s32 r = vu0_lane_z(p->fA0.q) < p->f1D00; return (u8)r; }

/* Runs the movement of the hero's current state, directly or through the state's own handler.
   Restarts the timers at 0x378 and 0x37C when the sub-state or the animation changed.
   sparkVel, direction and grip are read before they are set, as on the disc: only their w lane is left. */
void func_00528698(Hero *p) {
    Moby *moby = p->f2EF0;
    s32 oldSubstate = p->f25D0;
    f32 length;
    s32 oldSequence = moby->f54;
    vu0_q toTarget;
    s32 vf15;

    switch (p->f25CC) {
    case 0x99:
        if (p->f25D8 == 0x7E) {
            func_00530660(p);
            break;
        }
        p->f3A0 = 2;
        if (p->f25D8 == 0x76) {
            p->f14->f38(p);
            break;
        }
        if (p->f25D8 == 0x7A) {
            p->f14->f38(p);
            break;
        }
        if (p->f25D8 == 0x7B) {
            p->f14->f38(p);
            break;
        }
        if (p->f25D8 == 0x68) {
            p->f14->f38(p);
            break;
        }
    case 0: case 1: case 3: case 4: case 0x1C: case 0x1D: case 0x1E: case 0x39:
    case 0x6F: case 0x7F: case 0x94: case 0x95: case 0x96: case 0x97:
        func_0052CCF0(p);
        break;
    case 0x7E:
        func_00530660(p);
        break;
    case 0x32: case 0x33: case 0x34:
        func_005307F8(p);
        break;
    case 0x75: {
        s32 n = 10 - p->f370 / 3;
        func_00515078(p, n > 8 ? 8 : n, 0, 0);
        p->f130 = vec_set_z(vu0_const_x(0x00000000), p->f130);
        length = vec_length_xy(p->f130) * 0.90400004f;
        p->f130 = func_004FF098(p->f130, length);
        func_0051D3D8(p, 0);
        break;
    }
    case 0x74:
        func_00514B88(p, 0xF, 0x1E);
        p->f130 = vec_set_z(vu0_const_x(0x00000000), p->f130);
        length = vec_length_xy(p->f130) * 0.90400004f;
        p->f130 = func_004FF098(p->f130, length);
        func_0051D3D8(p, 0);
        func_00522670(p);
        break;
    case 0x6A: case 0x81: {
        f32 speed;
        vu0_q v;
        vu0_store_x_star(&speed, length_s(p->f1A0));
        func_00476080(&speed, 0.0f, scaled(D_0021DE80.rate, 4.0f, p->f25C4));
        v = vu0_resize_at(&p->f1A0, speed);
        p->f1A0 = v;
        p->f130 = v;
        if (func_00453CE8(&p->f1E30) == 2) {
            vu0_q start;
            vu0_q velocity;
            vu0_q offset;
            func_0046D258(p->f2EF0, 4, &start);
            offset = vec_const(0x3ECCCCCD, 0);
            offset = vu0_turn_self(offset, p->f2EF0->fC0);
            start = vu0_add_xyz(start, offset);
            velocity = p->f150.q;
            offset = vu0_resize_at(&offset, scaled(D_0021DE7C.rate, 1.5f, p->f25C4));
            velocity = vu0_add_xyz(velocity, offset);
            velocity = vu0_add_z(velocity, vu0_float_x(scaled(D_0021DE7C.rate, 2.0f, p->f25C4)));
            func_004936E0(&start, &velocity, 0x88A0A0A0, 25200.0f, -1.0f);
            if (p->f370 < 0x21) {
                p->f1E30 = func_00472E70(2, 4) + p->f370 / 5;
            } else if (p->f370 >= 0x3B) {
                p->f1E30 = func_00472E70(8, 17);
            }
        }
        p->f1E3C = MIN(p->f1E3C, 0.0f);
        func_00476080(&p->f1E3C, -(scaled(D_0021DE7C.rate, 1.5f, p->f25C4)), scaled(D_0021DE80.rate, 1.5f, p->f25C4));
        p->f130 = vec_set_z(vu0_load_x(p->f1E3C), p->f130);
        break;
    }
    case 0x35: case 0x36:
        if (p->f25CC == 0x36) {
            func_00514B88(p, 0xF, 0x1E);
        }
        if (p->f1B4 > scaled(D_0021DE7C.rate, 1.5f, p->f25C4)) {
            func_00514E68(p, 4, 0xC);
        }
        if (p->f25CC == 0x35 && p->f1B4 > D_0021DE7C.rate * p->f25C4) {
            func_00514C58(p, 0, 1);
        }
        if (p->f1E4A != 0) {
            s32 n;
            p->f1E4A--;
            n = p->f1E4A >> 3;
            func_00515078(p, n > 6 ? 6 : n, 0, 0);
        }
        p->f640 = 0.6f;
        func_0051C2E8(p, 0, scaled(D_0021DE7C.rate, 3.0f, p->f25C4));
        if (p->f2F00->f1D4 == 0) {
            p->f1780 = MAX(p->f1780, scaled(D_0021DE7C.rate, 3.0f, p->f25C4) * 0.5f);
        }
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.007f, p->f25C4), scaled(D_0021DE74.rate, 0.08f, p->f25C4), scaled(D_0021DE7C.rate, 5.2359877f, p->f25C4));
        func_00453CE8(&p->f1C48);
        if (p->f25CC == 0x35) {
            if (p->f2F00->f1D4 != 0 && p->f1C48 != 0) {
                p->f1780 = scaled(D_0021DE7C.rate, 3.0f, p->f25C4);
            }
            if (ABSF(p->f17A8) > 0.7853982f) {
                p->f1780 = 0.0f;
            }
            func_0051D040(p, scaled(D_0021DE80.rate, 4.0f, p->f25C4), scaled(D_0021DE80.rate, 5.0f, p->f25C4));
            p->f130 = vec_set_xyz(vec_polar(p->fB0.f[2], p->f1784 * func_005147B8(p, D_003D4238, 0x1E) * 5.5f), p->f130);
        } else {
            p->f1784 = 0.0f;
            qzero_r(&p->f130);
        }
        if (p->f25CC == 0x35 && p->f64C == 0 && p->f658 > 0.0f && p->f658 < 10.0f) {
            func_00515078(p, 4, 1, 0);
        }
        func_00520D40(p, scaled(D_0021DE80.rate, 4.2f, p->f25C4));
        func_0051D3D8(p, 0);
        func_00522670(p);
        break;
    case 2: case 0x72:
        func_0052D450(p);
        break;
    case 7: case 9: case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF:
    case 0x10: case 0x11: case 0x12: case 0x1B: case 0x38: case 0x67: case 0x69: case 0x70: case 0x83:
        func_0052DDB8(p);
        break;
    case 0x13:
        func_0052FA18(p);
        break;
    case 0x91:
        func_0052FFF8(p);
        break;
    case 0x92:
        if (p->f3B2 != 0) {
            f32 t;
            f32 span = 17.0f;
            if ((t = (p->f3B2 - 0x21) / span) >= -0.2f) {
                f32 s = MAX(MIN(t, 1.0f), 0.5f);
                p->f2E34 = 1;
                p->f100 = s;
                p->f104 = s;
                p->f108 = MAX(MIN(t, 1.0f), 0.9f);
            }
        }
        p->f130 = *(vu0_q *)D_L00_00222390;
        break;
    case 0x22:
        if (D_00171DB8.fA8[p->f2F10] != 0
            || (is_waiting(p)
                && (p->f2662 != 0 || p->f266D == 0))) {
            p->f1790 = p->f1970;
            p->f17A0 = p->f19B0;
        } else if (p->f5F4 != 0) {
            p->f1790 = p->f2CF0;
            p->f17A0 = p->f2CE8;
        }
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.037f, p->f25C4), scaled(D_0021DE74.rate, 0.13f, p->f25C4), scaled(D_0021DE7C.rate, 12.217304f, p->f25C4));
        break;
    case 0x7D: { {
        vu0_q hitPos;
        vu0_q pos;
        vu0_q push;
        f32 turn;
        f32 roll;
        s32 n;
        s32 i;
        Axes axes;
        p->f2E54 = 0x19;
        func_00520ED8(p, 4, p->f2EF0, 0xD);
        func_00439288(0x16, p->f2F00);
        func_0051C2E8(p, 0, 1.0f);
        p->f1780 = scaled(p->f2FC0 * 11.5f, D_0021DE7C.rate, p->f25C4);
        func_00514640(p, &axes, &p->f1DF0, scaled(D_0021DE74.rate, 0.17f, p->f25C4));
        turn = scaled(D_0021DE7C.rate, 1.2217305f, p->f25C4) * p->f2E08 * axes.x;
        if (D_0021EEA8.v == 0 && p->f370 < 0x32) {
            p->f1780 = scaled(p->f2FC0 * 30.0f, D_0021DE7C.rate, p->f25C4);
        }
        {
            s32 frames = 0x2A;
            if (p->f370 < frames) {
                turn *= (f32)p->f370 / (f32)frames;
            }
        }
        if (p->f2E08 > 0.2f) {
            func_0051C8B0(p, 0.0f, 0.0f, turn);
        }
        func_0051D040(p, scaled(p->f2FC0 * 100.0f, D_0021DE80.rate, p->f25C4), scaled(p->f2FC0 * 15.0f, D_0021DE80.rate, p->f25C4));
        func_0051D090(p, 99999.0f);
        p->f17A0 = p->f5F8 = p->fB0.f[2];
        if (D_0021EEA8.v != 0) {
            pos = p->f280;
            func_005253B8(-0.17f, p, &pos, &pos);
            func_00476268(&p->fA0.q, &pos, &p->f1E00, scaled(D_0021DE74.rate, 0.04f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 7.5f, p->f25C4));
        } else {
            func_004761C8(&p->fA0.f[2], &p->f1E00, p->f2C8 + 0.17f, scaled(D_0021DE74.rate, 0.04f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 7.5f, p->f25C4));
        }
        hitPos = vu0_scale_xyz(p->f150.q, vu0_const_x(0x40400000));
        hitPos = vu0_add_xyz(hitPos, p->fF0);
        n = func_00444060(&hitPos, 0, p->f2EF0, 0.57f, 0);
        if (n != 0) {
            push = p->f150.q;
            push = vu0_scale_xyz(push, vu0_const_x(0x40E00000));
            for (i = 0; i < n; i++) {
                if (func_00478000(D_0023ED00[i]) != 0 || func_00478098(D_0023ED00[i]) != 0
                    || D_0023ED00[i]->fBC == 0x1080 || D_0023ED00[i]->fBC == 0x10AA
                    || D_0023ED00[i]->fBC == 0x10AD || D_0023ED00[i]->fBC == 0x10AE) {
                    func_00474E58(D_0023ED00[i], p->f2EF0, 0x800, 1.0f, p->fA0.q, push);
                }
            }
        }
        if (p->f1AE0 == 1) {
            p->f3F4 = 2;
        }
        set_gains(p, 0, scaled(D_0021DE74.rate, 0.017f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4));
        set_gains(p, 2, scaled(D_0021DE74.rate, 0.025f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4));
        set_gains(p, 3, scaled(D_0021DE74.rate, 0.03f, p->f25C4), scaled(D_0021DE74.rate, 0.27f, p->f25C4));
        roll = turn * 27.0f;
        roll = CLAMP(roll, -1.7f, 1.7f);
        p->f880[0].f0 = -roll;
        p->f880[3].f8 = roll * 0.5f;
        p->f880[2].f8 = roll * 0.5f;
        if (D_0021EE54.v != 1 && p->f2F10 < 2) {
            D_0020B500[p->f2F10].fC++;
        }
        break;
    }
    }
    case 0x27: case 0x28: case 0x29: case 0x2A: case 0x3E: case 0x3F: {
        vu0_q point;
        vu0_q point2;
        vu0_q toNext;
        s32 hasBoard;
        s32 canLean;
        s32 falling;
        s32 next;
        s32 i;
        f32 step;
        if (p->f25CC != 0x28 && p->f25CC != 0x3F && p->f25CC != 0x29 && p->f25CC != 0x3E) {
            func_00520ED8(p, 0, p->f2EF0, 0);
        } else {
            stop_sound(&p->f2D30, p->f2EF0);
        }
        func_00474BB0(p->f2EF0, p->fA0.q, 0x400000, 0, 1.3f, 1.0f, 1.0f, 1, 0);
        if (p->f25CC == 0x27 || p->f25CC == 0x2A) {
            vu0_q sparkPos;
            vu0_q sparkVel;
            f32 angle;
            vec_copy(&sparkPos, p->fA0.q);
            angle = func_00454328(p->f4BC, func_00472F10(0.0f, 0.5235988f));
            vec_copy(&sparkVel, vec_set_xyz(vec_polar(angle, func_00472EB8(scaled(D_0021DE7C.rate, 4.0f, p->f25C4), scaled(D_0021DE7C.rate, 7.0f, p->f25C4))), sparkVel));
            vec_copy(&sparkVel, vec_set_z(vu0_float_x(func_00472EB8(scaled(D_0021DE7C.rate, 3.0f, p->f25C4), scaled(D_0021DE7C.rate, 5.0f, p->f25C4))), sparkVel));
            vec_copy(&sparkVel, vec_set_w(sparkVel, -(scaled(D_0021DE80.rate, 30.0f, p->f25C4))));
            func_00493080(&sparkPos, &sparkVel, 0, -1.0f, 0.0f);
        }
        canLean = 0;
        hasBoard = func_00548D28(p->f2318, 0)->f2E != 0;
        if (p->f2318 == 0xE) {
            hasBoard = 0;
        }
        if (hasBoard) {
            canLean = p->f2658 != 0;
        }
        func_00495FB8(p->f4A0, &p->fA0.q, &p->f440.q, &p->f4A4, &p->f4A8, p->f4C4, 999.0f, 2.0f, 2.5f);
        if (p->f4D0 != 0) {
            func_00495FB8(p->f4D4, &p->fA0.q, &p->f480, &p->f4D8, &p->f4DC, p->f4E0, 999.0f, 2.0f, 2.5f);
        }
        falling = 0;
        if (p->f2CC > 1.0699999f && p->f25CC != 0x28 && p->f25CC != 0x3F && p->f25CC != 0x3E && p->f4D0 == 0) {
            falling = p->f374 >= 0x1A;
        }
        if (falling) {
            p->f538 += p->f25C4;
        } else {
            p->f538 = 0;
        }
        if (p->f4B0 != 0) {
            p->f4B0 += p->f25C4;
        }
        if (p->f4B0 != 0 || falling) {
            p->f130 = p->f160.q;
            if (p->f25CC == 0x28 || p->f25CC == 0x29 || p->f25CC == 0x3F) {
                func_0051ED78(p);
                break;
            }
            if (less(vec_length_xy(p->f130), scaled(D_0021DE7C.rate, 2.5f, p->f25C4))) {
                func_00476080(&p->f1784, scaled(D_0021DE7C.rate, 4.0f, p->f25C4), scaled(D_0021DE80.rate, 40.0f, p->f25C4));
                p->f130 = vu0_set_xy(p->f130, vec_polar(p->f4BC, p->f1784));
            }
            p->f130 = vu0_sub_z(p->f130, vu0_float_x(scaled(D_0021DE80.rate, 22.0f, p->f25C4)));
            break;
        }
        step = p->f4B4 * (f32)p->f4B8;
        if (p->f25CC == 0x3E) {
            step = p->f50C * (f32)p->f4B8;
        }
        func_00496170(p->f4A0, &point, &p->f4A4, &p->f4A8, step, p->f4C4);
        if (p->f4D0 != 0) {
            func_00496170(p->f4D4, &point2, &p->f4D8, &p->f4DC, step, p->f4E0);
        }
        if (p->f374 >= 0x4C) {
            vu0_q ahead;
            vu0_q ahead2;
            s32 index;
            f32 t;
            s32 end;
            f32 distance = p->f1B0 * 25.333334f;
            ahead = p->fA0.q;
            index = p->f4A4;
            t = p->f4A8;
            end = func_00496170(p->f4A0, &ahead, &index, &t, distance, p->f4C4);
            ahead2 = p->fA0.q;
            index = p->f4A4;
            t = p->f4A8;
            end |= func_00496170(p->f4A0, &ahead2, &index, &t, distance + 0.1f, p->f4C4);
            if ((end == 0 || p->f4C4 != 0) && p->f25CC == 0x27) {
                f32 lean = func_00454370(p->f4BC, vec_heading(ahead2, ahead)) * 0.47f;
                lean = MIN(lean, 0.7853982f);
                lean = MAX(lean, -0.7853982f);
                set_gains(p, 0, 0.03f, 0.2f);
                if (p->f4CC != 0) {
                    p->f880[0].f4 = -lean;
                } else {
                    p->f880[0].f4 = lean;
                }
            }
        }
        if (p->f25CC != 0x28 && p->f25CC != 0x3F && p->f25CC != 0x3E && p->f25CC != 0x29) {
            p->f880[0].f0 = func_00454208(vec_length_xy(p->f150.q), vu0_lane_z(p->f150.q));
        }
        if (hasBoard) {
            set_gains(p, 3, scaled(D_0021DE74.rate, 0.017f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4));
            set_gains(p, 1, scaled(D_0021DE74.rate, 0.027f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4));
            set_gains(p, 2, scaled(D_0021DE74.rate, 0.027f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4));
            if (p->f25CC == 0x3F) {
                p->f880[2].f48 = p->f880[2].f44 = scaled(D_0021DE74.rate, 0.5f, p->f25C4);
            }
            p->f880[2].f8 = func_00454370(p->f2EFC->f18, p->fB0.f[2]);
        }
        next = func_00496118(p->f4A0, p->f4A4, p->f4B8, p->f4C4);
        toNext = vu0_sub_xyz((next + p->f4A0->points)->q, point);
        if (vec_length(toNext) < 0.001f) {
            s32 switched = 0;
            for (i = 0; i < D_00221458; i++) {
                if (D_00221454[i].f18 == 0) {
                    f32 distance = vec_distance_sq(D_00221454[i].f10->points[0].q, (next + p->f4A0->points)->q);
                    f32 height = vu0_lane_z(p->fA0.q) - vu0_lane_z(D_00221454[i].f10->points[0].q);
                    if (distance < 0.25f && height < 0.9f) {
                        p->f4A0 = D_00221454[i].f10;
                        p->f14->f3C(p, 0x27, 1, 0, 1);
                        switched = 1;
                        break;
                    }
                }
            }
            if (!switched && p->f4A4 == next) {
                p->f4B0 = 1;
                break;
            }
        } else {
            p->f4BC = vec_angle_xy(toNext);
            p->f4C0 = func_00454208(vec_length_xy(toNext), vec_z(toNext));
        }
        p->f17A0 = func_00454328(p->f4BC, p->f4C8);
        if (p->f25CC != 0x3F) {
            p->f53C = 0;
        }
        func_0051CCC0(p, p->f53C, scaled(D_0021DE74.rate, 0.015f, p->f25C4), scaled(D_0021DE74.rate, 0.15f, p->f25C4), scaled(D_0021DE7C.rate, 6.2831855f, p->f25C4));
        if (((p->f25CC == 0x28 || p->f25CC == 0x29 || p->f25CC == 0x3F) && p->f1D0C == 0) || p->f25CC == 0x3E) {
            if (p->f504 != 0) {
                f32 angle = vec_heading(p->f490, p->fA0.q);
                if (func_00454410(p->fB0.f[2], angle) < 1.5707964f) {
                    p->f17A0 = angle;
                    func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.04f, p->f25C4), scaled(D_0021DE74.rate, 0.2f, p->f25C4), scaled(D_0021DE7C.rate, 6.2831855f, p->f25C4));
                }
            }
            if (p->f4D0 != 0 && p->f4E8 < 0x29) {
                f32 t0;
                f32 t1;
                vu0_q delta;
                vu0_q before;
                vu0_q after;
                vu0_q rise;
                p->f4E8++;
                t1 = ratio(p->f4E8, 40.0f);
                t0 = ratio(p->f4E8 - 1, 40.0f);
                delta = vu0_sub_xyz(point, point2);
                before = vu0_scale_xyz(delta, vu0_float_x(t0));
                after = vu0_scale_xyz(delta, vu0_float_x(t1));
                rise = vu0_sub_xyz(point, p->f440.q);
                p->fA0.q = vu0_add_z(p->fA0.q, vu0_float_x(vec_z(after) - vec_z(before)));
                delta = vu0_sub_xyz(vu0_add_xyz(point2, after), p->fA0.q);
                p->fA0.q = vu0_add_z(p->fA0.q, vu0_float_x(vec_z(rise)));
                p->f130 = vu0_copy_x(p->f130, delta);
                p->f130 = vu0_copy_y(p->f130, delta);
                if (is_below_hop(p)) {
                    p->fA0.q = vu0_max_z(p->fA0.q, vu0_float_x(vec_z(p->f440.q)));
                }
            } else {
                vu0_q delta;
                vu0_q rise = vu0_sub_xyz(point, p->f440.q);
                p->f130 = vu0_copy_x(p->f130, rise);
                p->f130 = vu0_copy_y(p->f130, rise);
                p->fA0.q = vu0_add_z(p->fA0.q, vu0_float_x(vec_z(rise)));
                delta = vec_sub(p->f440.q, p->fA0.q);
                delta = set_z(delta, 0);
                if (more(vec_length(delta), D_0021DE7C.rate * p->f25C4)) {
                    delta = vu0_resize_at(&delta, D_0021DE7C.rate * p->f25C4);
                }
                p->fA0.q = vu0_add_xy(p->fA0.q, delta);
            }
            if (p->f25CC == 0x3E) {
                p->f130 = vu0_sub_z(p->f130, vu0_float_x(scaled(D_0021DE80.rate, 23.0f, p->f25C4)));
            } else {
                func_0051ED78(p);
            }
        } else {
            vu0_q behind;
            s32 index;
            f32 t;
            f32 slope;
            f32 target;
            f32 lean;
            f32 limit;
            f32 gap;
            vu0_q delta;
            p->f4D0 = 0;
            limit = scaled(D_0021DE7C.rate, 14.0f, p->f25C4);
            lean = 0.0f;
            if (p->f2E08 > 0.2f && canLean) {
                func_0051C2E8(p, 0, 1.0f);
                lean = func_00454370(p->f17A0, p->f4BC);
                lean = MIN(lean, 0.7853982f);
                lean = MAX(lean, -0.7853982f);
            }
            func_00476678(&p->f510, lean, &p->f514, scaled(D_0021DE74.rate, 0.015f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), 0.0f, 0);
            func_00476080(&p->f4F0, limit, scaled(D_0021DE80.rate, 17.0f, p->f25C4));
            index = p->f4A4;
            t = p->f4A8;
            behind = p->fA0.q;
            func_00496170(p->f4A0, &behind, &index, &t, 0.3f, p->f4C4);
            slope = func_00454208(vec_length_xy(vu0_sub_xyz(p->f440.q, behind)), vu0_lane_z(behind) - vu0_lane_z(p->f440.q));
            target = 0.0f;
            if (slope > 0.0f) {
                f32 steep = slope * 1.9098593f;
                target = steep * scaled(D_0021DE7C.rate, -2.5f, p->f25C4);
                if (slope > 0.2617994f) {
                    p->f4EC = 0;
                } else if (slope < 0.13962634f && p->f4EC == 0) {
                    p->f4EC = -1;
                }
            } else {
                f32 steep = -slope * 2.864789f;
                target = steep * scaled(D_0021DE7C.rate, 8.0f, p->f25C4);
                if (slope < -0.19198622f) {
                    p->f4EC = 1;
                } else if (slope > -0.12217305f && p->f4EC == 1) {
                    p->f4EC = -1;
                }
            }
            if (p->f4E4 < target) {
                func_00476080(&p->f4E4, target, scaled(D_0021DE80.rate, 9.0f, p->f25C4));
            } else {
                func_00476080(&p->f4E4, target, scaled(D_0021DE80.rate, 2.0f, p->f25C4));
            }
            p->f4E4 = CLAMP(p->f4E4, scaled(D_0021DE7C.rate, -2.5f, p->f25C4), scaled(D_0021DE7C.rate, 14.0f, p->f25C4));
            p->f4B4 = MAX(p->f4F0 + p->f4E4, 0.0f);
            p->f130 = vu0_sub_xyz(point, p->f440.q);
            delta = vu0_sub_xyz(p->f440.q, p->fA0.q);
            {
                f32 speed = scaled(D_0021DE7C.rate, 7.0f, p->f25C4);
                toTarget = delta;
                gap = -vec_length(toTarget);
                func_004761C8(&gap, &p->f51C, 0.0f, scaled(D_0021DE74.rate, 0.03f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), speed);
            }
            length = vec_length(toTarget);
            p->f51C = MIN(p->f51C, length);
            if (p->f51C < length) {
                toTarget = vu0_resize_copy(vu0_from_quad(delta), p->f51C);
            }
            p->fA0.q = vu0_add_xyz(p->fA0.q, toTarget);
            if (is_below_rail(p)) {
                p->fA0.q = vu0_max_z(p->fA0.q, vu0_float_x(vu0_lane_z(p->f440.q)));
            }
        }
        if (p->f25CC == 0x2A && p->f370 < 0x11) {
            HitQuery query;
            vu0_q direction;
            vu0_q from;
            f32 angle = func_00454328(p->f4BC, func_00472F10(0.34906584f, 0.61086524f));
            direction = vec_set_xyz(vec_polar(angle, 1.0f), direction);
            func_00474B88(&query, p->f2EF0, 0x800, direction, 1.0f);
            from = p->fA0.q;
            from = vu0_add_z(from, vu0_const_x(0x3F19999A));
            func_00444060(&from, 0x1000, p->f2EF0, 1.0f, &query);
        }
        break;
    }
    case 0x78:
        p->f17A0 = p->f2DC;
        p->f1780 = scaled(D_0021DE7C.rate, 5.5f, p->f25C4);
        func_0051E840(p, scaled(D_0021DE80.rate, 25.0f, p->f25C4));
        func_005253B8(scaled(D_0021DE80.rate, 18.0f, p->f25C4), p, &p->f130, &p->f170);
        break;
    case 6: case 0x2C:
        if (p->f25CC == 0x2C) {{
            Vec angles;
            f32 lean = 0.0f;
            if (p->f2CC > 4.0f) {
                lean = 0.43633232f;
            }
            angles.q = p->fB0.q;
            func_00476678(&angles.f[1], lean, &p->fC4, scaled(D_0021DE74.rate, 0.02f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 2.6179938f, p->f25C4), 0);
            func_00476678(&angles.f[0], 0.0f, &p->fC0, scaled(D_0021DE74.rate, 0.02f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 2.6179938f, p->f25C4), 0);
            func_00514B48(p, p->fC0, p->fC4, 0.0f);
            if (p->f2CC > 1.0f) {
                p->f25D0 = 1;
            }
        }}
        func_0051C7E8(p);
        if (p->f3BA == 0) {
            func_0051F378(p);
        }
        func_00520170(p);
        func_005253B8(p->f1E80, p, &p->f130, &p->f130);
        if (func_00525D80(p, &p->f130) < -(scaled(D_0021DE7C.rate, 50.0f, p->f25C4))) {
            func_00525DE8(p, &p->f130, &p->f130, -(scaled(D_0021DE7C.rate, 50.0f, p->f25C4)));
        }
        break;
    case 0x76:
        if (p->f25D0 != 8) {
            p->f2664 = 1;
            func_00476080(&p->f1E88, p->f1E90, scaled(D_0021DE80.rate, 8.726646f, p->f25C4));
            func_00476080(&p->f1E8C, p->f1E94, scaled(D_0021DE80.rate, 8.726646f, p->f25C4));
            func_00514B48(p, p->f1E88, p->f1E8C, 0.0f);
            length = vec_length_xy(p->f130) * 0.88f;
            p->f130 = func_004FF098(p->f130, length);
            func_005253B8(p->f1E80, p, &p->f130, &p->f130);
            if (func_00525D80(p, &p->f130) < -(scaled(D_0021DE7C.rate, 50.0f, p->f25C4))) {
                func_00525DE8(p, &p->f130, &p->f130, -(scaled(D_0021DE7C.rate, 50.0f, p->f25C4)));
            }
        }
        break;
    case 0x16: case 0x90: {
        f32 speed = func_00525B60(p, &p->f130);
        f32 drop = scaled(D_0021DE80.rate, 4.0f, p->f25C4);
        if (p->f2FE == 0 && p->f370 >= 0x9) {
            drop = scaled(D_0021DE80.rate, 10.0f, p->f25C4);
        }
        speed -= drop;
        speed = MAX(speed, 0.0f);
        if (p->f437 != 0) {
            func_00521880(p, 3.7f, 0.0f, 0.35f);
        }
        func_00525E98(p, &p->f130, &p->f130, speed);
        func_005253B8(0.004f, p, &p->f130, &p->f130);
        break;
    }
    case 0x8E:
        p->f130 = 0;
        break;
    case 0x64: {
        vu0_q center;
        f32 distance;
        f32 limit;
        s32 n;
        s32 i;
        {
            vu0_q from = p->fA0.q;
            toTarget = vu0_sub_xyz(p->f1C10.q, from);
        }
        p->f17A0 = vec_angle_xy(toTarget);
        if (D_0021EEA8.v != 0) {
            distance = vec_length(toTarget);
        } else {
            distance = vec_length_xy(toTarget);
        }
        if (distance > 0.3f) {
            if (D_0021EEA8.v != 0) {
                limit = D_003D3898[0][3] * p->f2FC0;
                p->f2E08 = 1.0f;
                p->f1790 = p->f1C20;
                p->f1780 = distance;
                if (distance < limit) {
                    p->f1780 = scaled(D_003D3898[0][2] * p->f2FC0, D_0021DE7C.rate, p->f25C4);
                } else {
                    p->f1780 = scaled(D_003D3898[1][2] * p->f2FC0, D_0021DE7C.rate, p->f25C4);
                }
            } else {
                p->f2E08 = 1.0f;
                p->f17A0 = vec_angle_xy(toTarget);
                limit = D_003D3898[0][3] * p->f2FC0;
                p->f1780 = distance;
                if (distance < limit) {
                    p->f1780 = scaled(D_003D3898[0][2] * p->f2FC0, D_0021DE7C.rate, p->f25C4);
                } else {
                    p->f1780 = scaled(D_003D3898[1][2] * p->f2FC0, D_0021DE7C.rate, p->f25C4);
                }
            }
        } else {
            if (D_0021EEA8.v != 0) {
                p->f2E08 = 1.0f;
                p->f1790 = p->f1C20;
            } else {
                p->f17A0 = vu0_lane_w(p->f1C10.q);
                p->f2E08 = 1.0f;
            }
            p->f1780 = 0.0f;
        }
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.03f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 7.8539815f, p->f25C4));
        func_00520170(p);
        func_0051D040(p, scaled(D_0021DE80.rate, 37.0f, p->f25C4), scaled(D_0021DE80.rate, 30.0f, p->f25C4));
        if (D_0021EEA8.v != 0) {
            func_0051D170(p, &p->f1790);
        } else {
            func_0051D090(p, 99999.0f);
        }
        func_0051D3D8(p, 0);
        if (p->f2FE != 0) {
            func_005253B8(scaled(D_0021DE80.rate, 25.0f, p->f25C4), p, &p->f130, &p->f150.q);
            func_0051D1D8(p);
        } else {
            func_005253B8(scaled(D_0021DE80.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        center = p->fF0;
        n = func_00444060(&center, 0, p->f2EF0, p->f204 + 0.2f, 0);
        for (i = 0; i < n; i++) {
            Moby *hit = D_0023ED00[i];
            if (hit != 0 && hit->fBC == 0xCB) {
                func_00474E58(hit, p->f2EF0, 0x800, 100.0f, p->fF0, *(vu0_q *)D_L00_00222390);
            }
        }
        break;
    }
    case 0x65:
        {
            vu0_q pos = p->fA0.q;
            if (vec_dot(vu0_sub_xyz(p->f1C10.q, pos), p->f1A0) < 0.0f) {
                qzero_r(&p->f1A0);
            }
        }
        qzero_r(&p->f130);
        func_00520D40(p, scaled(D_0021DE80.rate, 27.0f, p->f25C4));
        func_0051D3D8(p, 0);
        if (p->f2FE != 0) {
            func_005253B8(scaled(D_0021DE80.rate, 25.0f, p->f25C4), p, &p->f130, &p->f150.q);
            func_0051D1D8(p);
        } else {
            func_005253B8(scaled(D_0021DE80.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        break;
    case 0x66: {
        vu0_q pos;
        vu0_q away;
        vu0_q next;
        s32 i;
        qzero_r(&p->f130);
        if (p->f1C34 == 0) {
            break;
        }
        if (p->f1C38 > 0) {
            if (p->f370 == 1) {
                func_004E2F98(0, 0, p->f2EF0, 0x10C3);
            }
            if (D_0021EE54.v == 1) {
                p->f422 = 2;
            }
            func_00476080(&p->f100, 0.0f, scaled(D_0021DE7C.rate, 8.0f, p->f25C4));
            func_00476080(&p->f104, 0.0f, scaled(D_0021DE7C.rate, 8.0f, p->f25C4));
            func_00476080(&p->f108, 2.0f, scaled(D_0021DE7C.rate, 8.0f, p->f25C4));
            p->f2E34 = 1;
            p->f1C38--;
        }
        if (p->f1C34 == 0) {
            break;
        }
        if (p->f1C38 != 0) {
            break;
        }
        p->f100 = 0.0f;
        p->f104 = 0.0f;
        pos = vu0_sub_xyz(p->f1C10.q, p->f2EF0->f10);
        vec_copy(&pos, vec_set_z(vu0_const_x(0x00000000), pos));
        next = vu0_resize_copy(pos, 0.3f);
        away = next;
        pos = vu0_add_xyz(pos, p->f1C3C->f10);
        pos = vu0_add_z(pos, vu0_const_x(0x3E4CCCCD));
        if (func_00444060(&pos, 1, p->f1C3C, 0.5f, 0) != 0) {
            for (i = 0; i < 8; i++) {
                next = vu0_add_xyz(pos, away);
                pos = next;
                if (func_00444060(&pos, 1, p->f1C3C, 0.5f, 0) == 0) {
                    break;
                }
            }
        }
        p->f1C34 = 0;
        func_00520F80(p, &pos, &p->f1C3C->fF0, 0, 1, 1, 0, 1);
        func_004E2F98(1, 0, p->f2EF0, 0x10C3);
        if (D_0021EE54.v == 1) {
            p->f422 = 0x32;
        }
        break;
    }
    case 0x8C: case 0x8D:
        func_00521880(p, 3.7f, 0.0f, 0.35f);
        p->f1780 = 0.0f;
        func_0051D040(p, scaled(D_0021DE80.rate, 17.7f, p->f25C4), scaled(D_0021DE80.rate, 17.7f, p->f25C4));
        qzero_r(&p->f130);
        func_00520D40(p, scaled(D_0021DE80.rate, 17.7f, p->f25C4));
        if (p->f2FE != 0) {
            func_005253B8(scaled(D_0021DE80.rate, 22.0f, p->f25C4), p, &p->f130, &p->f160.q);
            func_0051D1D8(p);
        } else {
            func_005253B8(scaled(D_0021DE80.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        if (p->f1F10 != 0) {
            p->f17A0 = vec_heading(p->f1F10->f10, moby->f10);
            func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.02f, p->f25C4), scaled(D_0021DE74.rate, 0.15f, p->f25C4), scaled(D_0021DE7C.rate, 6.2831855f, p->f25C4));
        }
        break;
    case 0x23:
        func_00521880(p, 3.7f, 0.0f, 0.35f);
        p->f1780 = 0.0f;
        func_0051D040(p, scaled(D_0021DE80.rate, 17.7f, p->f25C4), scaled(D_0021DE80.rate, 17.7f, p->f25C4));
        qzero_r(&p->f130);
        func_00520D40(p, scaled(D_0021DE80.rate, 17.7f, p->f25C4));
        if (p->f2FE != 0) {
            func_005253B8(scaled(D_0021DE80.rate, 22.0f, p->f25C4), p, &p->f130, &p->f160.q);
            func_0051D1D8(p);
        } else {
            func_005253B8(scaled(D_0021DE80.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        if (p->f1EA4 != 0) {
            p->f17A0 = vec_heading(p->f1EA4->f10, moby->f10);
            func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.02f, p->f25C4), scaled(D_0021DE74.rate, 0.15f, p->f25C4), scaled(D_0021DE7C.rate, 6.2831855f, p->f25C4));
        }
        break;
    case 0x24: {
        vu0_q target;
        vu0_q grip;
        f32 t0;
        f32 t1;
        f32 angle;
        f32 gap;
        f32 reach;
        target = p->f1EA4->f10;
        p->f1EB0 = vec_length(vu0_sub_xyz(p->fA0.q, target));
        p->f1EAC = 50.0f;
        if (p->f1EA0 > 0.0f) {
            p->f1EAC = p->f1EB0 / p->f1B0;
        }
        if (p->f25D0 == 0) {
            func_00476080(&p->f1EA0, scaled(D_0021DE7C.rate, 27.0f, p->f25C4), scaled(D_0021DE80.rate, 80.0f, p->f25C4));
            angle = vec_heading(p->f1EA4->f10, moby->f10);
            if (p->f360 != 0 && func_00454410(p->fB0.f[2], angle) > 1.5707964f) {
                angle = func_00454328(angle, 3.1415927f);
            }
            p->f17A0 = angle;
            func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.03f, p->f25C4), scaled(D_0021DE74.rate, 0.15f, p->f25C4), scaled(D_0021DE7C.rate, 7.330383f, p->f25C4));
        } else if (p->f25D0 == 1) {
            func_00476080(&p->f1EA0, 0.0f, scaled(D_0021DE80.rate, 42.0f, p->f25C4));
        }
        reach = p->f1EB0;
        gap = reach - 1.9f;
        reach = p->f1EA0;
        if (solve_time(&t0, &t1, -(scaled(D_0021DE80.rate, 42.0f, p->f25C4)), reach, -gap) > 0 && t0 > 0.0f) {
            p->f1EAC = t0;
            p->f25D0 = 1;
        }
        p->f3E2 = 3;
        if (p->f1EAC < 17.0f) {
            p->f1EB4 = 1;
        }
        if (p->f1EB4 != 0) {
            func_004765F8(0.0f, scaled(D_0021DE7C.rate, 3.8397243f, p->f25C4), &p->fB0.f[1], 0);
        } else {
            func_004765F8(func_00454328(-func_00454208(vec_length_xy(vu0_sub_xyz(p->fA0.q, target)), vu0_lane_z(target) - vu0_lane_z(p->fA0.q)), 1.5707964f),
                          scaled(D_0021DE7C.rate, 6.4577184f, p->f25C4), &p->fB0.f[1], 0);
        }
        angle = func_00454328(p->fB0.f[2], -1.5707964f);
        grip = vec_set_xyz(vec_polar(angle, -0.57f), grip);
        grip = vu0_add_xyz(grip, p->fA0.q);
        p->f130 = vu0_resize_copy(vu0_sub_xyz(p->f1EA4->f10, grip), p->f1EA0);
        if (p->f1EAC < 25.0f) {
            p->f130 = vu0_sub_z(p->f130, vu0_float_x(scaled(D_0021DE80.rate, 29.0f, p->f25C4) * (25.0f - p->f1EAC)));
        }
        break;
    }
    case 0x25: {
        vu0_q target;
        vu0_q delta;
        func_00476080(&p->f1EBC, p->f1EC0, scaled(D_0021DE7C.rate, 10.0f, p->f25C4));
        vec_copy(&p->f130, p->f150.q);
        p->f130 = vu0_scale_xyz(p->f130, vu0_const_x(0x3F666666));
        p->f130 = vu0_sub_z(p->f130, vu0_float_x(scaled(D_0021DE80.rate, 15.0f, p->f25C4)));
        target = p->f1EA4->f10;
        vu0_store_x_star(&p->f1EB0, distance_q(&p->fA0.q, &target));
        delta = vu0_add_xyz(p->fA0.q, p->f130);
        delta = vu0_sub_xyz(delta, target);
        delta = vu0_resize_at(&delta, p->f1EBC);
        p->f130 = vu0_sub_xyz(vu0_add_xyz(target, delta), p->fA0.q);
        break;
    }
    case 0x2B:
        func_0052E7A8(p);
        break;
    case 0x14:
        func_0052F398(p);
        break;
    case 0x15: case 0x85: {
        s32 hit;
        p->f1780 = 0.0f;
        if (p->f64C != 0 || p->f658 < (f32)D_003D3A68[p->f184C].f18) {
            p->f2309 = 2;
        }
        hit = 0;
        if ((p->f25D8 == 1 && p->f25E0 >= 0x12) || p->f2ECE != 0) {
            hit = 1;
        }
        if (!hit) {
            if (p->f1838 != 0 || p->f1834 != 0) {
                f32 turn;
                f32 turnBack;
                s32 near = 0;
                if (p->f2659 != 0) {
                    turn = func_00520DF8(p, &p->f1810, 0);
                    turnBack = func_00520DF8(p, &p->f1810, 1);
                } else {
                    turn = func_00454370(p->f183C, p->fB0.f[2]);
                    turnBack = func_00476548(p->f183C, p->fB0.f[2], 1);
                }
                if (turnBack < 4.363323f) {
                    near = 1;
                }
                if (turn > 0.0f) {
                    p->f640 = 1.0f / (turnBack + 1.0f);
                }
                p->f17A0 = p->f183C;
                p->f1790 = p->f1810;
                if (near) {
                    func_0051CCC0(p, 1, scaled(D_0021DE74.rate, 0.057f, p->f25C4), scaled(D_0021DE74.rate, 0.2f, p->f25C4), scaled(D_0021DE7C.rate, 16.929693f, p->f25C4));
                } else {
                    func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.057f, p->f25C4), scaled(D_0021DE74.rate, 0.2f, p->f25C4), scaled(D_0021DE7C.rate, 16.929693f, p->f25C4));
                }
            } else {
                s32 aim = 1;
                if (p->f25CC == 0x85 && p->f370 >= 0xA) {
                    aim = 0;
                } else if (p->f64C == 0 && p->f658 > 6.0f) {
                    aim = 0;
                }
                if (aim && p->f25CC == 0x15) {
                    func_0051FFF8(p, 14.0f, 0.5235988f, 0.7853982f);
                }
            }
        }
        if ((p->f64C == 0 || p->f2ECE != 0) && p->f2EF0->f54 == 0x2D) {
            f32 frame = 33.0f;
            if (p->f2ECE != 0) {
                frame = 32.0f;
            }
            if (func_0051C2B0(p, frame) != 0 && p->f25CC == 0x15) {
                func_00521CD8(p);
            }
        }
        func_0051D040(p, scaled(D_0021DE80.rate, 37.0f, p->f25C4), scaled(D_0021DE80.rate, 28.0f, p->f25C4));
        func_0051D090(p, 99999.0f);
        if (p->f2FE != 0) {
            func_005253B8(scaled(D_0021DE80.rate, 25.0f, p->f25C4), p, &p->f130, &p->f170);
        } else {
            func_005253B8(scaled(D_0021DE80.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        break;
    }
    case 0x17: case 0x18:
        p->f1790 = vu0_sub_xyz(p->f1DB0, p->f1DA0);
        p->f17A0 = vec_angle_xy(p->f1790);
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.04f, p->f25C4), scaled(D_0021DE74.rate, 0.2f, p->f25C4), scaled(D_0021DE7C.rate, 6.2831855f, p->f25C4));
        if (p->f2659 != 2) {
            func_004765F8(0.0f, scaled(D_0021DE7C.rate, 4.712389f, p->f25C4), &p->fB0.f[1], 0);
        }
        p->f130 = sub_from(p->fA0.q, p->f1DA0);
        p->f130 = func_004FF0F0(p->f130, scaled(D_0021DE7C.rate, 4.0f, p->f25C4));
        func_00476080(&p->f1DD0, vu0_lane_z(p->fA0.q), scaled(D_0021DE7C.rate, 3.0f, p->f25C4));
        break;
    case 0x19: case 0x1A: { {
        vu0_q side;
        vu0_q pos;
        vu0_q along;
        LedgeHit hit;
        vu0_q way;
        p->f1790 = vu0_sub_xyz(p->f1DB0, p->f1DA0);
        p->f17A0 = vec_angle_xy(p->f1790);
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.02f, p->f25C4), scaled(D_0021DE74.rate, 0.2f, p->f25C4), scaled(D_0021DE7C.rate, 4.712389f, p->f25C4));
        way = sub_from(p->f1DA0, p->f1DB0);
        along = vu0_copy(way);
        qzero_r(&p->f130);
        if (p->f25CC == 0x19) {
            side = vu0_cross_xyz(p->f270, along, p->f270);
        } else {
            side = vu0_cross_xyz(way, p->f270, way);
        }
        side = vu0_resize_line(side, 0.2f);
        pos = vu0_add_xyz(p->fA0.q, side);
        if (func_00515B70(p, &p->fA0.q, &p->fB0.q, 0) == 0) {
            break;
        }
        if (func_00515B70(p, &pos, &p->fB0.q, &hit) == 0) {
            break;
        }
        p->f130 = sub_from(p->fA0.q, hit.f0);
        p->f130 = vu0_resize_at(&p->f130, D_003D42B0[(s32)p->f658] * 1.5f);
        break;
    }
    }
    case 0x79:
        func_00476080(&p->f1784, 0.0f, scaled(D_0021DE80.rate, 24.0f, p->f25C4));
        if (D_0021EEA8.v != 0) {
            p->f130 = vu0_resize_at(&p->f1820, p->f1784);
            if (p->f2CC > 0.0f) {
                func_005253B8(scaled(D_0021DE80.rate, 25.0f, p->f25C4), p, &p->f130, &p->f170);
            } else {
                func_00525DE8(p, &p->f130, &p->f130, 0.0f);
            }
            p->f1790 = vu0_scale_xyz(p->f1820, vu0_const_x(0xBF800000));
        } else {
            p->f130 = vu0_set_xy(p->f130, vec_polar(p->f1840, p->f1784));
            if (p->f2CC > 0.0f) {
                p->f130 = vec_set_z(vu0_float_x(vu0_lane_z(p->f160.q) - scaled(D_0021DE80.rate, 25.0f, p->f25C4)), p->f130);
            } else {
                p->f130 = vec_set_z(vu0_const_x(0x00000000), p->f130);
            }
            p->f17A0 = func_00454328(p->f1840, 3.1415927f);
        }
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.05f, p->f25C4), scaled(D_0021DE74.rate, 0.2f, p->f25C4), scaled(D_0021DE7C.rate, 16.929693f, p->f25C4));
        break;
    case 0x8F: {
        f32 heading;
        f32 lean;
        func_0051C2E8(p, 0, scaled(D_0021DE7C.rate, 8.0f, p->f25C4));
        heading = p->f17A0;
        p->f17A0 = D_00229D98[0];
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.008f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 4.363323f, p->f25C4));
        p->f17A0 = heading;
        func_0051E840(p, scaled(D_0021DE80.rate, 15.0f, p->f25C4));
        lean = p->f17A8 * 0.7f;
        lean = MIN(lean, 1.2f);
        lean = MAX(lean, -1.2f);
        set_gains(p, 0, 0.017f, 0.33f);
        set_gains(p, 1, 0.015f, 0.25f);
        set_gains(p, 2, 0.015f, 0.25f);
        set_gains(p, 3, 0.008f, 0.25f);
        p->f880[0].f0 = CLAMP(-lean * 0.52f, -0.28f, 0.28f);
        p->f880[1].f8 = lean * 0.58f;
        p->f880[2].f0 = lean * -0.28f;
        p->f880[3].f8 = CLAMP(lean * 1.2f, -0.6f, 0.6f);
        p->f880[3].f0 = ABSF(lean) * 0.16f;
        p->f880[0].f4 = func_00454328(p->f880[0].f4, -0.12217305f);
        if (p->f2E08 > 0.1f) {
            f32 angle = func_00454370(p->f17A0, p->fB0.f[2]);
            f32 amount = p->f2E08 * 0.61086524f;
            p->f880[0].f0 = -func_00454158(angle) * amount;
            p->f880[0].f4 = func_00454328(p->f880[0].f4, func_00454140(angle) * amount);
            p->f880[0].f0 = CLAMP(p->f880[0].f0, -0.47123888f, 0.47123888f);
            p->f880[0].f4 = CLAMP(p->f880[0].f4, -0.47123888f, 0.47123888f);
        }
        func_005253B8(scaled(D_0021DE80.rate, 70.0f, p->f25C4), p, &p->f130, &p->f130);
        if (func_00525D80(p, &p->f130) < -(scaled(D_0021DE7C.rate, 11.0f, p->f25C4))) {
            func_00525DE8(p, &p->f130, &p->f130, -(scaled(D_0021DE7C.rate, 11.0f, p->f25C4)));
        }
        break;
    }
    case 8: {
        f32 rise;
        f32 speed;
        f32 scale;
        stop_sound(&p->f2D3C, p->f2EF0);
        func_00520ED8(p, 4, p->f2EF0, 0xD);
        scale = 0.72f;
        speed = scaled(D_0021DE7C.rate, 5.0f, p->f25C4);
        if (p->f2E1C != 0.0f) {
            scale = p->f2E1C;
        }
        rise = func_00525D80(p, &p->f130);
        func_0051C2E8(p, 0, speed);
        func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.025f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 12.566371f, p->f25C4));
        func_0051D040(p, scaled(D_0021DE80.rate, 15.0f, p->f25C4), scaled(D_0021DE80.rate, 7.0f, p->f25C4));
        func_0051D090(p, 99999.0f);
        func_00520170(p);
        func_00525A30(p, &p->f130, &p->f130);
        func_004761C8(&rise, &p->f1E98, -speed * scale, scaled(D_0021DE74.rate, 0.025f, p->f25C4), scaled(D_0021DE74.rate, 0.3f, p->f25C4), scaled(D_0021DE7C.rate, 17.0f, p->f25C4));
        func_005253B8(-rise, p, &p->f130, &p->f130);
        if (is_below_start(p)) {
            func_00476080(&p->f1D00, vu0_lane_z(p->fA0.q), scaled(D_0021DE7C.rate, 4.0f, p->f25C4));
        }
        break;
    }
    case 0x68:
        qzero_r(&p->f130);
        if (p->f2E4 - vu0_lane_z(p->fA0.q) > (f32)p->f1F70 * 0.5f) {
            func_00525A30(p, &p->f130, &p->f130);
            func_005253B8(scaled(D_0021DE7C.rate, 0.25f, p->f25C4), p, &p->f130, &p->f130);
            p->f130 = vec_set_z(vu0_float_x(-(scaled(D_0021DE7C.rate, 0.25f, p->f25C4))), p->f130);
        } else {
            func_00525A30(p, &p->f130, &p->f130);
            func_005253B8(D_0021DE7C.rate * p->f25C4, p, &p->f130, &p->f130);
            p->f130 = vec_set_z(vu0_float_x(-(D_0021DE7C.rate * p->f25C4)), p->f130);
        }
        break;
    case 0x7A:
        qzero_r(&p->f130);
        func_00525A30(p, &p->f130, &p->f130);
        func_005253B8(D_0021DE7C.rate * p->f25C4, p, &p->f130, &p->f130);
        break;
    case 0x7B:
        func_00521AA0(p);
        qzero_r(&p->f130);
        func_00525A30(p, &p->f130, &p->f130);
        func_005253B8(D_0021DE7C.rate * p->f25C4, p, &p->f130, &p->f130);
        break;
    case 0x31:
        if (func_005283B8(p) != 0 && (p->f648 & 2) != 0) {
            func_00524030(p, 0x24, 0, 0, 8.0f);
        }
        break;
    case 0x37:
        if (p->f2EF0->f54 == 0x1B) {
            func_0051CCC0(p, 0, scaled(D_0021DE74.rate, 0.137f, p->f25C4), scaled(D_0021DE74.rate, 0.25f, p->f25C4), scaled(D_0021DE7C.rate, 12.217304f, p->f25C4));
        } else {
            func_0051CCC0(p, 0, D_0021DE74.rate * p->f25C4, scaled(D_0021DE74.rate, 0.1f, p->f25C4), scaled(D_0021DE7C.rate, 24.434608f, p->f25C4));
        }
        break;
    case 0x62: case 0x63:
        qzero_r(&p->f130);
        break;
    }
    if (oldSubstate != p->f25D0) {
        p->f378 = 0;
    }
    if (oldSequence != moby->f54) {
        p->f37C = 0;
    }
}
