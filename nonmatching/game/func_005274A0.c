/* Not matching yet: BYTES 2043/18004 (597 words differ) (tools/try_func.py func_005274A0 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf7  */
#include "common.h"
#include "vu0.h"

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

extern TickScale D_0021DDEC;
extern TickScale D_0021DDF4;
extern TickScale D_0021DDF8;
typedef struct { s32 v; } S4;
extern S4 D_0021EE28;
typedef struct { s32 v; } S5;
extern S5 D_0021EDD4;
extern s32 D_00221358;
extern Rail *D_00221354;
extern s32 D_002212B0[2];
extern f32 D_00229C98[];
extern Moby *D_0023EC00[];
extern f32 D_003D3858[][4];
extern AttackRow D_003D3A28[];
extern u8 D_003D41F8[];
extern f32 D_003D4270[];
extern PlayerStats D_0020B480[];
extern GameSettings D_00171D38;

extern s32 func_00438C90(u32, void *);
extern s32 func_004534D0(s32 *);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern Sound *func_00453EB0(s16);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern s32 func_00473F28(f32 *, f32 *, f32, f32, f32);
extern void func_004742B0(void *, Moby *, s32, vu0_q, f32);
extern void func_004742D8(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void func_00474580(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern f32 func_004757A0(f32 *, f32, f32);
extern f32 func_004758E8(f32 *, f32 *, f32, f32, f32, f32);
extern void func_00475988(vu0_q *, vu0_q *, f32 *, f32, f32, f32);
extern f32 func_00475C68(f32, f32, s32);
extern f32 func_00475D18(f32, f32, f32 *, s32);
extern f32 func_00475D98(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 func_004776D8(Moby *);
extern void func_00492538(vu0_q *, vu0_q *, s32, f32, f32);
extern void *func_00492B90(vu0_q *, vu0_q *, s32, f32, f32);
extern s32 func_004954C0(Path *, s32, s32, s32);
extern s32 func_00495518(Path *, vu0_q *, s32 *, f32 *, f32, s32);
extern s32 func_00495FB8(Path *, vu0_q *, vu0_q *, s32 *, f32 *, s32, f32, f32, f32);
extern void func_004E1AE8(s32);
extern s32 func_004E2038(s32, s32, Moby *, s32);
extern vu0_q func_004FE028(vu0_q, f32);
extern vu0_q func_004FE080(vu0_q, f32);
extern void func_00513570(Hero *, Axes *, f32 *, f32);
extern f32 func_005136E8(Hero *, void *, s32);
extern void func_00513A78(Hero *, f32, f32, f32);
extern void func_00513AB8(Hero *, s32, s32);
extern void func_00513B88(Hero *, s32, s32);
extern void func_00513D98(Hero *, s32, s32);
extern void func_00513FA8(Hero *, s32, s32, s32);
extern s32 func_00514AA0(Hero *, vu0_q *, vu0_q *, void *);
extern s32 func_0051B130(Hero *, f32);
extern void func_0051B168(Hero *, s32, f32);
extern void func_0051B668(Hero *);
extern void func_0051B730(Hero *, f32, f32, f32);
extern void func_0051BB40(Hero *, s32, f32, f32, f32);
extern void func_0051BEC0(Hero *, f32, f32);
extern void func_0051BF10(Hero *, f32);
extern void func_0051BFF0(Hero *, vu0_q *);
extern void func_0051C058(Hero *);
extern void func_0051C258(Hero *, s32);
extern void func_0051D6C0(Hero *, f32);
extern void func_0051DBF8(Hero *);
extern void func_0051E1B8(Hero *);
extern void func_0051EE38(Hero *, f32, f32, f32);
extern void func_0051EFB0(Hero *);
extern void func_0051FB80(Hero *, f32);
extern f32 func_0051FC38(Hero *, vu0_q *, s32);
extern void func_0051FD18(Hero *, s32, Moby *, s32);
extern void func_0051FDC0(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void func_005206C0(Hero *, f32, f32, f32);
extern void func_005208E0(Hero *);
extern void func_00520B18(Hero *);
extern void func_005214B0(Hero *);
extern void func_00522E38(Hero *, s32, s32, s32, f32);
extern void func_005241C0(f32, Hero *, vu0_q *, vu0_q *);
extern void func_00524838(Hero *, vu0_q *, vu0_q *);
extern f32 func_00524968(Hero *, vu0_q *);
extern f32 func_00524B88(Hero *, vu0_q *);
extern void func_00524BF0(Hero *, vu0_q *, vu0_q *, f32);
extern void func_00524CA0(Hero *, vu0_q *, vu0_q *, f32);
extern s32 func_005271C0(Hero *);
extern void func_0052BAF8(Hero *);
extern void func_0052C240(Hero *);
extern void func_0052CBA8(Hero *);
extern void func_0052D598(Hero *);
extern void func_0052E188(Hero *);
extern void func_0052E808(Hero *);
extern void func_0052EDE8(Hero *);
extern void func_0052F450(Hero *);
extern void func_0052F5E8(Hero *);
extern Gadget *func_00548D28(s32, s32);
extern s32 func_00443A38(vu0_q *, s32, Moby *, f32, void *);
extern s32 func_00477770(Moby *);

static __inline__ f32 min_f(f32 a, f32 b) { return a > b ? b : a; }
static __inline__ f32 max_f(f32 a, f32 b) { return a < b ? b : a; }
/* The length of v; saved is the frame of the inline square root. */



static __inline__ f32 lane_zq(vu0_q v) {
    f32 r;
    vu0_q a;
    __asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
    return r;
}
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
static __inline__ void store_s(f32 *dst, vu0_q v) {
    vu0_q a;
    __asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "*r"(v));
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

static __inline__ vu0_q vec_set_z(vu0_q lane, vu0_q v) {
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(lane));
    return v;
}

static __inline__ vu0_q vec_add_z(vu0_q lane, vu0_q v) {
    __asm__("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(lane));
    return v;
}

static __inline__ vu0_q vec_sub_z(vu0_q lane, vu0_q v) {
    __asm__("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(lane));
    return v;
}

static __inline__ vu0_q vec_max_z(vu0_q lane, vu0_q v) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(lane));
    return v;
}

static __inline__ vu0_q vec_scale(vu0_q lane, vu0_q v) {
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(lane));
    return v;
}

static __inline__ vu0_q vec_set_x(vu0_q a, vu0_q v) {
    __asm__("vmove.x %0, %1" : "+j"(v) : "j"(a));
    return v;
}

static __inline__ vu0_q vec_set_y(vu0_q a, vu0_q v) {
    __asm__("vmove.y %0, %1" : "+j"(v) : "j"(a));
    return v;
}

static __inline__ vu0_q vec_set_xy(vu0_q a, vu0_q v) {
    __asm__("vmove.xy %0, %1" : "+j"(v) : "j"(a));
    return v;
}

static __inline__ vu0_q vec_set_xyz(vu0_q a, vu0_q v) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(a));
    return v;
}

static __inline__ vu0_q vec_set_w(vu0_q v, f32 w) {
    return vu0_set_w(v, vu0_w_float(w));
}

static __inline__ vu0_q vec_add_xy(vu0_q a, vu0_q v) {
    __asm__("vadd.xy %0, %0, %1" : "+j"(v) : "j"(a));
    return v;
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
static __inline__ s32 solve_time(f32 *t0, f32 *t1, f32 a, f32 b, f32 c) { return func_00473F28(t0, t1, a * 0.5f, b, c); }
/* qzero_r: ask/qzero_r.note.txt */
static __inline__ void vec_zero(void *v) { register vu0_q zero __asm__("$0"); *(vu0_q *)v = zero; }

/* (x, y, 0, 0) from two float words. */
#define vec_const(x, y)                                \
    __extension__({                                    \
        vu0_q xy_ = vu0_pair_const_q(x, y);            \
        vu0_q zw_ = vu0_pair_const_q(0, 0);            \
        vu0_join(xy_, zw_);                            \
    })

/* The heading of v in the xy plane. */
static __inline__ f32 vec_angle_xy(vu0_q v) {
    return func_004539F0(vec_x(v), vec_y(v));
}

/* The heading from b to a in the xy plane. */
static __inline__ f32 vec_heading(vu0_q a, vu0_q b) {
    return func_004539F0(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* The strength and damping of a joint's spring. */
static __inline__ void set_gains(Hero *p, s32 joint, f32 strength, f32 damping) {
    p->f880[joint].f44 = strength;
    p->f880[joint].f48 = damping;
}

/* Stops the sound in handle when it still plays on moby. */
static __inline__ void stop_sound(s32 *handle, Moby *moby) {
    Sound *sound = func_00453EB0(*handle);
    if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
        func_004E1AE8(*handle);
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
        r.f = p->f4E8 < 0x31;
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
   Restarts the timers at 0x378 and 0x37C when the sub-state or the animation changed. */
void func_005274A0(Hero *p) {
    Moby *moby = p->f2EF0;
    s32 oldSubstate = p->f25D0;
    f32 length;
    s32 oldSequence = moby->f54;
    vu0_q toTarget;
    s32 vf15;

    switch (p->f25CC) {
    case 0x99:
        if (p->f25D8 == 0x7E) {
            func_0052F450(p);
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
        func_0052BAF8(p);
        break;
    case 0x7E:
        func_0052F450(p);
        break;
    case 0x32: case 0x33: case 0x34:
        func_0052F5E8(p);
        break;
    case 0x75: {
        s32 n = 10 - p->f370 / 3;
        func_00513FA8(p, n > 8 ? 8 : n, 0, 0);
        p->f130 = vec_set_z(vu0_const_x(0x00000000), p->f130);
        length = vec_length_xy(p->f130) * 0.92f;
        p->f130 = func_004FE028(p->f130, length);
        func_0051C258(p, 0);
        break;
    }
    case 0x74:
        func_00513AB8(p, 0xF, 0x1E);
        p->f130 = vec_set_z(vu0_const_x(0x00000000), p->f130);
        length = vec_length_xy(p->f130) * 0.92f;
        p->f130 = func_004FE028(p->f130, length);
        func_0051C258(p, 0);
        func_005214B0(p);
        break;
    case 0x6A: case 0x81: {
        f32 speed;
        vu0_q v;
        store_s(&speed, length_s(p->f1A0));
        func_004757A0(&speed, 0.0f, scaled(D_0021DDF8.rate, 4.0f, p->f25C4));
        v = vu0_resize_at(&p->f1A0, speed);
        p->f1A0 = v;
        p->f130 = v;
        if (func_004534D0(&p->f1E30) == 2) {
            vu0_q start;
            vu0_q velocity;
            vu0_q offset;
            func_0046C978(p->f2EF0, 4, &start);
            offset = vec_const(0x3ECCCCCD, 0);
            offset = vu0_turn_self(offset, p->f2EF0->fC0);
            start = vu0_add_xyz(start, offset);
            velocity = p->f150.q;
            offset = vu0_resize_at(&offset, scaled(D_0021DDF4.rate, 1.5f, p->f25C4));
            velocity = vu0_add_xyz(velocity, offset);
            velocity = vec_add_z(vu0_float_x(scaled(D_0021DDF4.rate, 2.0f, p->f25C4)), velocity);
            func_00492B90(&start, &velocity, 0x88A0A0A0, 25200.0f, -1.0f);
            if (p->f370 < 0x28) {
                p->f1E30 = func_00472590(2, 5) + p->f370 / 5;
            } else if (p->f370 >= 0x47) {
                p->f1E30 = func_00472590(10, 20);
            }
        }
        p->f1E3C = MIN(p->f1E3C, 0.0f);
        func_004757A0(&p->f1E3C, -(scaled(D_0021DDF4.rate, 1.5f, p->f25C4)), scaled(D_0021DDF8.rate, 1.5f, p->f25C4));
        p->f130 = vec_set_z(vu0_load_x(p->f1E3C), p->f130);
        break;
    }
    case 0x35: case 0x36:
        if (p->f25CC == 0x36) {
            func_00513AB8(p, 0xF, 0x1E);
        }
        if (p->f1B4 > scaled(D_0021DDF4.rate, 1.5f, p->f25C4)) {
            func_00513D98(p, 4, 0xC);
        }
        if (p->f25CC == 0x35 && p->f1B4 > D_0021DDF4.rate * p->f25C4) {
            func_00513B88(p, 0, 1);
        }
        if (p->f1E4A != 0) {
            s32 n;
            p->f1E4A--;
            n = p->f1E4A >> 3;
            func_00513FA8(p, n > 6 ? 6 : n, 0, 0);
        }
        p->f640 = 0.6f;
        func_0051B168(p, 0, scaled(D_0021DDF4.rate, 3.0f, p->f25C4));
        if (p->f2F00->f1D4 == 0) {
            p->f1780 = MAX(p->f1780, scaled(D_0021DDF4.rate, 3.0f, p->f25C4) * 0.5f);
        }
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.007f, p->f25C4), scaled(D_0021DDEC.rate, 0.08f, p->f25C4), scaled(D_0021DDF4.rate, 5.2359877f, p->f25C4));
        func_004534D0(&p->f1C48);
        if (p->f25CC == 0x35) {
            if (p->f2F00->f1D4 != 0 && p->f1C48 != 0) {
                p->f1780 = scaled(D_0021DDF4.rate, 3.0f, p->f25C4);
            }
            if (ABSF(p->f17A8) > 0.7853982f) {
                p->f1780 = 0.0f;
            }
            func_0051BEC0(p, scaled(D_0021DDF8.rate, 4.0f, p->f25C4), scaled(D_0021DDF8.rate, 5.0f, p->f25C4));
            p->f130 = vec_set_xyz(vec_polar(p->fB0.f[2], p->f1784 * func_005136E8(p, D_003D41F8, 0x1E) * 5.5f), p->f130);
        } else {
            p->f1784 = 0.0f;
            vec_zero(&p->f130);
        }
        if (p->f25CC == 0x35 && p->f64C == 0 && p->f658 > 0.0f && p->f658 < 10.0f) {
            func_00513FA8(p, 4, 1, 0);
        }
        func_0051FB80(p, scaled(D_0021DDF8.rate, 4.2f, p->f25C4));
        func_0051C258(p, 0);
        func_005214B0(p);
        break;
    case 2: case 0x72:
        func_0052C240(p);
        break;
    case 7: case 9: case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF:
    case 0x10: case 0x11: case 0x12: case 0x1B: case 0x38: case 0x67: case 0x69: case 0x70: case 0x83:
        func_0052CBA8(p);
        break;
    case 0x13:
        func_0052E808(p);
        break;
    case 0x91:
        func_0052EDE8(p);
        break;
    case 0x92:
        if (p->f3B2 != 0) {
            f32 t;
            f32 span = 20.0f;
            if ((t = (p->f3B2 - 0x28) / span) >= -0.2f) {
                f32 s = MAX(MIN(t, 1.0f), 0.5f);
                p->f2E34 = 1;
                p->f100 = s;
                p->f104 = s;
                p->f108 = MAX(MIN(t, 1.0f), 0.9f);
            }
        }
        p->f130 = *(vu0_q *)D_002212B0;
        break;
    case 0x22:
        if (D_00171D38.fA8[p->f2F10] != 0
            || (is_waiting(p)
                && (p->f2662 != 0 || p->f266D == 0))) {
            p->f1790 = p->f1970;
            p->f17A0 = p->f19B0;
        } else if (p->f5F4 != 0) {
            p->f1790 = p->f2CF0;
            p->f17A0 = p->f2CE8;
        }
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.037f, p->f25C4), scaled(D_0021DDEC.rate, 0.13f, p->f25C4), scaled(D_0021DDF4.rate, 12.217304f, p->f25C4));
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
        p->f2E54 = 0x1E;
        func_0051FD18(p, 4, p->f2EF0, 0xD);
        func_00438C90(0x16, p->f2F00);
        func_0051B168(p, 0, 1.0f);
        p->f1780 = scaled(p->f2FC0 * 11.5f, D_0021DDF4.rate, p->f25C4);
        func_00513570(p, &axes, &p->f1DF0, scaled(D_0021DDEC.rate, 0.17f, p->f25C4));
        turn = scaled(D_0021DDF4.rate, 1.2217305f, p->f25C4) * p->f2E08 * axes.x;
        if (D_0021EE28.v == 0 && p->f370 < 0x3C) {
            p->f1780 = scaled(p->f2FC0 * 30.0f, D_0021DDF4.rate, p->f25C4);
        }
        {
            s32 frames = 0x32;
            if (p->f370 < frames) {
                turn *= (f32)p->f370 / (f32)frames;
            }
        }
        if (p->f2E08 > 0.2f) {
            func_0051B730(p, 0.0f, 0.0f, turn);
        }
        func_0051BEC0(p, scaled(p->f2FC0 * 100.0f, D_0021DDF8.rate, p->f25C4), scaled(p->f2FC0 * 15.0f, D_0021DDF8.rate, p->f25C4));
        func_0051BF10(p, 99999.0f);
        p->f17A0 = p->f5F8 = p->fB0.f[2];
        if (D_0021EE28.v != 0) {
            pos = p->f280;
            func_005241C0(-0.17f, p, &pos, &pos);
            func_00475988(&p->fA0.q, &pos, &p->f1E00, scaled(D_0021DDEC.rate, 0.04f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 7.5f, p->f25C4));
        } else {
            func_004758E8(&p->fA0.f[2], &p->f1E00, p->f2C8 + 0.17f, scaled(D_0021DDEC.rate, 0.04f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 7.5f, p->f25C4));
        }
        hitPos = vec_scale(vu0_const_x(0x40400000), p->f150.q);
        hitPos = vu0_add_xyz(hitPos, p->fF0);
        n = func_00443A38(&hitPos, 0, p->f2EF0, 0.57f, 0);
        if (n != 0) {
            push = p->f150.q;
            push = vec_scale(vu0_const_x(0x40E00000), push);
            for (i = 0; i < n; i++) {
                if (func_004776D8(D_0023EC00[i]) != 0 || func_00477770(D_0023EC00[i]) != 0
                    || D_0023EC00[i]->fBC == 0x1080 || D_0023EC00[i]->fBC == 0x10AA
                    || D_0023EC00[i]->fBC == 0x10AD || D_0023EC00[i]->fBC == 0x10AE) {
                    func_00474580(D_0023EC00[i], p->f2EF0, 0x800, 1.0f, p->fA0.q, push);
                }
            }
        }
        if (p->f1AE0 == 1) {
            p->f3F4 = 2;
        }
        set_gains(p, 0, scaled(D_0021DDEC.rate, 0.017f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4));
        set_gains(p, 2, scaled(D_0021DDEC.rate, 0.025f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4));
        set_gains(p, 3, scaled(D_0021DDEC.rate, 0.03f, p->f25C4), scaled(D_0021DDEC.rate, 0.27f, p->f25C4));
        roll = turn * 27.0f;
        roll = CLAMP(roll, -1.7f, 1.7f);
        p->f880[0].f0 = -roll;
        p->f880[3].f8 = roll * 0.5f;
        p->f880[2].f8 = roll * 0.5f;
        if (D_0021EDD4.v != 1 && p->f2F10 < 2) {
            D_0020B480[p->f2F10].fC++;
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
            func_0051FD18(p, 0, p->f2EF0, 0);
        } else {
            stop_sound(&p->f2D30, p->f2EF0);
        }
        func_004742D8(p->f2EF0, p->fA0.q, 0x400000, 0, 1.3f, 1.0f, 1.0f, 1, 0);
        if (p->f25CC == 0x27 || p->f25CC == 0x2A) {
            vu0_q sparkPos;
            vu0_q sparkVel;
            f32 angle;
            vec_copy(&sparkPos, p->fA0.q);
            angle = func_00453B10(p->f4BC, func_00472630(0.0f, 0.5235988f));
            vec_copy(&sparkVel, vec_set_xyz(vec_polar(angle, func_004725D8(scaled(D_0021DDF4.rate, 4.0f, p->f25C4), scaled(D_0021DDF4.rate, 7.0f, p->f25C4))), sparkVel));
            vec_copy(&sparkVel, vec_set_z(vu0_float_x(func_004725D8(scaled(D_0021DDF4.rate, 3.0f, p->f25C4), scaled(D_0021DDF4.rate, 5.0f, p->f25C4))), sparkVel));
            vec_copy(&sparkVel, vec_set_w(sparkVel, -(scaled(D_0021DDF8.rate, 30.0f, p->f25C4))));
            func_00492538(&sparkPos, &sparkVel, 0, -1.0f, 0.0f);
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
            falling = p->f374 >= 0x1F;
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
                func_0051DBF8(p);
                break;
            }
            if (less(vec_length_xy(p->f130), scaled(D_0021DDF4.rate, 2.5f, p->f25C4))) {
                func_004757A0(&p->f1784, scaled(D_0021DDF4.rate, 4.0f, p->f25C4), scaled(D_0021DDF8.rate, 40.0f, p->f25C4));
                p->f130 = vec_set_xy(vec_polar(p->f4BC, p->f1784), p->f130);
            }
            p->f130 = vec_sub_z(vu0_float_x(scaled(D_0021DDF8.rate, 22.0f, p->f25C4)), p->f130);
            break;
        }
        step = p->f4B4 * (f32)p->f4B8;
        if (p->f25CC == 0x3E) {
            step = p->f50C * (f32)p->f4B8;
        }
        func_00495518(p->f4A0, &point, &p->f4A4, &p->f4A8, step, p->f4C4);
        if (p->f4D0 != 0) {
            func_00495518(p->f4D4, &point2, &p->f4D8, &p->f4DC, step, p->f4E0);
        }
        if (p->f374 >= 0x5B) {
            vu0_q ahead;
            vu0_q ahead2;
            s32 index;
            f32 t;
            s32 end;
            f32 distance = p->f1B0 * 30.0f;
            ahead = p->fA0.q;
            index = p->f4A4;
            t = p->f4A8;
            end = func_00495518(p->f4A0, &ahead, &index, &t, distance, p->f4C4);
            ahead2 = p->fA0.q;
            index = p->f4A4;
            t = p->f4A8;
            end |= func_00495518(p->f4A0, &ahead2, &index, &t, distance + 0.1f, p->f4C4);
            if ((end == 0 || p->f4C4 != 0) && p->f25CC == 0x27) {
                f32 lean = func_00453B58(p->f4BC, vec_heading(ahead2, ahead)) * 0.47f;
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
            p->f880[0].f0 = func_004539F0(vec_length_xy(p->f150.q), vu0_lane_z(p->f150.q));
        }
        if (hasBoard) {
            set_gains(p, 3, scaled(D_0021DDEC.rate, 0.017f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4));
            set_gains(p, 1, scaled(D_0021DDEC.rate, 0.027f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4));
            set_gains(p, 2, scaled(D_0021DDEC.rate, 0.027f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4));
            if (p->f25CC == 0x3F) {
                p->f880[2].f48 = p->f880[2].f44 = scaled(D_0021DDEC.rate, 0.5f, p->f25C4);
            }
            p->f880[2].f8 = func_00453B58(p->f2EFC->f18, p->fB0.f[2]);
        }
        next = func_004954C0(p->f4A0, p->f4A4, p->f4B8, p->f4C4);
        toNext = vu0_sub_xyz((next + p->f4A0->points)->q, point);
        if (vec_length(toNext) < 0.001f) {
            s32 switched = 0;
            for (i = 0; i < D_00221358; i++) {
                if (D_00221354[i].f18 == 0) {
                    f32 distance = vec_distance_sq(D_00221354[i].f10->points[0].q, (next + p->f4A0->points)->q);
                    f32 height = lane_zq(p->fA0.q) - vu0_lane_z(D_00221354[i].f10->points[0].q);
                    if (distance < 0.25f && height < 0.9f) {
                        p->f4A0 = D_00221354[i].f10;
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
            p->f4C0 = func_004539F0(vec_length_xy(toNext), vec_z(toNext));
        }
        p->f17A0 = func_00453B10(p->f4BC, p->f4C8);
        if (p->f25CC != 0x3F) {
            p->f53C = 0;
        }
        func_0051BB40(p, p->f53C, scaled(D_0021DDEC.rate, 0.015f, p->f25C4), scaled(D_0021DDEC.rate, 0.15f, p->f25C4), scaled(D_0021DDF4.rate, 6.2831855f, p->f25C4));
        if (((p->f25CC == 0x28 || p->f25CC == 0x29 || p->f25CC == 0x3F) && p->f1D0C == 0) || p->f25CC == 0x3E) {
            if (p->f504 != 0) {
                f32 angle = vec_heading(p->f490, p->fA0.q);
                if (func_00453BF8(p->fB0.f[2], angle) < 1.5707964f) {
                    p->f17A0 = angle;
                    func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.04f, p->f25C4), scaled(D_0021DDEC.rate, 0.2f, p->f25C4), scaled(D_0021DDF4.rate, 6.2831855f, p->f25C4));
                }
            }
            if (p->f4D0 != 0 && p->f4E8 < 0x31) {
                f32 t0;
                f32 t1;
                vu0_q delta;
                vu0_q before;
                vu0_q after;
                vu0_q rise;
                p->f4E8++;
                t1 = ratio(p->f4E8, 48.0f);
                t0 = ratio(p->f4E8 - 1, 48.0f);
                delta = vu0_sub_xyz(point, point2);
                before = vec_scale(vu0_float_x(t0), delta);
                after = vec_scale(vu0_float_x(t1), delta);
                rise = vu0_sub_xyz(point, p->f440.q);
                p->fA0.q = vec_add_z(vu0_float_x(vec_z(after) - vec_z(before)), p->fA0.q);
                delta = vu0_sub_xyz(vu0_add_xyz(point2, after), p->fA0.q);
                p->fA0.q = vec_add_z(vu0_float_x(vec_z(rise)), p->fA0.q);
                p->f130 = vec_set_x(delta, p->f130);
                p->f130 = vec_set_y(delta, p->f130);
                if (is_below_hop(p)) {
                    p->fA0.q = vec_max_z(vu0_float_x(vec_z(p->f440.q)), p->fA0.q);
                }
            } else {
                vu0_q delta;
                vu0_q rise = vu0_sub_xyz(point, p->f440.q);
                p->f130 = vec_set_x(rise, p->f130);
                p->f130 = vec_set_y(rise, p->f130);
                p->fA0.q = vec_add_z(vu0_float_x(vec_z(rise)), p->fA0.q);
                delta = vec_sub(p->f440.q, p->fA0.q);
                delta = set_z(delta, 0);
                if (more(vec_length(delta), D_0021DDF4.rate * p->f25C4)) {
                    delta = vu0_resize_at(&delta, D_0021DDF4.rate * p->f25C4);
                }
                p->fA0.q = vec_add_xy(delta, p->fA0.q);
            }
            if (p->f25CC == 0x3E) {
                p->f130 = vec_sub_z(vu0_float_x(scaled(D_0021DDF8.rate, 23.0f, p->f25C4)), p->f130);
            } else {
                func_0051DBF8(p);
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
            limit = scaled(D_0021DDF4.rate, 14.0f, p->f25C4);
            lean = 0.0f;
            if (p->f2E08 > 0.2f && canLean) {
                func_0051B168(p, 0, 1.0f);
                lean = func_00453B58(p->f17A0, p->f4BC);
                lean = MIN(lean, 0.7853982f);
                lean = MAX(lean, -0.7853982f);
            }
            func_00475D98(&p->f510, lean, &p->f514, scaled(D_0021DDEC.rate, 0.015f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), 0.0f, 0);
            func_004757A0(&p->f4F0, limit, scaled(D_0021DDF8.rate, 17.0f, p->f25C4));
            index = p->f4A4;
            t = p->f4A8;
            behind = p->fA0.q;
            func_00495518(p->f4A0, &behind, &index, &t, 0.3f, p->f4C4);
            slope = func_004539F0(vec_length_xy(vu0_sub_xyz(p->f440.q, behind)), vu0_lane_z(behind) - vu0_lane_z(p->f440.q));
            target = 0.0f;
            if (slope > 0.0f) {
                f32 steep = slope * 1.9098593f;
                target = steep * scaled(D_0021DDF4.rate, -2.5f, p->f25C4);
                if (slope > 0.2617994f) {
                    p->f4EC = 0;
                } else if (slope < 0.13962634f && p->f4EC == 0) {
                    p->f4EC = -1;
                }
            } else {
                f32 steep = -slope * 2.864789f;
                target = steep * scaled(D_0021DDF4.rate, 8.0f, p->f25C4);
                if (slope < -0.19198622f) {
                    p->f4EC = 1;
                } else if (slope > -0.12217305f && p->f4EC == 1) {
                    p->f4EC = -1;
                }
            }
            if (p->f4E4 < target) {
                func_004757A0(&p->f4E4, target, scaled(D_0021DDF8.rate, 9.0f, p->f25C4));
            } else {
                func_004757A0(&p->f4E4, target, scaled(D_0021DDF8.rate, 2.0f, p->f25C4));
            }
            p->f4E4 = CLAMP(p->f4E4, scaled(D_0021DDF4.rate, -2.5f, p->f25C4), scaled(D_0021DDF4.rate, 14.0f, p->f25C4));
            p->f4B4 = MAX(p->f4F0 + p->f4E4, 0.0f);
            p->f130 = vu0_sub_xyz(point, p->f440.q);
            delta = vu0_sub_xyz(p->f440.q, p->fA0.q);
            {
                f32 speed = scaled(D_0021DDF4.rate, 7.0f, p->f25C4);
                toTarget = delta;
                gap = -vec_length(toTarget);
                func_004758E8(&gap, &p->f51C, 0.0f, scaled(D_0021DDEC.rate, 0.03f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), speed);
            }
            length = vec_length(toTarget);
            p->f51C = MIN(p->f51C, length);
            if (p->f51C < length) {
                toTarget = vu0_resize_copy(vu0_from_quad(delta), p->f51C);
            }
            p->fA0.q = vu0_add_xyz(p->fA0.q, toTarget);
            if (is_below_rail(p)) {
                p->fA0.q = vec_max_z(vu0_float_x(vu0_lane_z(p->f440.q)), p->fA0.q);
            }
        }
        if (p->f25CC == 0x2A && p->f370 < 0x14) {
            HitQuery query;
            vu0_q direction;
            vu0_q from;
            f32 angle = func_00453B10(p->f4BC, func_00472630(0.34906584f, 0.61086524f));
            direction = vec_set_xyz(vec_polar(angle, 1.0f), direction);
            func_004742B0(&query, p->f2EF0, 0x800, direction, 1.0f);
            from = p->fA0.q;
            from = vec_add_z(vu0_const_x(0x3F19999A), from);
            func_00443A38(&from, 0x1000, p->f2EF0, 1.0f, &query);
        }
        break;
    }
    case 0x78:
        p->f17A0 = p->f2DC;
        p->f1780 = scaled(D_0021DDF4.rate, 5.5f, p->f25C4);
        func_0051D6C0(p, scaled(D_0021DDF8.rate, 25.0f, p->f25C4));
        func_005241C0(scaled(D_0021DDF8.rate, 18.0f, p->f25C4), p, &p->f130, &p->f170);
        break;
    case 6: case 0x2C:
        if (p->f25CC == 0x2C) {{
            Vec angles;
            f32 lean = 0.0f;
            if (p->f2CC > 4.0f) {
                lean = 0.43633232f;
            }
            angles.q = p->fB0.q;
            func_00475D98(&angles.f[1], lean, &p->fC4, scaled(D_0021DDEC.rate, 0.02f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 2.6179938f, p->f25C4), 0);
            func_00475D98(&angles.f[0], 0.0f, &p->fC0, scaled(D_0021DDEC.rate, 0.02f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 2.6179938f, p->f25C4), 0);
            func_00513A78(p, p->fC0, p->fC4, 0.0f);
            if (p->f2CC > 1.0f) {
                p->f25D0 = 1;
            }
        }}
        func_0051B668(p);
        if (p->f3BA == 0) {
            func_0051E1B8(p);
        }
        func_0051EFB0(p);
        func_005241C0(p->f1E80, p, &p->f130, &p->f130);
        if (func_00524B88(p, &p->f130) < -(scaled(D_0021DDF4.rate, 50.0f, p->f25C4))) {
            func_00524BF0(p, &p->f130, &p->f130, -(scaled(D_0021DDF4.rate, 50.0f, p->f25C4)));
        }
        break;
    case 0x76:
        if (p->f25D0 != 8) {
            p->f2664 = 1;
            func_004757A0(&p->f1E88, p->f1E90, scaled(D_0021DDF8.rate, 8.726646f, p->f25C4));
            func_004757A0(&p->f1E8C, p->f1E94, scaled(D_0021DDF8.rate, 8.726646f, p->f25C4));
            func_00513A78(p, p->f1E88, p->f1E8C, 0.0f);
            length = vec_length_xy(p->f130) * 0.9f;
            p->f130 = func_004FE028(p->f130, length);
            func_005241C0(p->f1E80, p, &p->f130, &p->f130);
            if (func_00524B88(p, &p->f130) < -(scaled(D_0021DDF4.rate, 50.0f, p->f25C4))) {
                func_00524BF0(p, &p->f130, &p->f130, -(scaled(D_0021DDF4.rate, 50.0f, p->f25C4)));
            }
        }
        break;
    case 0x16: case 0x90: {
        f32 speed = func_00524968(p, &p->f130);
        f32 drop = scaled(D_0021DDF8.rate, 4.0f, p->f25C4);
        if (p->f2FE == 0 && p->f370 >= 0xB) {
            drop = scaled(D_0021DDF8.rate, 10.0f, p->f25C4);
        }
        speed -= drop;
        speed = MAX(speed, 0.0f);
        if (p->f437 != 0) {
            func_005206C0(p, 3.7f, 0.0f, 0.35f);
        }
        func_00524CA0(p, &p->f130, &p->f130, speed);
        func_005241C0(0.004f, p, &p->f130, &p->f130);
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
        if (D_0021EE28.v != 0) {
            distance = vec_length(toTarget);
        } else {
            distance = vec_length_xy(toTarget);
        }
        if (distance > 0.3f) {
            if (D_0021EE28.v != 0) {
                limit = D_003D3858[0][3] * p->f2FC0;
                p->f2E08 = 1.0f;
                p->f1790 = p->f1C20;
                p->f1780 = distance;
                if (distance < limit) {
                    p->f1780 = scaled(D_003D3858[0][2] * p->f2FC0, D_0021DDF4.rate, p->f25C4);
                } else {
                    p->f1780 = scaled(D_003D3858[1][2] * p->f2FC0, D_0021DDF4.rate, p->f25C4);
                }
            } else {
                p->f2E08 = 1.0f;
                p->f17A0 = vec_angle_xy(toTarget);
                limit = D_003D3858[0][3] * p->f2FC0;
                p->f1780 = distance;
                if (distance < limit) {
                    p->f1780 = scaled(D_003D3858[0][2] * p->f2FC0, D_0021DDF4.rate, p->f25C4);
                } else {
                    p->f1780 = scaled(D_003D3858[1][2] * p->f2FC0, D_0021DDF4.rate, p->f25C4);
                }
            }
        } else {
            if (D_0021EE28.v != 0) {
                p->f2E08 = 1.0f;
                p->f1790 = p->f1C20;
            } else {
                p->f17A0 = vu0_lane_w(p->f1C10.q);
                p->f2E08 = 1.0f;
            }
            p->f1780 = 0.0f;
        }
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.03f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 7.8539815f, p->f25C4));
        func_0051EFB0(p);
        func_0051BEC0(p, scaled(D_0021DDF8.rate, 37.0f, p->f25C4), scaled(D_0021DDF8.rate, 30.0f, p->f25C4));
        if (D_0021EE28.v != 0) {
            func_0051BFF0(p, &p->f1790);
        } else {
            func_0051BF10(p, 99999.0f);
        }
        func_0051C258(p, 0);
        if (p->f2FE != 0) {
            func_005241C0(scaled(D_0021DDF8.rate, 25.0f, p->f25C4), p, &p->f130, &p->f150.q);
            func_0051C058(p);
        } else {
            func_005241C0(scaled(D_0021DDF8.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        center = p->fF0;
        n = func_00443A38(&center, 0, p->f2EF0, p->f204 + 0.2f, 0);
        for (i = 0; i < n; i++) {
            Moby *hit = D_0023EC00[i];
            if (hit != 0 && hit->fBC == 0xCB) {
                func_00474580(hit, p->f2EF0, 0x800, 100.0f, p->fF0, *(vu0_q *)D_002212B0);
            }
        }
        break;
    }
    case 0x65:
        {
            vu0_q pos = p->fA0.q;
            if (vec_dot(vu0_sub_xyz(p->f1C10.q, pos), p->f1A0) < 0.0f) {
                vec_zero(&p->f1A0);
            }
        }
        vec_zero(&p->f130);
        func_0051FB80(p, scaled(D_0021DDF8.rate, 27.0f, p->f25C4));
        func_0051C258(p, 0);
        if (p->f2FE != 0) {
            func_005241C0(scaled(D_0021DDF8.rate, 25.0f, p->f25C4), p, &p->f130, &p->f150.q);
            func_0051C058(p);
        } else {
            func_005241C0(scaled(D_0021DDF8.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        break;
    case 0x66: {
        vu0_q pos;
        vu0_q away;
        vu0_q next;
        s32 i;
        vec_zero(&p->f130);
        if (p->f1C34 == 0) {
            break;
        }
        if (p->f1C38 > 0) {
            if (p->f370 == 1) {
                func_004E2038(0, 0, p->f2EF0, 0x10C3);
            }
            if (D_0021EDD4.v == 1) {
                p->f422 = 2;
            }
            func_004757A0(&p->f100, 0.0f, scaled(D_0021DDF4.rate, 8.0f, p->f25C4));
            func_004757A0(&p->f104, 0.0f, scaled(D_0021DDF4.rate, 8.0f, p->f25C4));
            func_004757A0(&p->f108, 2.0f, scaled(D_0021DDF4.rate, 8.0f, p->f25C4));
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
        pos = vec_add_z(vu0_const_x(0x3E4CCCCD), pos);
        if (func_00443A38(&pos, 1, p->f1C3C, 0.5f, 0) != 0) {
            for (i = 0; i < 8; i++) {
                next = vu0_add_xyz(pos, away);
                pos = next;
                if (func_00443A38(&pos, 1, p->f1C3C, 0.5f, 0) == 0) {
                    break;
                }
            }
        }
        p->f1C34 = 0;
        func_0051FDC0(p, &pos, &p->f1C3C->fF0, 0, 1, 1, 0, 1);
        func_004E2038(1, 0, p->f2EF0, 0x10C3);
        if (D_0021EDD4.v == 1) {
            p->f422 = 0x3C;
        }
        break;
    }
    case 0x8C: case 0x8D:
        func_005206C0(p, 3.7f, 0.0f, 0.35f);
        p->f1780 = 0.0f;
        func_0051BEC0(p, scaled(D_0021DDF8.rate, 17.7f, p->f25C4), scaled(D_0021DDF8.rate, 17.7f, p->f25C4));
        vec_zero(&p->f130);
        func_0051FB80(p, scaled(D_0021DDF8.rate, 17.7f, p->f25C4));
        if (p->f2FE != 0) {
            func_005241C0(scaled(D_0021DDF8.rate, 22.0f, p->f25C4), p, &p->f130, &p->f160.q);
            func_0051C058(p);
        } else {
            func_005241C0(scaled(D_0021DDF8.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        if (p->f1F10 != 0) {
            p->f17A0 = vec_heading(p->f1F10->f10, moby->f10);
            func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.02f, p->f25C4), scaled(D_0021DDEC.rate, 0.15f, p->f25C4), scaled(D_0021DDF4.rate, 6.2831855f, p->f25C4));
        }
        break;
    case 0x23:
        func_005206C0(p, 3.7f, 0.0f, 0.35f);
        p->f1780 = 0.0f;
        func_0051BEC0(p, scaled(D_0021DDF8.rate, 17.7f, p->f25C4), scaled(D_0021DDF8.rate, 17.7f, p->f25C4));
        vec_zero(&p->f130);
        func_0051FB80(p, scaled(D_0021DDF8.rate, 17.7f, p->f25C4));
        if (p->f2FE != 0) {
            func_005241C0(scaled(D_0021DDF8.rate, 22.0f, p->f25C4), p, &p->f130, &p->f160.q);
            func_0051C058(p);
        } else {
            func_005241C0(scaled(D_0021DDF8.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        if (p->f1EA4 != 0) {
            p->f17A0 = vec_heading(p->f1EA4->f10, moby->f10);
            func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.02f, p->f25C4), scaled(D_0021DDEC.rate, 0.15f, p->f25C4), scaled(D_0021DDF4.rate, 6.2831855f, p->f25C4));
        }
        break;
    case 0x24: {
        vu0_q target;
        vu0_q grip;
        f32 t0;
        f32 t1;
        f32 angle;
        f32 gap;
        target = p->f1EA4->f10;
        p->f1EB0 = vec_length(vu0_sub_xyz(p->fA0.q, target));
        p->f1EAC = 60.0f;
        if (p->f1EA0 > 0.0f) {
            p->f1EAC = p->f1EB0 / p->f1B0;
        }
        if (p->f25D0 == 0) {
            func_004757A0(&p->f1EA0, scaled(D_0021DDF4.rate, 27.0f, p->f25C4), scaled(D_0021DDF8.rate, 80.0f, p->f25C4));
            angle = vec_heading(p->f1EA4->f10, moby->f10);
            if (p->f360 != 0 && func_00453BF8(p->fB0.f[2], angle) > 1.5707964f) {
                angle = func_00453B10(angle, 3.1415927f);
            }
            p->f17A0 = angle;
            func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.03f, p->f25C4), scaled(D_0021DDEC.rate, 0.15f, p->f25C4), scaled(D_0021DDF4.rate, 7.330383f, p->f25C4));
        } else if (p->f25D0 == 1) {
            func_004757A0(&p->f1EA0, 0.0f, scaled(D_0021DDF8.rate, 42.0f, p->f25C4));
        }
        gap = p->f1EB0 - 1.9f;
        if (solve_time(&t0, &t1, -(scaled(D_0021DDF8.rate, 42.0f, p->f25C4)), p->f1EA0, -gap) > 0 && t0 > 0.0f) {
            p->f1EAC = t0;
            p->f25D0 = 1;
        }
        p->f3E2 = 3;
        if (p->f1EAC < 20.0f) {
            p->f1EB4 = 1;
        }
        if (p->f1EB4 != 0) {
            func_00475D18(0.0f, scaled(D_0021DDF4.rate, 3.8397243f, p->f25C4), &p->fB0.f[1], 0);
        } else {
            func_00475D18(func_00453B10(-func_004539F0(vec_length_xy(vu0_sub_xyz(p->fA0.q, target)), vu0_lane_z(target) - vu0_lane_z(p->fA0.q)), 1.5707964f),
                          scaled(D_0021DDF4.rate, 6.4577184f, p->f25C4), &p->fB0.f[1], 0);
        }
        angle = func_00453B10(p->fB0.f[2], -1.5707964f);
        grip = vec_set_xyz(vec_polar(angle, -0.57f), grip);
        grip = vu0_add_xyz(grip, p->fA0.q);
        p->f130 = vu0_resize_copy(vu0_sub_xyz(p->f1EA4->f10, grip), p->f1EA0);
        if (p->f1EAC < 30.0f) {
            p->f130 = vec_sub_z(vu0_float_x(scaled(D_0021DDF8.rate, 29.0f, p->f25C4) * (30.0f - p->f1EAC)), p->f130);
        }
        break;
    }
    case 0x25: {
        vu0_q target;
        vu0_q delta;
        func_004757A0(&p->f1EBC, p->f1EC0, scaled(D_0021DDF4.rate, 10.0f, p->f25C4));
        vec_copy(&p->f130, p->f150.q);
        p->f130 = vec_scale(vu0_const_x(0x3F666666), p->f130);
        p->f130 = vec_sub_z(vu0_float_x(scaled(D_0021DDF8.rate, 15.0f, p->f25C4)), p->f130);
        target = p->f1EA4->f10;
        store_s(&p->f1EB0, distance_q(&p->fA0.q, &target));
        delta = vu0_add_xyz(p->fA0.q, p->f130);
        delta = vu0_sub_xyz(delta, target);
        delta = vu0_resize_at(&delta, p->f1EBC);
        p->f130 = vu0_sub_xyz(vu0_add_xyz(target, delta), p->fA0.q);
        break;
    }
    case 0x2B:
        func_0052D598(p);
        break;
    case 0x14:
        func_0052E188(p);
        break;
    case 0x15: case 0x85: {
        s32 hit;
        p->f1780 = 0.0f;
        if (p->f64C != 0 || p->f658 < (f32)D_003D3A28[p->f184C].f18) {
            p->f2309 = 2;
        }
        hit = 0;
        if ((p->f25D8 == 1 && p->f25E0 >= 0x15) || p->f2ECE != 0) {
            hit = 1;
        }
        if (!hit) {
            if (p->f1838 != 0 || p->f1834 != 0) {
                f32 turn;
                f32 turnBack;
                s32 near = 0;
                if (p->f2659 != 0) {
                    turn = func_0051FC38(p, &p->f1810, 0);
                    turnBack = func_0051FC38(p, &p->f1810, 1);
                } else {
                    turn = func_00453B58(p->f183C, p->fB0.f[2]);
                    turnBack = func_00475C68(p->f183C, p->fB0.f[2], 1);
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
                    func_0051BB40(p, 1, scaled(D_0021DDEC.rate, 0.057f, p->f25C4), scaled(D_0021DDEC.rate, 0.2f, p->f25C4), scaled(D_0021DDF4.rate, 16.929693f, p->f25C4));
                } else {
                    func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.057f, p->f25C4), scaled(D_0021DDEC.rate, 0.2f, p->f25C4), scaled(D_0021DDF4.rate, 16.929693f, p->f25C4));
                }
            } else {
                s32 aim = 1;
                if (p->f25CC == 0x85 && p->f370 >= 0xC) {
                    aim = 0;
                } else if (p->f64C == 0 && p->f658 > 6.0f) {
                    aim = 0;
                }
                if (aim && p->f25CC == 0x15) {
                    func_0051EE38(p, 14.0f, 0.5235988f, 0.7853982f);
                }
            }
        }
        if ((p->f64C == 0 || p->f2ECE != 0) && p->f2EF0->f54 == 0x2D) {
            f32 frame = 33.0f;
            if (p->f2ECE != 0) {
                frame = 32.0f;
            }
            if (func_0051B130(p, frame) != 0 && p->f25CC == 0x15) {
                func_00520B18(p);
            }
        }
        func_0051BEC0(p, scaled(D_0021DDF8.rate, 37.0f, p->f25C4), scaled(D_0021DDF8.rate, 28.0f, p->f25C4));
        func_0051BF10(p, 99999.0f);
        if (p->f2FE != 0) {
            func_005241C0(scaled(D_0021DDF8.rate, 25.0f, p->f25C4), p, &p->f130, &p->f170);
        } else {
            func_005241C0(scaled(D_0021DDF8.rate, 54.0f, p->f25C4), p, &p->f130, &p->f130);
        }
        break;
    }
    case 0x17: case 0x18:
        p->f1790 = vu0_sub_xyz(p->f1DB0, p->f1DA0);
        p->f17A0 = vec_angle_xy(p->f1790);
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.04f, p->f25C4), scaled(D_0021DDEC.rate, 0.2f, p->f25C4), scaled(D_0021DDF4.rate, 6.2831855f, p->f25C4));
        if (p->f2659 != 2) {
            func_00475D18(0.0f, scaled(D_0021DDF4.rate, 4.712389f, p->f25C4), &p->fB0.f[1], 0);
        }
        p->f130 = sub_from(p->fA0.q, p->f1DA0);
        p->f130 = func_004FE080(p->f130, scaled(D_0021DDF4.rate, 4.0f, p->f25C4));
        func_004757A0(&p->f1DD0, vu0_lane_z(p->fA0.q), scaled(D_0021DDF4.rate, 3.0f, p->f25C4));
        break;
    case 0x19: case 0x1A: { {
        vu0_q side;
        vu0_q pos;
        vu0_q along;
        LedgeHit hit;
        p->f1790 = vu0_sub_xyz(p->f1DB0, p->f1DA0);
        p->f17A0 = vec_angle_xy(p->f1790);
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.02f, p->f25C4), scaled(D_0021DDEC.rate, 0.2f, p->f25C4), scaled(D_0021DDF4.rate, 4.712389f, p->f25C4));
        along = vu0_copy(sub_from(p->f1DA0, p->f1DB0));
        vec_zero(&p->f130);
        if (p->f25CC == 0x19) {
            side = vu0_cross_xyz(p->f270, along, p->f270);
        } else {
            side = vu0_cross_xyz(along, p->f270, along);
        }
        side = vu0_resize_at(&side, 0.2f);
        pos = vu0_add_xyz(p->fA0.q, side);
        if (func_00514AA0(p, &p->fA0.q, &p->fB0.q, 0) == 0) {
            break;
        }
        if (func_00514AA0(p, &pos, &p->fB0.q, &hit) == 0) {
            break;
        }
        p->f130 = sub_from(p->fA0.q, hit.f0);
        p->f130 = vu0_resize_copy(vu0_copy(p->f130), D_003D4270[(s32)p->f658] * 1.5f);
        break;
    }
    }
    case 0x79:
        func_004757A0(&p->f1784, 0.0f, scaled(D_0021DDF8.rate, 24.0f, p->f25C4));
        if (D_0021EE28.v != 0) {
            p->f130 = vu0_resize_at(&p->f1820, p->f1784);
            if (p->f2CC > 0.0f) {
                func_005241C0(scaled(D_0021DDF8.rate, 25.0f, p->f25C4), p, &p->f130, &p->f170);
            } else {
                func_00524BF0(p, &p->f130, &p->f130, 0.0f);
            }
            p->f1790 = vec_scale(vu0_const_x(0xBF800000), p->f1820);
        } else {
            p->f130 = vec_set_xy(vec_polar(p->f1840, p->f1784), p->f130);
            if (p->f2CC > 0.0f) {
                p->f130 = vec_set_z(vu0_float_x(vu0_lane_z(p->f160.q) - scaled(D_0021DDF8.rate, 25.0f, p->f25C4)), p->f130);
            } else {
                p->f130 = vec_set_z(vu0_const_x(0x00000000), p->f130);
            }
            p->f17A0 = func_00453B10(p->f1840, 3.1415927f);
        }
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.05f, p->f25C4), scaled(D_0021DDEC.rate, 0.2f, p->f25C4), scaled(D_0021DDF4.rate, 16.929693f, p->f25C4));
        break;
    case 0x8F: {
        f32 heading;
        f32 lean;
        func_0051B168(p, 0, scaled(D_0021DDF4.rate, 8.0f, p->f25C4));
        heading = p->f17A0;
        p->f17A0 = D_00229C98[0];
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.008f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 4.363323f, p->f25C4));
        p->f17A0 = heading;
        func_0051D6C0(p, scaled(D_0021DDF8.rate, 15.0f, p->f25C4));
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
        p->f880[0].f4 = func_00453B10(p->f880[0].f4, -0.12217305f);
        if (p->f2E08 > 0.1f) {
            f32 angle = func_00453B58(p->f17A0, p->fB0.f[2]);
            f32 amount = p->f2E08 * 0.61086524f;
            p->f880[0].f0 = -func_00453940(angle) * amount;
            p->f880[0].f4 = func_00453B10(p->f880[0].f4, func_00453928(angle) * amount);
            p->f880[0].f0 = CLAMP(p->f880[0].f0, -0.47123888f, 0.47123888f);
            p->f880[0].f4 = CLAMP(p->f880[0].f4, -0.47123888f, 0.47123888f);
        }
        func_005241C0(scaled(D_0021DDF8.rate, 70.0f, p->f25C4), p, &p->f130, &p->f130);
        if (func_00524B88(p, &p->f130) < -(scaled(D_0021DDF4.rate, 11.0f, p->f25C4))) {
            func_00524BF0(p, &p->f130, &p->f130, -(scaled(D_0021DDF4.rate, 11.0f, p->f25C4)));
        }
        break;
    }
    case 8: {
        f32 rise;
        f32 speed;
        f32 scale;
        stop_sound(&p->f2D3C, p->f2EF0);
        func_0051FD18(p, 4, p->f2EF0, 0xD);
        scale = 0.72f;
        speed = scaled(D_0021DDF4.rate, 5.0f, p->f25C4);
        if (p->f2E1C != 0.0f) {
            scale = p->f2E1C;
        }
        rise = func_00524B88(p, &p->f130);
        func_0051B168(p, 0, speed);
        func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.025f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 12.566371f, p->f25C4));
        func_0051BEC0(p, scaled(D_0021DDF8.rate, 15.0f, p->f25C4), scaled(D_0021DDF8.rate, 7.0f, p->f25C4));
        func_0051BF10(p, 99999.0f);
        func_0051EFB0(p);
        func_00524838(p, &p->f130, &p->f130);
        func_004758E8(&rise, &p->f1E98, -speed * scale, scaled(D_0021DDEC.rate, 0.025f, p->f25C4), scaled(D_0021DDEC.rate, 0.3f, p->f25C4), scaled(D_0021DDF4.rate, 17.0f, p->f25C4));
        func_005241C0(-rise, p, &p->f130, &p->f130);
        if (is_below_start(p)) {
            func_004757A0(&p->f1D00, vu0_lane_z(p->fA0.q), scaled(D_0021DDF4.rate, 4.0f, p->f25C4));
        }
        break;
    }
    case 0x68:
        vec_zero(&p->f130);
        if (p->f2E4 - vu0_lane_z(p->fA0.q) > (f32)p->f1F70 * 0.5f) {
            func_00524838(p, &p->f130, &p->f130);
            func_005241C0(scaled(D_0021DDF4.rate, 0.25f, p->f25C4), p, &p->f130, &p->f130);
            p->f130 = vec_set_z(vu0_float_x(-(scaled(D_0021DDF4.rate, 0.25f, p->f25C4))), p->f130);
        } else {
            func_00524838(p, &p->f130, &p->f130);
            func_005241C0(D_0021DDF4.rate * p->f25C4, p, &p->f130, &p->f130);
            p->f130 = vec_set_z(vu0_float_x(-(D_0021DDF4.rate * p->f25C4)), p->f130);
        }
        break;
    case 0x7A:
        vec_zero(&p->f130);
        func_00524838(p, &p->f130, &p->f130);
        func_005241C0(D_0021DDF4.rate * p->f25C4, p, &p->f130, &p->f130);
        break;
    case 0x7B:
        func_005208E0(p);
        vec_zero(&p->f130);
        func_00524838(p, &p->f130, &p->f130);
        func_005241C0(D_0021DDF4.rate * p->f25C4, p, &p->f130, &p->f130);
        break;
    case 0x31:
        if (func_005271C0(p) != 0 && (p->f648 & 2) != 0) {
            func_00522E38(p, 0x24, 0, 0, 10.0f);
        }
        break;
    case 0x37:
        if (p->f2EF0->f54 == 0x1B) {
            func_0051BB40(p, 0, scaled(D_0021DDEC.rate, 0.137f, p->f25C4), scaled(D_0021DDEC.rate, 0.25f, p->f25C4), scaled(D_0021DDF4.rate, 12.217304f, p->f25C4));
        } else {
            func_0051BB40(p, 0, D_0021DDEC.rate * p->f25C4, scaled(D_0021DDEC.rate, 0.1f, p->f25C4), scaled(D_0021DDF4.rate, 24.434608f, p->f25C4));
        }
        break;
    case 0x62: case 0x63:
        vec_zero(&p->f130);
        break;
    }
    if (oldSubstate != p->f25D0) {
        p->f378 = 0;
    }
    if (oldSequence != moby->f54) {
        p->f37C = 0;
    }
}
