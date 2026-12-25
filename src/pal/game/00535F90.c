/* cflags: -mvu0-use-vf0-vf6 -ffast-math @divpad -Wa,-mips4 */
#include "common.h"
#include "vu0.h"

/* vu0_ones, written here as in the US function: the vector lives on the stack in the disc, behind three addresses that gcse
 * saves with it. gcse numbers them by a hash of the asm's text, file and line, and vu0.h's own line comes in front of the
 * three. This text in this file comes behind them down to line 43. */
static __inline__ vu0_q ones_here(void) {
    vu0_q v;
    __asm__("vmaxw %0,vf0,vf0w" : "=j"(v));
    return v;
}

typedef struct Type1 Type1;
typedef struct { u8 f0; } TypeL;
typedef struct { char (*f0)[0x80]; } TypeH;
typedef struct { s32 f0; } TypeI;
typedef struct { f32 f0; } TypeJ;
typedef struct Type2 Type2;
typedef union { vu0_q q; f32 f[4]; } Vec;
typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Type1 *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Type1 *);
    s32 (*f50)(Type1 *);
} TypeOps;
typedef struct { u8 pad0[0x74]; s32 f74; } TypeAnim;
struct Type2 {
    u8 pad0[0x23];
    u8 f23;
    TypeAnim *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[6];
    u8 f3C;
    u8 pad3D[7];
    f32 f44;
    s32 f48;
    u8 pad4C[8];
    u8 f54;
    u8 f55;
    u8 pad56[0x66];
    s16 fBC;
    u8 fBE;
};
typedef struct { u8 pad0[0x1A0]; s32 f1A0; s32 f1A4; u8 pad1A8[0x18]; s32 f1C0; s32 f1C4; u8 pad1C8[0xC]; s32 f1D4; } TypePad;
typedef struct {
    Type2 *f0;
    Type2 *f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[5];
    s8 f19;
    u8 f1A;
    u8 pad1B;
    u8 f1C;
    u8 pad1D[7];
    s32 f24;
    s32 f28;
    u8 pad2C[0x24];
} Type4;
typedef struct { s32 f0; s32 f4; f32 f8; s32 fC; } Type5;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C[4]; } Type6;
typedef struct { vu0_q f0; vu0_q f10; } Type7;
typedef struct { u8 pad0[0x18]; f32 f18; } Type8;
typedef struct { s32 pad0; struct { u8 pad0[0x44]; f32 f44; } *f4; } Type9;

typedef struct { s32 f0; u8 pad4[0x18]; } TypeA;
typedef struct { u8 pad0[0xC]; f32 fC; u8 pad10[8]; f32 f18; } TypeB;
typedef struct { u8 pad0[0xA8]; u8 fA8[0x100]; } TypeC;
typedef struct { u8 pad0[0x30]; s16 f30; } TypeD;
typedef struct { u8 pad0[0x24]; s8 f24; } TypeE;
typedef struct { u8 pad0[0x18]; s32 f18; } TypeF;
typedef struct { u8 pad0[0x11]; u8 f11; } TypeG;

struct Type1 {
    u8 pad0[0x14];
    TypeOps *f14;
    u8 pad18[0x8];
    vu0_q f20;
    u8 pad30[0x10];
    vu0_q f40;
    u8 pad50[0x50];
    Vec fA0;
    Vec fB0;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0x30];
    Vec f130;
    u8 pad140[0x10];
    Vec f150;
    u8 pad160[0x40];
    vu0_q f1A0;
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0x60];
    f32 f218;
    u8 pad21C[0xA];
    u8 f226;
    u8 pad227[0xA5];
    f32 f2CC;
    u8 pad2D0[0x14];
    f32 f2E4;
    s32 f2E8;
    s32 f2EC;
    s32 f2F0;
    u8 pad2F4[0x4];
    s16 f2F8;
    s16 f2FA;
    s16 f2FC;
    s16 f2FE;
    u8 pad300[0x70];
    s32 f370;
    u8 pad374[0x4];
    s32 f378;
    s32 f37C;
    u8 pad380[0x8];
    s16 f388;
    s16 f38A;
    u8 pad38C[0x10];
    s16 f39C;
    u8 pad39E[0x14];
    s16 f3B2;
    u8 pad3B4[0x6];
    s16 f3BA;
    s16 f3BC;
    u8 pad3BE[0x2];
    s16 f3C0;
    u8 pad3C2[0x2];
    s16 f3C4;
    u8 pad3C6[0x4];
    s16 f3CA;
    u8 pad3CC[0x10];
    s16 f3DC;
    u8 pad3DE[0x1A];
    s16 f3F8;
    u8 pad3FA[0x2];
    s16 f3FC;
    s16 f3FE;
    u8 pad400[0x32];
    u8 f432;
    u8 pad433[0x2];
    u8 f435;
    u8 pad436[0x2];
    u8 f438;
    u8 pad439[0x2];
    u8 f43B;
    u8 pad43C[0x4];
    Vec f440;
    u8 pad450[0x30];
    vu0_q f480;
    vu0_q f490;
    s32 f4A0;
    s32 f4A4;
    f32 f4A8;
    s32 f4AC;
    s32 f4B0;
    u8 pad4B4[0x8];
    f32 f4BC;
    f32 f4C0;
    s32 f4C4;
    f32 f4C8;
    u8 pad4CC[0x4];
    s32 f4D0;
    s32 f4D4;
    s32 f4D8;
    f32 f4DC;
    s32 f4E0;
    u8 pad4E4[0x4];
    s32 f4E8;
    u8 pad4EC[0xC];
    s32 f4F8;
    s16 f4FC;
    s16 f4FE;
    s32 f500;
    s32 f504;
    f32 f508;
    u8 pad50C[0x2C];
    s32 f538;
    s16 f53C;
    u8 pad53E[0x2E];
    s32 f56C;
    u8 pad570[0x84];
    s16 f5F4;
    s8 f5F6;
    u8 f5F7;
    u8 pad5F8[0x48];
    f32 f640;
    u8 pad644[0x4];
    s32 f648;
    s32 f64C;
    u8 pad650[0x8];
    f32 f658;
    u8 pad65C[0x36C];
    f32 f9C8;
    u8 pad9CC[0xA8];
    f32 fA74;
    f32 fA78;
    u8 padA7C[0xD04];
    f32 f1780;
    f32 f1784;
    u8 pad1788[0x18];
    f32 f17A0;
    u8 pad17A4[0x4];
    f32 f17A8;
    u8 pad17AC[0xA0];
    s16 f184C;
    u8 pad184E[0x2];
    f32 f1850;
    u8 pad1854[0x11C];
    u8 f1970[0x10];
    u8 pad1980[0x160];
    s32 f1AE0;
    u8 pad1AE4[0x18];
    f32 f1AFC;
    u8 pad1B00[0x110];
    Vec f1C10;
    u8 pad1C20[0x10];
    s32 f1C30;
    s32 f1C34;
    u8 pad1C38[0x10];
    s32 f1C48;
    u8 pad1C4C[0x42];
    u8 f1C8E;
    u8 pad1C8F[0x1];
    s32 f1C90;
    u8 pad1C94[0xC];
    s32 f1CA0;
    s32 f1CA4;
    f32 f1CA8;
    u8 pad1CAC[0x4];
    s32 f1CB0;
    u8 pad1CB4[0x58];
    u8 f1D0C;
    u8 f1D0D;
    u8 f1D0E;
    u8 f1D0F;
    u8 pad1D10[0x8];
    f32 f1D18;
    s16 f1D1C;
    s16 f1D1E;
    u8 pad1D20[0x18];
    f32 f1D38;
    f32 f1D3C;
    f32 f1D40;
    u8 pad1D44[0x34];
    f32 f1D78;
    f32 f1D7C;
    f32 f1D80;
    f32 f1D84;
    u8 pad1D88[0x2];
    s16 f1D8A;
    u8 pad1D8C[0x4];
    f32 f1D90;
    u8 pad1D94[0x2];
    s16 f1D96;
    u8 pad1D98[0x2];
    s16 f1D9A;
    u8 pad1D9C[0x2];
    u8 f1D9E;
    u8 f1D9F;
    u8 pad1DA0[0x28];
    s32 f1DC8;
    u8 pad1DCC[0x38];
    s32 f1E04;
    u8 pad1E08[0x58];
    vu0_q f1E60;
    u8 pad1E70[0x10];
    f32 f1E80;
    f32 f1E84;
    u8 pad1E88[0x18];
    f32 f1EA0;
    u8 pad1EA4[0x8];
    f32 f1EAC;
    u8 pad1EB0[0x60];
    Type2 *f1F10;
    u8 pad1F14[0x8];
    s32 f1F1C;
    u8 pad1F20[0x50];
    s32 f1F70;
    u8 pad1F74[0x37C];
    Type4 f22F0[6];
    u8 pad24D0[0xF4];
    f32 f25C4;
    u8 pad25C8[0x4];
    u32 f25CC;
    s32 f25D0;
    s32 f25D4;
    s32 f25D8;
    s32 f25DC;
    u8 pad25E0[0x78];
    u8 f2658;
    u8 pad2659[0x1];
    u8 f265A;
    u8 pad265B[0x1];
    s32 f265C;
    u8 f2660;
    u8 f2661;
    u8 f2662;
    s8 f2663;
    u8 f2664;
    u8 pad2665[0x1];
    u8 f2666;
    u8 f2667;
    u8 pad2668[0x4];
    u8 f266C;
    u8 f266D;
    u8 f266E;
    u8 pad266F[0x39];
    s32 f26A8;
    u8 pad26AC[0x14];
    s32 f26C0;
    u8 pad26C4[0x60C];
    vu0_q f2CD0;
    u8 pad2CE0[0x8];
    f32 f2CE8;
    u8 pad2CEC[0x8C];
    Type5 f2D78[5];
    u8 pad2DC8[0x8];
    s32 f2DD0;
    s32 f2DD4;
    s32 f2DD8;
    s32 f2DDC;
    u8 pad2DE0[0x10];
    s32 f2DF0;
    u8 pad2DF4[0x14];
    f32 f2E08;
    u8 pad2E0C[0x8];
    f32 f2E14;
    u8 pad2E18[0x8];
    f32 f2E20;
    u8 pad2E24[0x8];
    s16 f2E2C;
    u8 pad2E2E[0x13];
    s8 f2E41;
    u8 pad2E42[0x8B];
    u8 f2ECD;
    u8 f2ECE;
    u8 pad2ECF[0x1];
    u8 f2ED0;
    u8 pad2ED1[0x4];
    s8 f2ED5;
    u8 pad2ED6[0x2];
    s32 f2ED8;
    u8 pad2EDC[0x4];
    s32 f2EE0;
    u8 pad2EE4[0x4];
    s32 f2EE8;
    u8 pad2EEC[0x4];
    Type2 *f2EF0;
    u8 pad2EF4[0x8];
    Type8 *f2EFC;
    TypePad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x10];
    Type9 *f2F28;
    u8 pad2F2C[0x44];
    vu0_q f2F70;
    vu0_q f2F80;
    u8 pad2F90[0xC];
    s32 f2F9C;
    u8 pad2FA0[0x20];
    f32 f2FC0;
    u8 pad2FC4[0x7];
    s8 f2FCB;
    u8 pad2FCC[0x201];
    u8 f31CD;
    u8 pad31CE[0x12];
    Type2 *f31E0;
};

extern TypeI D_0021EE54;
extern s32 D_0021EE58, D_0021DE98, D_L00_002223C4, D_0021EEA8, D_0021EEAC, D_0021F218, D_L01_0021EC5C, D_0021F224, D_0021DE3C;
extern s32 D_00354694[];
extern u8 D_0021DEC4;
extern f32 D_0022145C;
extern TypeJ D_0021DE7C, D_0021DE80;
extern TypeE *D_0021E078;
extern char D_00220DE8[], D_00220DF8[], D_003392F8[][0x80];
extern s32 D_00220C60[2];
extern s32 D_00220C64;
extern u8 D_0047F4F0[], D_0047F538[];
extern TypeA D_003D7DC8[];
extern Type6 D_003D3A68[];
extern TypeB D_003D3898;
extern TypeC D_00171DB8;
extern TypeF D_L00_00346950;
extern TypeG D_00171228;
extern Type1 *D_003367B8[];
extern Type2 *D_00239858[];
extern s8 D_003D74B8[];

s32 func_0011D920(char *, const char *, ...);
void func_001633C8(s32);
s32 func_004416B0(vu0_q *, vu0_q *, s32, s32, s32);
s32 func_004426C8(vu0_q *, f32, s32, s32);
void func_00449B28(s32, s32);
s32 func_00453CE8(void *);
s32 func_00453D20(s16 *);
f32 func_00454328(f32, f32);
f32 func_00454370(f32, f32);
f32 func_00454410(f32, f32);
void func_00458520(void *, vu0_q *, f32, f32);
void func_0045E168(s32, s32, s32);
char *func_0045E850(s32);
Type7 *func_0046BDA0(void *);
void *func_0046DD08(s32, s32, s32);
s32 func_00472E70(s32, s32);
f32 func_00472F70(void);
void func_00474148(void *, s32, s32, f32);
f32 func_00474650(vu0_q, vu0_q, s32, f32);
f32 func_004756F8(vu0_q, vu0_q, s32, f32, f32);
f32 func_00476080(f32 *, f32, f32);
Type2 *func_00476F70(void *);
s32 func_00479920(void *, f32);
s32 func_0047F5A8(s32);
s32 func_004902C0(TypePad *);
s32 func_00490330(s32, s32, void *, TypePad *);
s32 func_004913B8(s32, s32);
s32 func_00496170(s32, vu0_q *, s32 *, f32 *, f32, s32);
s32 func_00496C10__pal(s32, void *, void *, void *, void *, s32, f32, f32, f32);
s32 func_004977E0(s32);
void func_00497808(s32, s32);
s32 func_00497868(s32);
s32 func_004985D0(s32);
void func_004978E8(s32, char *);
void func_00497948(s32, char *, s32);
void func_00497A08(s32, s32, void *, void *, s32, s32);
void func_00497A30(s32, char *);
void func_00497A50(s32, char *);
void func_00497A70(s32);
s32 func_00497A90(s32);
s32 func_00497AB0(s32);
void func_004985F0(s32);
void func_004A6030(s32, f32);
vu0_q func_004FF0F0(vu0_q, f32);
Type1 *func_00511CC0(s32);
s32 func_00513728(void *, s32);
void func_00513880(void *, f32);
void func_00513DE0(void *);
void func_00513E28(void *, s32, s32, s32, s32);
void func_00514048(void *);
void func_005146F8(void *, f32, f32, f32, f32);
void func_005153A0(void *, s32, s32, s32);
s32 func_00515980(void *, f32 *, f32, f32);
s32 func_00515B70(void *, void *, void *, s32);
s32 func_005164E0(void *, vu0_q, s32 *, void *, s32 *, s32 *, s32 *, s32, s32, s32);
s32 func_005167E8(void *);
void func_005179B0(void *);
s32 func_005196E0(void *, s32);
void func_0051AA80(void *, s32);
void func_0051B270(void *);
void func_0051B910(void *);
s32 func_0051BFA8(void *, f32);
s32 func_0051C2B0(void *, f32);
void func_0051C2E8(void *, s32, f32);
void func_0051E7E8(void *, f32);
s32 func_00520E68(void *, s32, s32);
void func_00520E90(void *, s32);
void func_00520F80(void *, void *, void *, s32, s32, s32, s32, s32);
void func_00521CD8(void *);
s32 func_00522238(void *);
s32 func_00522270(void *);
s32 func_005228E0(void *, s32, s32);
void func_005229D8(void *);
s32 func_005230A8(void *, s32 *);
void func_00523310(void *);
s32 func_00523578(void *);
s32 func_00523630(void *);
s32 func_005237C8(void *);
void func_005238F8(void *);
void func_00523DF0(void *, s32);
void func_00523E68(void *);
void func_00524030(void *, s32, s32, s32, f32);
void func_00524408(void *, s32, s32);
f32 func_005244B8(void *, f32, f32, f32);
void func_00524CF8(void *, s32, s32, s32, s32, f32, f32);
f32 func_00525D80(void *, void *);
void func_00525DE8(void *, void *, void *, f32);
void func_00526138(void *, void *, void *, s32 *, f32);
void func_00526EA8(void *);
void func_00535C38(void *);
void func_00535E60(void *);
s32 func_0053C920__pal(void *);
s32 func_0053D788(void *);
s32 func_0053DBB0(void *);
TypeD *func_0054A290__pal(s32, s32);

TypeH D_00220DE0 = { D_003392F8 };

static __inline__ s64 riding(Type1 *o) {
    s64 r = 0;
    if (o != NULL && o->f25CC != 0x9B && o->f2F28 != NULL) {
        { s32 b = o->f2F28->f4 != NULL; r = b; }
    }
    return r & 0xFF;
}

static __inline__ s64 strafing(Type1 *o) {
    s64 r = 0;
    if (o->f25CC == 1 || o->f25CC == 0x1D || o->f2ECE != 0 || o->f2ED0 != 0) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 below_floor(Type1 *o, vu0_q pos) {
    s64 r = 0;
    if (vec_z(pos) < D_0022145C && o->f2CC > 2.0f && o->f266E == 0 && o->f25CC != 0x76 && o->f25CC != 0x99 && o->f25CC != 0x7E && o->f25CC != 0x7A) {
        { s32 b = o->f25CC != 0x31; r = b; }
    }
    return r & 0xFF;
}

static __inline__ s32 firing(Type1 *o) {
    s32 r = 0;
    if (o->f265A != 0 && o->f2658 != 0) {
        { s32 b = o->f2EF0->f54 == o->f2DD4; r = b; }
    }
    return r;
}

static __inline__ f32 times(f32 x, f32 k) {
    return x * k;
}

static __inline__ f32 len_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 len_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q one = ones_here();
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), one, acc), saved));
}

static __inline__ f32 dist_xyz(vu0_q *p, vu0_q *q) {
    vu0_q saved[5];
    vu0_q b = *q;
    vu0_q one = ones_here();
    vu0_q v = vu0_sub_xyz(*p, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_scheduled_xyz(vu0_mul(v, v), one), saved));
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q low) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(low));
    return v;
}

/* A row of three floats and a zero. */
static __inline__ vu0_q row(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    vu0_q xy = vu0_quad_floats(x, y);
    return vu0_join(xy, zw);
}

/* v turned by the angles around y and z, into out. */
static __inline__ void turn_yz(vu0_q *out, vu0_q v, f32 y, f32 z) {
    Vec ang;
    f32 cs[2];
    vu0_q m[3];
    Vec *a = &ang;
    s32 vf15;
    f32 s0, c0, s1, c1, s2, c2;
    ang.q = 0;
    ang.f[1] = y;
    ang.f[2] = z;
    vu0_sin_cos(a->f[0], cs, vf15);
    s0 = cs[0];
    c0 = cs[1];
    vu0_sin_cos(a->f[1], cs, vf15);
    s1 = cs[0];
    c1 = cs[1];
    vu0_sin_cos(a->f[2], cs, vf15);
    s2 = cs[0];
    c2 = cs[1];
    m[0] = row(c1 * c2, c1 * s2, -s1);
    m[1] = row(c2 * (s0 * s1) - c0 * s2, c0 * c2 + s0 * s1 * s2, c1 * s0);
    m[2] = row(c0 * s1 * c2 + s0 * s2, -c2 * s0 + c0 * s1 * s2, c0 * c1);
    *out = v;
    *out = vu0_turn(*out, m);
}

static __inline__ vu0_q add_xy(vu0_q v, vu0_q d) {
    __asm__("vadd.xy %0, %0, %1" : "+j"(v) : "j"(d));
    return v;
}

static __inline__ vu0_q between(vu0_q b, vu0_q a) {
    return vu0_sub_xyz(a, b);
}

static __inline__ void add_polar(vu0_q *p, f32 angle, f32 r) {
    f32 cs[2];
    s32 vf15;
    vu0_q q = vu0_call_c60(angle, vf15);
    cs[0] = vec_x(q);
    cs[1] = vec_x(__builtin_prot3w(q));
    *p = add_xy(*p, pcpyld_asm(0, vu0_quad_xy(cs[1] * r, cs[0] * r)));
}

static __inline__ s32 blocked(Type1 *o) {
    s32 r = 0;
    f32 moved = len_xyz(o->f150.q);
    if (moved < len_xyz(o->f130.q) * 0.75f || func_00515980(o, NULL, 1.0f, 1.25f) != 0) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 stalled(Type1 *o) {
    s64 r = 0;
    if (o->f1D0C == 0 && (o->f25CC == 0xA || o->f25CC == 0x10) && o->f218 < 0.9f && o->f226 != 0 && len_xyz(o->f130.q) > 0.14000002f
        && len_xyz(o->f150.q) < len_xyz(o->f130.q) * 0.5f && o->f1DC8 == 0 && o->f2CC < 2.0f) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 fell(Type1 *o, s32 frames) {
    s64 r = 0;
    if (vu0_lane_z(o->fA0.q) < o->f2E4 - 1.2f || o->f370 >= frames) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 sank(Type1 *o, vu0_q pos, s32 frames) {
    s64 r = 0;
    if (vec_z(pos) < o->f2E4 - 1.2f || o->f370 >= frames) {
        r = 1;
    }
    return r & 0xFF;
}

/* A rate of the game for one frame, scaled by the hero's own. */
static __inline__ f32 scaled(f32 rate, f32 value, f32 step) {
    return rate * value * step;
}

/* vu0_resize_copy with this file's ones. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q weight = ones_here();
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, state;

    vu0_resize_start(v, length, weight, r, sum, state);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* vu0_normalize with this file's ones. */
static __inline__ void make_unit(vu0_q *unit) {
    vu0_q saved[2], sum;
    s32 bits, acc, q;
    sum = vu0_sum_acc(vu0_mul(*unit, *unit), ones_here(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/* v made one unit long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;
    make_unit(&r);
    return r;
}

/* v times the float whose IEEE word is given. The quadword is built and used
 * in one variable. */
static __inline__ vu0_q scale_word(vu0_q v, s32 w) {
    vu0_q x;
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(w));
    x = vu0_scale(v, x);
    return x;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q u = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(u, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, scale_word(quat, 0x3FB504F3 /* the square root of 2 */));
}

static __inline__ u8 is_mine(Type1 *o) {
    return o->f266D;
}

static __inline__ void copy_to(vu0_q *d, const vu0_q *s) {
    *d = *s;
}

static __inline__ void add_to(vu0_q *d, const vu0_q *a, const vu0_q *b) {
    *d = vu0_add_xyz(*a, *b);
}

/* The step of length r in the direction of angle, in x and y. */
static __inline__ vu0_q polar(f32 angle, f32 r) {
    f32 cs[2];
    s32 vf15;
    vu0_q q = vu0_call_c60(angle, vf15);
    cs[0] = vec_x(q);
    cs[1] = vec_x(__builtin_prot3w(q));
    return pcpyld_asm(0, vu0_quad_xy(cs[1] * r, cs[0] * r));
}

static __inline__ void polar_to(vu0_q *d, f32 angle, f32 r) {
    *d = polar(angle, r);
}

static __inline__ void add_xy_to(vu0_q *d, const vu0_q *a, const vu0_q *b) {
    __asm__("vadd.xy %0, %1, %2" : "=j"(*d) : "0"(*a), "j"(*b));
}

/* p moved by r in the direction of angle. */
static __inline__ void move_polar(vu0_q *p, f32 angle, f32 r) {
    vu0_q d, step, sum;
    polar_to(&d, angle, r);
    copy_to(&step, &d);
    add_xy_to(&sum, p, &step);
    copy_to(p, &sum);
}

static __inline__ s32 rail_step(s32 path, vu0_q *p, s32 *idx, f32 *t, f32 step, s32 wrap) {
    return func_00496170(path, p, idx, t, step, wrap) != 0;
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_00535F90(Type1 *o) __attribute__((register_precision(s2, 128)));

/* The hero's per-frame state machine: checks each state's way out and changes to the next one. */
void func_00535F90(Type1 *o) {
    Type2 *moby;
    s32 state;
    s32 sub;
    s32 anim;

    moby = o->f2EF0;
    state = o->f25D4;
    sub = o->f25D0;
    anim = moby->f54;
    if (func_005196E0(o, 1) != 0) {
        goto end;
    }
    func_005238F8(o);
    if (o->f2E20 <= 0.0f) {
        if (o->f266D != 0 || !riding(o) || o->f2F28->f4->f44 <= 0.0f) {
            if (o->f25CC < 3 || o->f25CC == 0x7D || o->f25CC == 0x37 || o->f25CC == 0x1D || o->f25CC == 7 || o->f25CC == 0xB || o->f25CC == 0x11 || o->f25CC == 0x12 || o->f25CC == 0x17 || o->f25CC == 0x18 || o->f25CC == 0x13 || o->f25CC == 0x91 || o->f25CC == 0x95 || o->f25CC == 0x96 || o->f25CC == 0x97 || o->f25CC == 0x2B) {
                o->f14->f3C(o, 0x39, 1, 0, 1);
                goto end;
            }
        }
    }
    if (func_0053C920__pal(o) != 0) {
        goto end;
    }
    if (D_0021EE54.f0 != 1) {
        if (func_0053D788(o) != 0) {
            goto end;
        }
        if (func_0053DBB0(o) != 0) {
            goto end;
        }
    }
    if ((o->f2F00->f1A4 & func_004913B8(0x10, 0)) || (o->f2F00->f1C4 & func_004913B8(0x10, 0))) {
        if (o->f22F0[0].f1C != 2 && D_003D7DC8[o->f2F10].f0 == 0 && D_L00_002223C4 >= 8 && !strafing(o) && o->f25D4 != 0x14 && o->f266C == 0
            && (o->f2664 == 0 || o->f38A != 0) && (o->f2666 == 0 || o->f38A != 0)) {
            o->f2ED8 = 0x12C;
        }
    }
    if (below_floor(o, o->fA0.q)) {
        if (D_0021DE98 % 20 == 5) {
            o->f14->f3C(o, 0x7A, 1, 0, 1);
        } else {
            o->f14->f3C(o, 0x76, 1, 0, 1);
        }
        goto end;
    }
    switch (o->f25CC) {
    case 0x0: {
        s32 loose;
        s32 now;
        s32 go;
        s32 turned;

        if (o->f2EE0 == 0) {
            func_00535E60(o);
        }
        loose = 1;
        o->f5F6 = 0;
        if (o->f22F0[3].f24 == 2) {
            if (o->f22F0[3].f0 != NULL && (o->f22F0[3].f0->f55 & 2) && o->f22F0[3].f0->f54 != 1) {
                func_00474148(o->f22F0[3].f0, 1, 6, 0.0f);
            }
            if (o->f22F0[3].f4 != NULL && (o->f22F0[3].f4->f55 & 2) && o->f22F0[3].f4->f54 != 1) {
                func_00474148(o->f22F0[3].f4, 1, 6, 0.0f);
            }
        }
        if (o->f22F0[0].f28 == 5) {
            loose = 0;
        }
        now = moby->f54;
        if (now == func_00513728(o, 0) && loose) {
            s32 pick;
            if (func_005230A8(o, &pick) != 0) {
                Type5 *row;
                o->f3CA = 0x64;
                o->f2DD0 = pick;
                row = &o->f2D78[pick];
                row->fC = row->f8 * 50.0f;
                func_00524030(o, row->f0, 0, 0, 10.0f);
            }
        } else if (o->f648 & 2) {
            if (!firing(o)) {
                o->f265A = 0;
                if (o->f2EF0->f54 == o->f2DD4) {
                    if (o->f22F0[0].f28 == 3) {
                        func_00524030(o, 0x3E, 0, 0, -2.0f);
                        func_00474148(o->f22F0[0].f0, 4, -2, 0.0f);
                    } else {
                        func_00524030(o, func_00513728(o, 0), 0, 0, -2.0f);
                    }
                } else {
                    func_00524030(o, func_00513728(o, 0), 0, 0, -2.0f);
                }
            }
        }
        if (o->f370 >= 0x9) {
            Type2 *item = o->f22F0[3].f4;
            if (item != NULL && item->f54 == 1 && func_00453CE8(&o->f265C) != 0 && o->fA78 < 0.55850536f && o->fA74 < 0.34906584f && o->f22F0[3].f24 == 2) {
                o->f265C = func_00472E70(0x5C, 0xE1);
                func_00523E68(o);
            }
        }
        if (o->f265A != 0 && o->f64C == 0 && o->f2658 != 0 && o->f2660 == 0) {
            s32 item = -1;
            if (o->f22F0[0].f24 == 2) {
                item = o->f22F0[0].f28;
            }
            if (item != o->f2DD8) {
                func_005179B0(o);
            } else {
                s16 a = func_0054A290__pal(item, 0)->f30;
                if (o->f2EF0->f54 != a) {
                    o->f2DD4 = a;
                    func_00524030(o, a, 0, 0, -4.0f);
                }
            }
        }
        func_0051C2E8(o, 0, 1.0f);
        if (o->f438 != 0 && o->f2FC == 0) {
            o->f14->f3C(o, 0x78, 1, 0, 1);
            break;
        }
        if (o->f2FE >= 4 && o->f2CC > 0.4f) {
            if (o->f25D8 != 8 || o->f370 >= 0xC) {
                o->f14->f3C(o, 6, 1, 0, 1);
            }
            break;
        }
        if (o->f3BA != 0) {
            break;
        }
        if (D_0021EE54.f0 == 1) {
            s32 mask = D_00171DB8.fA8[o->f2F10] == 0 ? 4 : 1;
            if ((func_004902C0(o->f2F00) & mask) && o->f25CC != 1 && o->f25CC != 0x1D) {
                if (func_004902C0(o->f2F00) & 0x20) {
                    if (o->f2EE0 == 0) {
                        func_00535C38(o);
                    }
                    o->f2EE0 = 4;
                    if (o->f266D != 0) {
                        func_00497808(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x95, 1, 0, 1);
                    break;
                }
                if (func_004902C0(o->f2F00) & 0x10) {
                    if (o->f2EE0 == 0) {
                        func_00535C38(o);
                    }
                    o->f2EE0 = 4;
                    if (o->f266D != 0) {
                        func_00497808(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x96, 1, 0, 1);
                    break;
                }
                if (func_004902C0(o->f2F00) & 0x40) {
                    if (o->f2EE0 == 0) {
                        func_00535C38(o);
                    }
                    o->f2EE0 = 4;
                    if (o->f266D != 0) {
                        func_00497808(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        {
            s32 ok = 1;
            if (o->f25D8 == 1 || o->f25D8 == 0x1D) {
                if (o->f370 <= 3) {
                    ok = 0;
                }
            }
            if (ok && o->f2F8 != 1) {
                if (func_005228E0(o, o->f3BC != 0 ? 1 : 6, 0) != 0) {
                    break;
                }
            }
        }
        if (o->f2F8 == 1 && D_0021EEAC == 0 && func_00490330(func_004913B8(0x40, o->f2F10), 6, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x70, 1, 0, 1);
            break;
        }
        func_004913B8(8, o->f2F10);
        if (o->f4AC != 0) {
            o->f14->f3C(o, 0x27, 1, 0, 1);
            break;
        }
        go = 1;
        if ((o->f25D8 == 1 || o->f25D8 == 0x1D) && o->f370 < 0x14 && o->f2F8 != 1) {
            func_0051C2E8(o, 0, 1.0f);
            if (func_00454410(o->f17A0, o->f2CE8) > 1.2217305f && dist_xyz(&o->fA0.q, &o->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051BFA8(o, 0.17453292f);
        if (go && (turned != 0 || o->f2E08 > 0.22f)) {
            u8 side = o->f43B;
            func_00513E28(o, side, 0, 0, 0x1E);
            func_00513E28(o, side, 1, 0, 0x1E);
            o->f14->f3C(o, 2, 1, 0, 1);
            break;
        }
        break;
    }
    case 0x95:
    case 0x96:
    case 0x97: {
        s32 go;
        s32 turned;

        if (o->f648 & 2) {
            o->f14->f3C(o, 0, 1, 0, 1);
        }
        if (o->f2FE >= 4 && o->f2CC > 0.4f) {
            if (o->f25D8 != 8 || o->f370 >= 0xC) {
                o->f14->f3C(o, 6, 1, 0, 1);
            }
            break;
        }
        go = 1;
        if ((o->f25D8 == 1 || o->f25D8 == 0x1D) && o->f370 < 0x14 && o->f2F8 != 1) {
            func_0051C2E8(o, 0, 1.0f);
            if (func_00454410(o->f17A0, o->f2CE8) > 1.2217305f && dist_xyz(&o->fA0.q, &o->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051BFA8(o, 0.17453292f);
        if (go && (turned != 0 || o->f2E08 > 0.22f)) {
            u8 side = o->f43B;
            func_00513E28(o, side, 0, 0, 0x1E);
            func_00513E28(o, side, 1, 0, 0x1E);
            o->f14->f3C(o, 2, 1, 0, 1);
            break;
        }
        {
            s32 mask = D_00171DB8.fA8[o->f2F10] == 0 ? 4 : 1;
            if ((func_004902C0(o->f2F00) & mask) && o->f25CC != 1 && o->f25CC != 0x1D) {
                if (func_004902C0(o->f2F00) & 0x20) {
                    o->f2EE0 = 4;
                    if (o->f266D != 0) {
                        func_00497808(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x95, 1, 0, 1);
                    break;
                }
                if (func_004902C0(o->f2F00) & 0x10) {
                    o->f2EE0 = 4;
                    if (o->f266D != 0) {
                        func_00497808(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x96, 1, 0, 1);
                    break;
                }
                if (func_004902C0(o->f2F00) & 0x40) {
                    o->f2EE0 = 4;
                    if (o->f266D != 0) {
                        func_00497808(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        go = 1;
        if ((o->f25D8 == 1 || o->f25D8 == 0x1D) && o->f370 < 0x14 && o->f2F8 != 1) {
            func_0051C2E8(o, 0, 1.0f);
            if (func_00454410(o->f17A0, o->f2CE8) > 1.2217305f && dist_xyz(&o->fA0.q, &o->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051BFA8(o, 0.17453292f);
        if (go && (turned != 0 || o->f2E08 > 0.22f)) {
            u8 side = o->f43B;
            func_00513E28(o, side, 0, 0, 0x1E);
            func_00513E28(o, side, 1, 0, 0x1E);
            o->f14->f3C(o, 2, 1, 0, 1);
            break;
        }
        break;
    }
    case 0x39:
    case 0x6A:
    case 0x7F:
    case 0x81:
    case 0x94: {
        s32 kind = o->f25CC != 0x39 && o->f25CC != 0x94;
        if ((o->f648 & 2) || o->f2667 != 0) {
            s32 wait = 0x43;
            if (D_0021EE54.f0 == 1) {
                wait = 1;
            }
            if (o->f3DC != 0) {
                o->f640 = 0.0f;
                o->f2667 = 1;
                func_00453D20(&o->f3DC);
                return;
            }
            if (o->f370 > wait) {
                func_0051AA80(o, kind);
            }
            return;
        }
        if (func_00453CE8(&o->f3F8) == 2) {
            func_0051AA80(o, kind);
        }
        break;
    }
    case 0x99: {
        s64 mine = is_mine(o);

        if (is_mine(o) == 0) {
            if (o->f648 & 2) {
                o->f640 = 0.0f;
            }
            return;
        }
        if (D_0021EE54.f0 == 1 && (D_00354694[0] != 0 || o->f3B2 < 0 || D_0021E078->f24 < 0) && (u8)mine) {
            if (func_00497A90(o->f14->f4C(o)) != 0) {
                func_00497A70(o->f14->f4C(o));
            }
            return;
        }
        if (D_0021EE54.f0 != 0 || D_0021EE58 != 1) {
            if (o->f3B2 != 0) {
                if (D_0021EE54.f0 == 1 && o->f266D != 0 && o->f3B2 % 60 == 0) {
                    func_004985F0(0x1C);
                }
                func_00453D20(&o->f3B2);
                if (D_0021EE54.f0 == 1 && o->f266D != 0) {
                    s32 who;
                    s32 secs;
                    s32 cents;
                    f32 rate;
                    s32 lives;
                    s32 last;

                    who = o->f14->f4C(o);
                    D_00220DE0.f0 = D_003392F8;
                    if (o->f3B2 == 0) {
                        func_004985F0(0x1C);
                    }
                    if (func_004977E0(who) == 3 || func_004977E0(who) == 4) {
                        D_00220DE0.f0 = &D_003392F8[who];
                    }
                    secs = o->f3B2 / 60;
                    rate = 60.0f;
                    cents = (s32)(o->f3B2 / rate * 100.0f) % 100;
                    func_0011D920(*D_00220DE0.f0, D_00220DE8, func_0045E850(0x25FB), secs, cents);
                    lives = func_0047F5A8(who);
                    if (lives > 0 && func_00497A90(who) == 0 && D_00354694[0] == 0 && func_00511CC0(who)->f31E0 == NULL) {
                        s32 mode = func_00497868(who);
                        if (mode != 2 && func_004985D0(who) == mode) {
                            func_00497A08(who, 0x10, D_0047F4F0, D_0047F538, 3, 0);
                        }
                    }
                    if (func_00497A90(who) != 0 && lives <= 0) {
                        func_00497A70(who);
                    }
                    if (func_00497A90(who) != 0) {
                        func_00497A50(who, *D_00220DE0.f0);
                        last = lives < 2;
                        func_00497A30(who, last ? D_00220DF8 : func_0045E850(0x25FA));
                        if (!last) {
                            func_0045E168(0x333D, 0x788, 2);
                        }
                    } else {
                        Type1 *p;
                        s32 shown = 0;
                        p = func_00511CC0(who);
                        if (p->f31E0 != NULL && p->f31E0->fBC == 0x2075) {
                            s32 (**cb)(Type2 *) = func_0046DD08(0x2075, 0, 0x24);
                            if (cb != NULL && *cb != NULL && p->f2F14 != (*cb)(p->f31E0)) {
                                p->f31E0 = NULL;
                                if (lives > 0) {
                                    s32 mode = func_00497868(who);
                                    if (mode != 2 && func_004985D0(who) == mode) {
                                        func_00497A50(who, *D_00220DE0.f0);
                                        func_00497A30(who, lives < 2 ? D_00220DF8 : func_0045E850(0x25FA));
                                        shown = 1;
                                        func_00497A08(who, 0x10, D_0047F4F0, D_0047F538, 3, 0);
                                    }
                                }
                            }
                        }
                        if (!shown) {
                            func_004978E8(who, *D_00220DE0.f0);
                        }
                    }
                    func_004A6030(who, 2.0f);
                }
            } else if (D_0021EE54.f0 == 1 && o->f266D != 0) {
                s32 who;
                s32 lives;
                who = o->f14->f4C(o);
                lives = func_0047F5A8(who);
                if (lives > 0 && func_00497A90(who) == 0 && D_00354694[0] == 0 && func_00511CC0(who)->f31E0 == NULL) {
                    s32 mode = func_00497868(who);
                    if (mode != 2 && func_004985D0(who) == mode) {
                        func_00497A30(who, lives < 2 ? D_00220DF8 : func_0045E850(0x25FA));
                        func_00497A08(who, 0x10, D_0047F4F0, D_0047F538, 3, 0);
                    }
                }
                if (func_00497A90(who) != 0 && lives <= 0) {
                    func_00497A70(who);
                }
                if (func_00497A90(who) != 0) {
                    func_00497A50(who, func_0045E850(0x12A5));
                } else {
                    Type1 *p = func_00511CC0(who);
                    if (p != NULL && p->f31E0 == NULL) {
                        func_004978E8(who, func_0045E850(0x12A5));
                    }
                }
            }
            if (is_mine(o) != 0) {
                s32 again = 0;
                s32 who = o->f14->f4C(o);
                s32 mode;
                s32 state = func_00497868(who);
                if (state != 2 && func_004985D0(who) == state) {
                    again = (o->f2F00->f1A4 >> 6) & 1;
                }
                mode = D_0021EE54.f0;
                if (mode == 1) {
                    Type1 *p = func_00511CC0(who);
                    if (p != NULL && p->f31E0 != NULL) {
                        again = 1;
                    }
                }
                if (o->f3B2 == 0 && again) {
                    if (func_00497A90(who) != 0) {
                        if (func_00497AB0(who) == 0) {
                            func_00497A70(who);
                        }
                    } else {
                        func_00526EA8(o);
                        func_0051B270(o);
                    }
                }
            }
        } else {
            if (o->f3B2 != 0) {
                func_00453D20(&o->f3B2);
                if (D_0021DE98 != 0x1E || D_0021F218 != 4) {
                    func_00497948(o->f2F10, func_0045E850(0x25FB), o->f3B2);
                } else {
                    o->f3B2 = 0x64;
                    D_L01_0021EC5C = 2;
                }
                {
                    s32 i;
                    Type1 *other;
                    for (i = 0, other = D_003367B8[0]; i < 10; i++, other = D_003367B8[i]) {
                        if (other != NULL && other != o && other->f25CC == 0x99) {
                            D_0021F224 = D_0021F224 + 1;
                            func_00449B28(0xD, 0);
                            D_L00_00346950.f18 = 1;
                            D_00171228.f11 = 1;
                        }
                    }
                }
            } else {
                func_00526EA8(o);
                func_0051B270(o);
                o->f39C = 0x27;
            }
        }
        return;
    }
    case 0x36:
        if (o->f3C4 == 0 && func_00490330(func_004913B8(0x40, o->f2F10), 7, 0, o->f2F00) != 0 && o->f370 >= 0x9) {
            o->f14->f3C(o, 0x12, 1, 0, 1);
            break;
        }
        o->f2666 = 1;
        if (o->f2661 != 0 && o->f2E14 < 0.4f && o->f14->f3C(o, 0, 0, 0, 1) != 0) {
            func_00524030(o, func_00513728(o, 0), 0, 0, 15.0f);
        }
        if (o->f2E08 > 0.2f && o->f370 >= 0x9) {
            o->f14->f3C(o, 0x35, 1, 0, 1);
        }
        break;
    case 0x35: {
        s32 a;
        vu0_q zero;

        if (o->f3C4 == 0 && func_00490330(func_004913B8(0x40, o->f2F10), 7, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x12, 1, 0, 1);
            break;
        }
        if (o->f2661 != 0 && o->f2E14 < 0.7f) {
            o->f14->f3C(o, 0x72, 0, 0, 1);
            a = 0xB;
            if (o->f2EF0->f24->f74 == 0) {
                a = 6;
            }
            func_00524030(o, a, 0, 0, 14.0f);
            zero = vu0_const_x(0);
            o->f130.q = vu0_set_z(o->f130.q, zero);
            o->f150.q = vu0_set_z(o->f150.q, zero);
        }
        if (o->f2E08 < 0.1f && o->f1784 == 0.0f && o->f1C48 == 0) {
            o->f14->f3C(o, 0x36, 1, 0, 1);
        }
        break;
    }
    case 0x74:
        if (o->f370 >= 0x2B) {
            o->f14->f3C(o, 0x36, 0, 0, 1);
        }
        break;
    case 0x14: {
        Type6 *row;
        s32 early;

        if (o->f25CC == 0x14) {
            s32 n = func_005244B8(o, 60.0f, scaled(D_0021DE80.f0, 130.0f, o->f25C4), -1.0f);
            s32 k = 0x1A;
            if (o->f2FE != 0 && n >= 0x10) {
                o->f640 = 0.01f;
            } else if (o->f1850 == 0.0f) {
                o->f640 = 0.33f;
            } else if (o->f1850 != 0.0f && o->f2FE != 0 && n != 0 && k - o->f658 > 1.0f) {
                func_005146F8(o, k, n, 0.5f, -1.0f);
                if (o->f2CC < 0.7f) {
                    o->f640 = (o->f640 > 0.75f ? o->f640 : 0.75f);
                }
            } else if (o->f2FE == 0 && o->f658 < k) {
                o->f640 = 2.0f;
            } else {
                o->f640 = 1.0f;
            }
        }
        row = &D_003D3A68[o->f184C];
        early = ((s32)o->f658 - row->fC) * 2;
        if (o->f2F0 != 0 && row->f14 < o->f658 && o->f64C == 0 && func_00490330(func_004913B8(0x40, o->f2F10), early, 0, o->f2F00) != 0) {
            func_004913B8(8, o->f2F10);
            o->f14->f3C(o, 7, 1, 0, 1);
            break;
        }
        if (o->f64C == 0 && row->f18 < o->f658) {
            o->f14->f3C(o, 0, 0, 0, 1);
        }
        break;
    }
    case 0x91:
        if (o->f22F0[0].f28 != 0xF) {
            o->f14->f3C(o, 0, 1, 0, 1);
            break;
        }
    case 0x13:
    case 0x15: {
        Type6 *row = &D_003D3A68[o->f184C];
        s32 early = ((s32)o->f658 - row->fC) * 2;

        if (o->f25CC == 0x15) {
            early = 7;
        }
        if (o->f2F0 != 0 && o->f2ECE == 0 && row->f14 < o->f658 && o->f64C == 0 && !(o->f25CC == 0x15 && o->f2F8 == 1)
            && func_00490330(func_004913B8(0x40, o->f2F10), early, 0, o->f2F00) != 0) {
            func_004913B8(8, o->f2F10);
            o->f14->f3C(o, 7, 1, 0, 1);
            break;
        }
        if (o->f64C == 0 && o->f658 > 34.0f) {
            if (o->f2ECE != 0) {
                o->f14->f3C(o, 1, 1, 0, 1);
                break;
            }
            if (o->f2E08 > 0.9f) {
                o->f14->f3C(o, 2, 0, 0, 1);
                if (o->f25CC == 2) {
                    func_00524030(o, 6, D_00220C60[o->f25D0], 0, 11.0f);
                }
                break;
            }
        }
        if (o->f64C == 0 && row->f18 < o->f658) {
            if (o->f2E08 > 0.8f) {
                o->f14->f3C(o, 2, 1, 0, 1);
                break;
            }
            if (row->f18 + 5 < o->f658 || (o->f648 & 2)) {
                o->f14->f3C(o, 0, 0, 0, 1);
            }
            break;
        }
        if (o->f25CC == 0x15) {
            if (o->f22F0[0].f28 != 1) {
                o->f14->f3C(o, 0, 1, 0, 1);
                break;
            }
            if (o->f22F0[0].f1A == 0 && o->f658 < 59.0f && o->f658 > 2.5f && o->f370 >= 0x8) {
                func_00524408(o, 0x2D, 8);
            }
        }
        break;
    }
    case 0x85:
        if (o->f658 > 37.0f && o->f64C == 0 && func_00490330(func_004913B8(0x40, o->f2F10), 6, 0, o->f2F00) != 0) {
            func_004913B8(8, o->f2F10);
            o->f14->f3C(o, 7, 1, 0, 1);
            break;
        }
        if (o->f64C == 0 && o->f658 > 37.0f) {
            o->f14->f3C(o, 0, 0, 0, 1);
            func_00524030(o, func_00513728(o, 0), 0, 0, 12.0f);
            break;
        }
        if (o->f25CC == 0x15 && o->f370 >= 0x38 && o->f658 < 80.0f) {
            break;
        }
    case 0x79:
        if (o->f648 & 2) {
            o->f14->f3C(o, 0, 1, 0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x72: {
        s32 frames;

        if (D_0021EE54.f0 != 1) {
            func_00535E60(o);
        }
        if (o->f1C8E != 0) {
            o->f1C8E = 0;
        }
        if (o->f438 != 0 && o->f2FC == 0) {
            o->f14->f3C(o, 0x78, 1, 0, 1);
            break;
        }
        if (o->f2FE >= 6 && !(o->f25DC == 0x12 && o->f2661 != 0) && o->f2CC > 1.35f && func_00523630(o) == 0) {
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        frames = o->f3BC != 0 ? 1 : 7;
        if (func_00490330(func_004913B8(0x40, o->f2F10), frames, 0, o->f2F00) != 0 && (o->f2FE < 7 || o->f3C0 != 0)) {
            func_0051C2E8(o, 0, 1.0f);
            if (func_005228E0(o, frames, 1) == 0) {
                if (o->f2E08 > 0.85f) {
                    s32 kind;
                    if (o->f5F4 != 0 || ((kind = o->f1AE0) == 1 && func_00490330(0x28, 2, 0, o->f2F00) != 0 && func_005167E8(o) != kind && func_005167E8(o) != 0xF)) {
                        if (o->f25CC != 0x10) {
                            o->f14->f3C(o, 7, 1, 0, 1);
                            break;
                        }
                    }
                    o->f14->f3C(o, 9, 1, 0, 1);
                } else {
                    o->f14->f3C(o, 7, 1, 0, 1);
                }
                break;
            }
            break;
        }
        if (o->f2FE != 0) {
            break;
        }
        func_004913B8(8, o->f2F10);
        if (o->f25CC == 2) {
            if (o->f2661 != 0) {
                o->f14->f3C(o, 0x72, 1, 0, 1);
            }
        } else if (o->f25CC == 0x72 && o->f2661 == 0) {
            o->f14->f3C(o, 2, 1, 0, 1);
        }
        if (o->f4AC != 0) {
            o->f14->f3C(o, 0x27, 1, 0, 1);
            break;
        }
        {
            s32 turned = func_0051BFA8(o, 0.034906585f);
            if (o->f25CC == 2) {
                if ((o->f2E08 < 0.17f || o->f3BA != 0) && turned == 0 && (o->f1C90 == 0 || __builtin_fabsf(o->f17A8) < 0.017453292f)) {
                    if (func_005237C8(o) != 0) {
                        break;
                    }
                    if (o->f265A == 0 || o->f22F0[0].f28 == 2 || o->f22F0[0].f28 == 0xD || o->f22F0[0].f28 == 0xB) {
                        if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                            s32 a;
                            o->f1A0 = func_004FF0F0(o->f1A0, 0.030000001f);
                            o->f1784 = (o->f1784 < 0.030000001f ? o->f1784 : 0.030000001f);
                            a = func_00513728(o, 0);
                            if (o->f22F0[0].f28 == 5 && o->f5F7 < 2) {
                                func_00524030(o, a, 0, 0, 13.0f);
                            } else {
                                func_00524030(o, a, 0, 0, -1.0f);
                            }
                        }
                    } else {
                        func_005229D8(o);
                    }
                } else {
                    func_005229D8(o);
                }
            } else if (o->f25CC == 0x72) {
                if (o->f2F00->f1D4 != 0) {
                    s32 slow = len_xy(o->f130.q) < scaled(D_0021DE7C.f0, 3.2f, o->f25C4);
                    if ((slow & 0xFF) && o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                        func_00524030(o, func_00513728(o, 0), 0, 0, 14.0f);
                    }
                }
                o->f640 = ((o->f1B0 * 29.166666f > 0.6f ? o->f1B0 * 29.166666f : 0.6f) < 1.05f ? (o->f1B0 * 29.166666f > 0.6f ? o->f1B0 * 29.166666f : 0.6f) : 1.05f);
            }
        }
        if (o->f2F8 == 0 && o->f22F0[1].f28 == 0x12 && o->f26A8 != 0) {
            o->f26C0 = 1;
        }
        break;
    }
    case 0x7D: {
        s32 done;

        done = 0;
        if (o->f2F8 != 0) {
            done = 1;
        }
        if (o->f370 >= 0x33) {
            done = 1;
        }
        if (o->f265A != 0) {
            done = 1;
        }
        if (done) {
            if (o->f26A8 != 0) {
                o->f26C0 = 1;
            }
            if (D_00171DB8.fA8[o->f2F10] == 1) {
                vu0_q dir;
                dir = resized(o->f40, o->f1AFC);
                dir = vu0_add_xyz(dir, o->fA0.q);
                func_00458520(&o->f1970, &dir, o->fB0.f[2], 0.0f);
            }
            func_00520E68(o, 9, 0);
            o->f3BA = 0x19;
            o->f14->f3C(o, 3, 0, 0, 1);
            func_00524030(o, 0xA, 4, 0, 9.0f);
            break;
        }
        if (o->f1E04 != 0) {
            o->f14->f3C(o, 0, 0, 0, 1);
            func_00524030(o, func_00513728(o, 0), 0, 0, -2.0f);
            break;
        }
        if (o->f226 != 0 && blocked(o)) {
            if (D_00171DB8.fA8[o->f2F10] == 1) {
                vu0_q dir;
                dir = resized(o->f40, o->f1AFC);
                dir = vu0_add_xyz(dir, o->fA0.q);
                func_00458520(&o->f1970, &dir, o->fB0.f[2], 0.0f);
            }
            o->f14->f3C(o, 0x79, 1, 0, 1);
        }
        break;
    }
    case 0x64:
        if (D_0021EEA8 != 0) {
            if (len_xyz(between(o->f1C10.q, o->fA0.q)) < 0.4f) {
                if (o->f1B0 < scaled(D_0021DE7C.f0, 2.7f, o->f25C4)) {
                    o->f14->f3C(o, 0x66, 1, 0, 1);
                }
                break;
            }
        } else {
            if (len_xy(between(o->f1C10.q, o->fA0.q)) < 0.3f) {
                if (o->f1B0 < scaled(D_0021DE7C.f0, 2.7f, o->f25C4) && func_00454410(o->fB0.f[2], vu0_lane_w(o->f1C10.q)) < 0.034906585f) {
                    o->f14->f3C(o, 0x66, 1, 0, 1);
                }
                break;
            }
        }
        func_005229D8(o);
        break;
    case 0x65:
        if (o->f648 & 2) {
            o->f14->f3C(o, 0x64, 1, 0, 1);
        }
        break;
    case 0x66:
        if (D_0021DEC4 != 0) {
            o->f14->f3C(o, 0, 1, 0, 1);
            break;
        }
        if (o->f1C34 == 0 && ((o->f648 & 2) || o->f1C30 != 0)) {
            o->f14->f3C(o, 0, 1, 0, 1);
        }
        if (o->f1C34 == 0 && len_xy(between(o->f1C10.q, o->fA0.q)) > 0.2f) {
            o->f14->f3C(o, 0x64, 1, 0, 1);
        }
        break;
    case 0x68: {
        if (o->f1F70 < 3 && o->f370 > o->f1F70 * 6 + 0x8) {
            vu0_q info;
            if (func_00490330(func_004913B8(0x40, o->f2F10), 6, &info, o->f2F00) != 0) {
                o->f14->f3C(o, 0x69, 1, 0, 1);
            }
        }
        if (fell(o, 0x8F)) {
            o->f2E20 = 0.0f;
            if (D_0021EE54.f0 == 1) {
                func_00520E68(o, 0x3E, 0);
            } else {
                func_00520E68(o, 0x2B, 0);
            }
            func_0051AA80(o, 0);
            return;
        }
        break;
    }
    case 0x7A:
        if (sank(o, o->fA0.q, 0x7E)) {
            o->f2E20 = 0.0f;
            func_0051AA80(o, 1);
            return;
        }
        break;
    case 0x7B:
        if (sank(o, o->fA0.q, 0x54)) {
            o->f2E20 = 0.0f;
            func_0051AA80(o, 1);
            return;
        }
        break;
    case 0x92:
        if (D_0021EE54.f0 == 0) {
            Type7 *spot;
            Type2 *part;
            s32 i;

            if (o->f3B2 != 0) {
                func_00453D20(&o->f3B2);
                return;
            }
            o->f2662 = 0;
            o->f2ED5 = -1;
            o->f2EF0->f34 &= 0x7FFF;
            o->f266E = 0;
            func_0051B910(o);
            o->f2DF0 = 0;
            part = func_00476F70(o->f2EF0);
            if (part != NULL) {
                part->f3C = 1;
            }
            spot = func_0046BDA0(o);
            if (spot != NULL) {
                func_00520F80(o, &spot->f0, &spot->f10, o->f3B2 != 0 ? 0 : 0x93, 1, 1, 1, 1);
            } else {
                func_00520F80(o, &o->f2F70, &o->f2F80, o->f3B2 != 0 ? 0 : 0x93, 1, 1, 1, 1);
            }
            if (o->f3B2 == 0) {
                o->f3B2 = 0x11;
                o->f2662 = 1;
            } else {
                o->f2EF0->f23 = 0x80;
                for (i = 0; i < 6; i++) {
                    Type1 *p = (Type1 *)((u8 *)o + i * 0x50);
                    if (p->f22F0[0].f0 != NULL) {
                        p->f22F0[0].f0->f23 = 0x80;
                    }
                    if (p->f22F0[0].f4 != NULL) {
                        p->f22F0[0].f4->f23 = 0x80;
                    }
                }
            }
            if (D_0021EE54.f0 != 1) {
                func_00520E68(o, 0x2A, 0x10);
            } else {
                func_00520E68(o, 0x3B, 0x10);
            }
        }
        return;
    case 0x93:
        if (func_00453D20(&o->f3B2) != 0 || D_0021DE3C == 2) {
            o->f14->f3C(o, 0, 1, 1, 1);
            o->f39C = 0x27;
        }
        break;
    case 0x6F:
        if (D_003D3A68[o->f184C].f18 < o->f658) {
            o->f14->f3C(o, 0, 1, 0, 1);
        }
        break;
    case 0x3: {
        f32 low;
        func_00535E60(o);
        if (o->f3BA == 0 && (o->f2F00->f1A4 & func_004913B8(0x40, o->f2F10))) {
            o->f14->f3C(o, 7, 1, 0, 1);
            break;
        }
        if (o->f3BA == 0) {
            func_004913B8(8, o->f2F10);
        }
        low = 0.3f;
        if (D_0021DE98 == 8 || D_0021DE98 == 0x1C) {
            low = 1.0f;
        }
        if (o->f2FE >= 8 && o->f2CC > low) {
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        if (o->f648 & 2) {
            o->f14->f3C(o, 0, 1, 0, 1);
            break;
        }
        if (o->f4AC != 0) {
            o->f14->f3C(o, 0x27, 1, 0, 1);
            break;
        }
        if (o->f2E08 > 0.2f && o->f3BA == 0) {
            o->f14->f3C(o, 0, 0, 0, 1);
        }
        break;
    }
    case 0x4:
        if (o->f3BA == 0 && (o->f2F00->f1A0 & func_004913B8(4, o->f2F10)) && func_00453CE8(&o->f2F9C) != 0 && o->f370 > 0
            && (D_00171DB8.fA8[o->f2F10] != 2 || o->f22F0[0].f28 == 5) && o->f25D4 != 0x14 && o->f14->f50(o) == 0) {
            o->f14->f3C(o, 1, 0, 0, 1);
            break;
        }
        if (!(o->f2F00->f1A0 & func_004913B8(4, o->f2F10)) && D_00171DB8.fA8[o->f2F10] != 0) {
            o->f2F9C = 0x8;
        }
        if (o->f438 != 0 && o->f2FC == 0) {
            o->f14->f3C(o, 0x78, 1, 0, 1);
            break;
        }
        if (func_00523578(o) != 0) {
            break;
        }
        if (func_00490330(0x80, 0xC, 0, o->f2F00) != 0 && o->f22F0[0].f1A == 0 && o->f22F0[0].f28 == 1) {
            if (o->f2EE8 != 0) {
                func_00523DF0(o, 0);
            } else {
                o->f14->f3C(o, 0x15, 1, 0, 1);
            }
        }
        if (o->f2FE >= 8 && (o->f25D8 != 8 || o->f370 >= 0xC)) {
            o->f14->f3C(o, 6, 1, 0, 1);
        }
        break;
    case 0x8C:
        if (o->f22F0[0].f28 != 0xE) {
            o->f14->f3C(o, 0, 1, 0, 1);
            break;
        }
        if (o->f1F1C != 0) {
            if (o->f1F10 != NULL) {
                o->f1F10->fBE |= 4;
            }
            o->f14->f3C(o, 0x8D, 1, 0, 1);
        }
        break;
    case 0x8D:
        if (o->f370 >= 0x4C) {
            o->f14->f3C(o, 0, 1, 0, 1);
        }
        break;
    case 0x23:
        if (func_00479920(o->f2EF0, 8.0f) != 0) {
            o->f14->f3C(o, 0x24, 1, 0, 1);
        }
        break;
    case 0x24: {
        s32 near;

        func_005146F8(o, 10.0f, o->f1EAC, 0.5f, -1.0f);
        if (o->f1EAC < 18.0f && o->f1EAC < 25.0f) {
            func_00524030(o, 0x14, 0, 0, 13.0f);
        }
        near = 0;
        if (o->f25D0 == 1 && o->f1EA0 < 0.080000006f) {
            near = 1;
        }
        if (near) {
            o->f1784 = (o->f1EA0 < 0.14000002f ? o->f1EA0 : 0.14000002f);
            if (o->f2CC < 0.3f) {
                o->f14->f3C(o, 0, 0, 0, 1);
                func_00524030(o, func_00513728(o, 0), 0, 0, 25.0f);
                break;
            }
            if (o->f2EF0->f54 == 0x14) {
                o->f14->f3C(o, 6, 0, 0, 1);
            } else {
                o->f14->f3C(o, 6, 0, 0, 1);
                func_00524030(o, 0x14, 0, 0, 14.0f);
            }
            o->f1E84 = scaled(D_0021DE80.f0, 42.0f, o->f25C4);
            o->f2DDC = 0;
            o->f1E80 = scaled(D_0021DE80.f0, 29.0f, o->f25C4);
        }
        break;
    }
    case 0x25:
        if (!(o->f2F00->f1A0 & o->f22F0[0].f10)) {
            o->f1784 = (o->f1EA0 < 0.14000002f ? o->f1EA0 : 0.14000002f);
            if (o->f2CC < 0.4f) {
                o->f14->f3C(o, 0, 1, 0, 1);
                break;
            }
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f2DDC = 0;
        }
        break;
    case 0x2B:
        if (!(o->f2F00->f1A0 & o->f22F0[0].f10) && o->f370 >= 0x9) {
            o->f14->f3C(o, 0x2C, 1, 0, 1);
            o->f1E84 = scaled(D_0021DE80.f0, 7.0f, o->f25C4);
            o->f1E80 = scaled(D_0021DE80.f0, 27.0f, o->f25C4);
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
    case 0x3F:
        if (o->f25CC == 0x3E) {
            o->f4FE = 0;
        }
        if (o->f25CC == 0x2A) {
            o->f22F0[0].f19 = 2;
        }
        if (o->f25CC != 0x3E) {
            s64 hit = 0;
            if (o->f226 != 0) {
                f32 radius = 0.5f;
                f32 up = 0.02f;
                vu0_q probe;
                if (o->f25CC - 0x28 < 2) {
                    up = 0.45f;
                }
                turn_yz(&probe, vu0_join(vu0_pair_const_q(0x3E800000, 0), vu0_z_and_zero(up + radius)), -o->f4C0, o->f4BC);
                probe = vu0_add_xyz(probe, o->fA0.q);
                if (func_004426C8(&probe, radius, 2, 0) != 0) {
                    if (D_00239858[0] != NULL && D_00239858[0]->fBC == 0x1212) {
                        D_00239858[0]->fBE |= 4;
                    }
                    hit = 1;
                }
            }
            if (hit || o->f4FE != 0) {
                o->f4FE = 0;
                o->f14->f3C(o, 0x3E, 1, 0, 1);
                break;
            }
        }
        if (o->f25CC == 0x27) {
            if (func_00490330(func_004913B8(0x40, o->f2F10), 6, 0, o->f2F00) != 0) {
                if (o->f4F8 != 0) {
                    o->f500 = 1;
                } else if (D_0021EE54.f0 != 1) {
                    o->f14->f3C(o, 0x28, 1, 0, 1);
                } else {
                    o->f14->f3C(o, 7, 1, 0, 1);
                }
                break;
            }
            if (o->f4B0 >= 5 || o->f538 >= 5) {
                if (o->f2CC > 8.0f) {
                    o->f3BA = 0x3A;
                }
                o->f388 = 0x3A;
                o->f14->f3C(o, 6, 1, 0, 1);
                o->f388 = 0x3A;
                o->f3FE = 7;
                break;
            }
            func_00454410(o->f2EFC->f18, func_00454328(o->f4BC, o->f4C8));
            if (func_00454410(o->f2EFC->f18, func_00454328(o->f4BC, o->f4C8)) > 2.0943952f) {
                if (func_00454370(o->f17A0, func_00454328(o->fB0.f[2], o->f9C8)) > 0.0f) {
                    o->f53C = -1;
                } else {
                    o->f53C = 1;
                }
                o->f4C8 = func_00454328(o->f4C8, 3.1415927f);
                o->f14->f3C(o, 0x3F, 1, 0, 1);
                break;
            }
            if (o->f4B0 == 0 && o->f538 == 0) {
                func_00490330(0x80, 0x8, 0, o->f2F00);
            }
            if (o->f4FC != 0) {
                if (o->f500 != 0) {
                    f32 y;
                    o->f14->f3C(o, 0x28, 1, 0, 1);
                    o->f504 = 1;
                    y = func_004756F8(o->fA0.q, o->f490, 0, o->f1B4, -o->f1D90);
                    {
                        y = func_00474650(0, vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(y)), 0, o->f1D90);
                    }
                    o->f1D78 = y;
                    o->f1D90 = o->f508;
                    o->f1D18 = y;
                    o->f1D7C = y + 0.05f;
                }
            }
            o->f4F8 = 0;
            o->f4FC = 0;
        } else if (o->f25CC == 0x2A) {
            if (func_00490330(func_004913B8(0x40, o->f2F10), 4, 0, o->f2F00) != 0 && D_003D3A68[o->f184C].f14 <= o->f658) {
                o->f14->f3C(o, 0x28, 1, 0, 1);
                break;
            }
            if (o->f4B0 == 0 && o->f538 == 0) {
                func_00490330(0x80, 0x8, 0, o->f2F00);
            }
            if (D_003D3A68[o->f184C].f18 < o->f658) {
                o->f14->f3C(o, 0x27, 1, 0, 1);
                break;
            }
            if (o->f4B0 >= 5 || o->f538 >= 5) {
                o->f14->f3C(o, 6, 1, 0, 1);
                o->f3FE = 7;
                o->f388 = 0x3A;
            }
        } else if (o->f25CC - 0x28 < 2 || o->f25CC == 0x3F) {
            if ((o->f4B0 >= 5 || o->f504 != 0) && o->f4AC != 0 && vu0_lane_z(o->fA0.q) - vu0_lane_z(o->f440.q) < 0.35f) {
                o->f14->f3C(o, 0x27, 1, 0, 1);
                break;
            }
            if (o->f4B0 >= 5) {
                o->f14->f3C(o, 6, 1, 0, 1);
                break;
            }
            if (o->f25CC == 0x28 && o->f370 < 0x8 && o->f1D0E == 0 && o->f2E08 > 0.5f && o->f4D0 == 0) {
                func_0051C2E8(o, 0, 1.0f);
                if (func_00454410(func_00454410(o->f17A0, o->f4BC), 1.5707964f) < 1.2217305f) {
                    f32 side = func_00454328(o->f4BC, 1.5707964f);
                    f32 r;
                    f32 lim;
                    if (func_00454410(o->f17A0, side) > 1.5707964f) {
                        side = func_00454328(o->f4BC, -1.5707964f);
                    }
                    lim = 4.5f;
                    for (r = 2.0f; r <= lim; r += 0.75f) {
                        vu0_q p;
                        s32 idx;
                        f32 t;
                        f32 none;
                        f32 unused;
                        s32 path;
                        vu0_q cross;
                        s32 e0;
                        s32 e4;
                        s32 e8;

                        copy_to(&p, &o->fA0.q);
                        idx = o->f4A4;
                        t = o->f4A8;
                        /* FAKEMATCH: none is 0.0f. The disc multiplies by it, but -ffast-math makes GCC fold f1B0 * 0.0f in
                         * three passes, and loop.c moves a plain 0.0f in front of the loop. An empty asm with two outputs
                         * hides the value from both: the first alternative is taken, and loads it; the second one is never
                         * chosen ("!"), but keeps the 0.0f in the operand. */
                        __asm__("" : "=f,!r"(none), "=f,f"(unused) : "0,F"(0.0f));
                        if (rail_step(o->f4A0, &p, &idx, &t, o->f1B0 * none, o->f4C4) != 0) {
                            vu0_q ahead = vu0_scale_xyz(o->f150.q, vu0_lit_x(40.0f));
                            add_to(&p, &o->fA0.q, &ahead);
                        }
                        move_polar(&p, side, r);
                        if (func_005164E0(o, p, &path, &cross, &e0, &e4, &e8, o->f4A0, 0, 1) != 0) {
                            o->f4D8 = o->f4A4;
                            o->f4D4 = o->f4A0;
                            o->f4DC = o->f4A8;
                            o->f4E0 = o->f4C4;
                            o->f480 = o->f440.q;
                            o->f4A0 = path;
                            o->f4C4 = e8;
                            func_00496C10__pal(path, &o->fA0, &o->f440, &o->f4A4, &o->f4A8, e8, 999.0f, 2.0f, none);
                            o->f4D0 = 1;
                            o->f4E8 = 0;
                            o->f14->f3C(o, 0x29, 1, 0, 1);
                            break;
                        }
                    }
                }
            }
            if (o->f1D1C < o->f370 && func_00525D80(o, &o->f130) < 0.001f) {
                o->f1D0E = 1;
            }
            if (o->f370 >= o->f1D1C + 1 && o->f370 < o->f1D1C + 7 && o->f1D0E == 0 && o->f64C == 0) {
                s32 span;
                func_00526138(o, &o->fA0, &o->f130, &span, o->f1D90);
                func_005146F8(o, o->f1D38, span, 0.5f, 0.36f);
                if (o->f4D0 != 0) {
                    o->f640 = ((o->f640 < 2.0f ? o->f640 : 2.0f) > 0.5f ? (o->f640 < 2.0f ? o->f640 : 2.0f) : 0.5f);
                }
            } else if (o->f1D0E != 0 && o->f1D0C == 0) {
                o->f1D1E = 0x19;
                if (o->f4B0 == 0) {
                    o->f1D1E = func_005244B8(o, 60.0f, o->f1D90, vu0_lane_z(o->f440.q));
                }
                if (o->f1D1E != 0) {
                    func_005146F8(o, o->f1D3C, o->f1D1E, 0.5f, 0.36f);
                }
                if (o->f4D0 != 0) {
                    o->f640 = ((o->f640 < 2.0f ? o->f640 : 2.0f) > 0.5f ? (o->f640 < 2.0f ? o->f640 : 2.0f) : 0.5f);
                }
                if (o->f4B0 == 0 && o->f538 == 0 && o->f2CC < 0.5f) {
                    f32 z = vu0_lane_z(o->fA0.q);
                    f32 next = z + vec_z(o->f130.q);
                    f32 floor = vu0_lane_z(o->f440.q);
                    s32 landed = next < floor;
                    if (landed & 0xFF) {
                        o->f640 = 1.0f;
                        o->f1D0C = 1;
                        o->f130.q = vu0_set_z(o->f130.q, vu0_float_x(floor - z));
                    }
                }
                if (vu0_lane_z(o->fA0.q) - vu0_lane_z(o->f440.q) < -2.5f) {
                    o->f14->f3C(o, 6, 1, 0, 1);
                    o->f3BA = 0x3A;
                    o->f3FE = 7;
                    o->f388 = 0x3A;
                    break;
                }
            }
            if (o->f56C != 0) {
                o->f14->f3C(o, 0x73, 1, 0, 1);
                break;
            }
            if (o->f1D0C != 0) {
                o->f25CC = 0x27;
                o->f1D0C = o->f1D0C + o->f25C4;
                func_00524030(o, 0x6B, 0, 0, 8.0f);
            } else if (o->f4B0 != 0 && o->f2FE == 0 && o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                func_00524030(o, 0x15, 4, 0, 5.0f);
            }
        } else if (o->f25CC == 0x3E) {
            s32 near;
            if (vu0_lane_z(o->f130.q) > 0.0f) {
                s32 span;
                f32 rate = scaled(D_0021DE80.f0, 23.0f, o->f25C4);
                func_00526138(o, &o->fA0, &o->f130, &span, rate);
                func_005146F8(o, 9.0f, span, 0.5f, -1.0f);
            }
            if (o->f4B0 != 0 && o->f2F0 != 0) {
                if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                    func_00524030(o, 0x15, 4, 0, 5.0f);
                }
                break;
            }
            if (o->f648 & 2) {
                o->f14->f3C(o, 0x27, 1, 0, 1);
                break;
            }
            near = 0;
            if (o->f370 >= 0x9 && vu0_lane_z(o->f130.q) < 0.0f && __builtin_fabsf(vu0_lane_z(o->fA0.q) - vu0_lane_z(o->f440.q)) < 0.3f) {
                near = 1;
            }
            if (near & 0xFF) {
                o->f14->f3C(o, 0x27, 1, 0, 1);
            }
        }
        break;
    case 0x17:
        if (o->f658 > 12.0f) {
            o->f14->f3C(o, 0x18, 0, 0, 1);
        }
        break;
    case 0x18: {
        if ((o->f648 & 2) && o->f2EF0->f54 == 0x46) {
            func_00524030(o, 0x47, 0, 0, 4.0f);
        }
        func_0051C2E8(o, 0, 1.0f);
        if (func_00515B70(o, &o->fA0, &o->fB0, 0) == 0) {
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f388 = 0x19;
            break;
        }
        if ((o->f2E08 > 0.5f && func_00490330(func_004913B8(0x40, o->f2F10), 7, 0, o->f2F00) != 0 && func_00454410(o->f17A0, o->fB0.f[2]) > 2.3561945f) || (o->f2F00->f1A4 & func_004913B8(8, o->f2F10))) {
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f2663 = 1;
            o->f388 = 0x8;
            break;
        }
        if (func_00490330(func_004913B8(0x40, o->f2F10), 0xE, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x1B, 1, 0, 1);
            break;
        }
        if (o->f2E08 > 0.5f && func_00454410(o->f17A0, func_00454328(o->fB0.f[2], 1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = o->fA0.q;
            add_polar(q, func_00454328(o->fB0.f[2], 1.5707964f), 0.3f);
            if (func_00515B70(o, q, &o->fB0, 0) != 0) {
                o->f14->f3C(o, 0x19, 1, 0, 1);
            }
        } else if (o->f2E08 > 0.5f && func_00454410(o->f17A0, func_00454328(o->fB0.f[2], -1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = o->fA0.q;
            add_polar(q, func_00454328(o->fB0.f[2], -1.5707964f), 0.3f);
            if (func_00515B70(o, q, &o->fB0, 0) != 0) {
                o->f14->f3C(o, 0x1A, 1, 0, 1);
            }
        }
        break;
    }
    case 0x19:
    case 0x1A: {
        f32 side = 1.5707964f;
        vu0_q p;
        vu0_q *q = &p;

        p = o->fA0.q;
        if (o->f25CC == 0x1A) {
            side = -1.5707964f;
        }
        add_polar(q, func_00454328(o->fB0.f[2], side), 0.3f);
        func_0051C2E8(o, 0, 1.0f);
        if ((o->f2E08 < 0.5f || func_00454410(o->f17A0, func_00454328(o->fB0.f[2], side)) > 0.7853982f || func_00515B70(o, q, &o->fB0, 0) == 0)
            && (o->f648 & 2)) {
            o->f14->f3C(o, 0x18, 1, 0, 1);
            break;
        }
        if (o->f2E08 > 0.5f && func_00490330(func_004913B8(0x40, o->f2F10), 7, 0, o->f2F00) != 0 && func_00454410(o->f17A0, o->fB0.f[2]) > 2.3561945f) {
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f2663 = 1;
            o->f388 = 0x21;
            break;
        }
        if (func_00490330(func_004913B8(0x40, o->f2F10), 7, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x1B, 1, 0, 1);
        }
        break;
    }
    case 0x78:
        if (o->f266D != 0 && o->f370 >= 0xFB) {
            func_00513880(o, 50.0f);
            o->f14->f3C(o, 0x76, 0, 0, 0);
            func_0051AA80(o, 1);
        }
        if (o->f438 == 0) {
            if (o->f2FE != 0) {
                o->f14->f3C(o, 6, 1, 0, 1);
            } else {
                o->f14->f3C(o, 0, 1, 0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if (o->f25D0 == 0 && (o->f370 >= 0xF || o->f2CC > 1.75f)) {
            func_00524030(o, 0x14, 0, 0, 13.0f);
            o->f25D0 = 1;
            if (o->f25CC == 0x2C) {
                o->f2DDC = 7;
            } else {
                o->f2DDC = 0;
            }
        }
        if (o->f2FE == 0) {
            s32 hard;
            vu0_q low;

            func_00513DE0(o);
            low = vu0_const_x(0xBE3851EC);
            o->f150.q = max_z(o->f150.q, low);
            o->f130.q = max_z(o->f130.q, low);
            if (o->f2E20 <= 0.0f) {
                o->f14->f3C(o, 0x39, 1, 0, 1);
                break;
            }
            hard = 1;
            if (o->f2EC != 0) {
                hard = 0;
            }
            if (o->f370 >= 0x4B) {
                if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                    func_00524030(o, 0x15, 4, 0, 5.0f);
                }
                if (hard) {
                    o->f3BA = 0x12;
                }
                func_00524CF8(o, 0xA, 4, 0, 1, 0.022f, 0.004f);
                break;
            }
            if (o->f25D0 == 1) {
                if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                    func_00524030(o, 0x15, 9, 0, -1.0f);
                }
                func_00525DE8(o, &o->f1A0, &o->f1A0, 0.0f);
                o->f1A0 = func_004FF0F0(o->f1A0, 0.14000002f);
                o->f3BA = 6;
                if (o->f25D8 == 0x2C) {
                    o->f3BA = 0x8;
                }
                if (hard && o->f370 >= 0x2B) {
                    o->f3BA = 0xF;
                }
                func_00524CF8(o, 0xA, 2, 0, 1, 0.019f, 0.002f);
                break;
            }
            if (o->f2E08 > 0.5f && o->f3BA == 0) {
                o->f14->f3C(o, 2, 1, 0, 1);
                func_00524CF8(o, 7, 2, 0, 1, 0.016f, 0.002f);
                break;
            }
            if (o->f1B4 > 0.060000002f) {
                if (o->f14->f3C(o, 3, 0, 0, 1) != 0) {
                    func_00524030(o, 0xA, 0, 0, 10.0f);
                    o->f1A0 = func_004FF0F0(o->f1A0, 0.15400001f);
                }
                break;
            }
            o->f14->f3C(o, 0, 1, 0, 1);
            func_00524CF8(o, 5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if (o->f2E20 <= 0.0f) {
            break;
        }
        if ((o->f2F00->f1A0 & func_004913B8(0x40, o->f2F10)) && o->f2E2C == 0 && o->f3BA == 0 && o->f2CC > 0.6f) {
            o->f14->f3C(o, 8, 1, 0, 1);
            break;
        }
        if (o->f3C0 >= 0x12) {
            if (func_005228E0(o, o->f3BC != 0 ? 1 : 5, 0) != 0) {
                break;
            }
            if (o->f266D != 0) {
                s32 i;
                for (i = 0; i < 10; i++) {
                    vu0_q dir;
                    vu0_q out;
                    f32 a;
                    func_001633C8(o->f31CD);
                    if (i < 4) {
                        a = i * 1.5707964f;
                    } else {
                        a = func_00472F70();
                    }
                    turn_about(&dir, o->f20, o->f40, a);
                    dir = resized(dir, 0.3f);
                    out = resized(dir, 0.75f);
                    out = vu0_add_xyz(out, o->fF0);
                    if (func_004416B0(&o->fF0, &out, 2, 0, 0) == 0) {
                        o->f2FCB = 1;
                        dir = vu0_scale_xyz(dir, vu0_const_x(0xBF800000));
                        o->f1E60 = dir;
                        break;
                    }
                }
            }
        }
        if (o->f1DC8 != 0) {
            o->f14->f3C(o, 0x17, 1, 0, 1);
            break;
        }
        if (o->f4AC != 0) {
            o->f14->f3C(o, 0x27, 1, 0, 1);
        }
        break;
    case 0x76:
    case 0x7E:
        if (o->f370 >= 0x65) {
            o->f2E20 = 0.0f;
            func_0051AA80(o, 1);
            return;
        }
        break;
    case 0x8F:
        if (o->f2CC < 3.0f) {
            o->f14->f3C(o, 8, 1, 0, 1);
        }
        break;
    case 0x8:
        if (o->f370 >= 0x1A && o->f3FC == 0 && !(o->f2F00->f1A0 & func_004913B8(0x40, o->f2F10)) && !(o->f2F00->f1C0 & func_004913B8(0x40, o->f2F10))) {
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        if (o->f1DC8 != 0) {
            o->f14->f3C(o, 0x17, 1, 0, 1);
            break;
        }
        if (o->f2FE != 0) {
            if (o->f2CC < 0.4f) {
            } else {
                break;
            }
        }
        if (o->f370 < 0x8) {
            o->f3BC = 0xA - o->f370;
        }
        func_0051C2E8(o, 0, 1.0f);
        if (o->f25D8 == 0x10 && o->f370 < 3) {
            if (o->f14->f3C(o, 3, 0, 0, 1) != 0) {
                func_00524030(o, 9, 0, 0, -1.0f);
                o->f3BA = 0x1C;
            }
            break;
        }
        if (D_003D3898.fC * o->f2FC0 < o->f1780 && func_00454410(o->f17A0, o->fB0.f[2]) < 1.5707964f) {
            if (o->f432 != 0 || o->f2661 != 0) {
                o->f14->f3C(o, 2, 1, 0, 1);
                break;
            }
            o->f14->f3C(o, 2, 0, 0, 1);
            if (o->f25CC == 2) {
                o->f25D0 = 1;
                func_00524030(o, 7, 2, 0, 7.0f);
                o->f1C8E = 1;
            }
            func_00524CF8(o, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (D_003D3898.fC * o->f2FC0 < o->f1780) {
            if (o->f432 != 0 || o->f2661 != 0) {
                o->f14->f3C(o, 2, 1, 0, 1);
                break;
            }
            o->f14->f3C(o, 2, 0, 0, 1);
            if (o->f25CC == 2) {
                o->f25D0 = 1;
                func_00524030(o, 7, D_00220C64, 0, 10.0f);
            }
            func_00524CF8(o, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (o->f2FE == 0) {
            if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                func_00524030(o, func_00513728(o, 0), 0, 0, -2.0f);
                func_00524CF8(o, 5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
            func_00524030(o, 0xE, 0x17, 0, 7.0f);
            func_00524CF8(o, 5, 2, 0, 1, 0.016f, 0.002f);
        }
        break;
    case 0x7:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1B:
    case 0x38:
    case 0x69:
    case 0x70:
    case 0x83: {
        s32 slam;
        s32 kind;

        if (o->f1D9E != 0) {
            s32 n = func_00522238(o);
            if (n > 0 && (o->f370 < n || o->f1D0C != 0) && o->f2F0 != 0 && (o->f25CC != 0xB || func_00490330(func_004913B8(0x40, o->f2F10), 6, 0, o->f2F00) != 0)) {
                s32 can = 1;
                if (o->f25CC == 0x1B || o->f1D0C != 0) {
                    can = func_00490330(func_004913B8(0x40, o->f2F10), 6, 0, o->f2F00) == 0 ? 0 : can;
                }
                if (D_00171DB8.fA8[o->f2F10] == 2) {
                    can = o->f5F7 == 3 ? 0 : can;
                }
                if (o->f25CC == 0xB) {
                    can = o->f1D0C == 0 ? 0 : can;
                }
                if (can && func_00490330(0x1F000, 4, 0, o->f2F00) != 0) {
                    func_004913B8(8, o->f2F10);
                }
            }
        }
        if (o->f25CC == 0x1B && o->f370 >= 0x12 && o->f218 > 0.7f) {
            o->f2663 = 0;
            o->f2664 = 0;
        }
        if (o->f370 < 6) {
            func_00490330(func_004913B8(8, o->f2F10), 2, 0, o->f2F00);
        }
        if (o->f4AC != 0) {
            o->f14->f3C(o, 0x27, 1, 0, 1);
            break;
        }
        if (o->f1D8A < o->f370 && o->f1D0C == 0) {
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        if (stalled(o)) {
            func_00520E90(o, 0x19);
            o->f14->f3C(o, 0x79, 1, 0, 1);
            break;
        }
        slam = 0;
        if (o->f25CC == 0xE && o->f658 < 30.0f) {
            slam = 1;
        }
        if (o->f370 <= o->f1D1C) {
            break;
        }
        if (o->f370 == o->f1D1C + 1) {
            if (o->f1D0D != 0) {
                f32 span = o->f1CA0 - o->f370;
                if (span > 0.0f) {
                    func_005146F8(o, o->f1CA8, span, o->f1D84, -1.0f);
                }
            } else if (o->f25CC != 0xE) {
                s32 n;
                func_00526138(o, &o->fA0, &o->f130, &n, o->f1D90);
                func_005146F8(o, o->f1D38, n, o->f1D84, -1.0f);
                o->f640 = (o->f640 < 1.5f ? o->f640 : 1.5f);
            }
            break;
        }
        if (o->f1D0D != 0 && o->f370 >= o->f1CA0 && o->f370 < o->f1CA4) {
            f32 span = o->f1CB0 - o->f1CA0;
            if (span > 0.0f) {
                func_005146F8(o, o->f1D38, span, o->f1D84, -1.0f);
            }
            break;
        }
        if (o->f2E8 == 1) {
            func_00520E68(o, 0xC, 0);
            func_005153A0(o, 3, 0x18, 1);
        }
        if (o->f1D0C != 0) {
            o->f1D0C = o->f1D0C + o->f25C4;
        } else if (o->f2FE == 0 && o->f1D0E != 0 && !slam) {
            func_00513DE0(o);
            o->f1D0C = 1;
            o->f2E41 = 0;
            if (o->f2E08 < 0.2f) {
                o->f1784 = (o->f1784 < 0.050000004f ? o->f1784 : 0.050000004f);
            }
            func_00524CF8(o, 5, 2, 0, 1, 0.016f, 0.002f);
            {
                s32 frame = (s32)o->f1D40 + 2;
                if (o->f658 < o->f1D3C - 1.5f) {
                    func_00524030(o, moby->f54, frame, 0, 6.0f);
                }
            }
        }
        if (o->f1D0C != 0) {
            o->f640 = 1.0f;
        } else {
            if (o->f1D0E != 0) {
                if (moby->f44 < o->f1D40) {
                    if (o->f25CC == 0xE && o->f658 < 37.0f) {
                        func_00476080(&o->f640, 1.0f, 0.21600002f);
                    } else {
                        o->f1D1E = func_005244B8(o, 60.0f, o->f1D90, -1.0f);
                        func_005146F8(o, o->f1D3C, o->f1D1E, o->f1D84, 0.28800002f);
                    }
                    if (!slam) {
                        s32 frame = (s32)o->f1D40 + 2;
                        if (o->f640 > 1.8f) {
                            func_00524030(o, moby->f54, frame, 0, o->f1D1E + 3);
                        }
                    }
                    o->f640 = ((o->f640 > 0.2f ? o->f640 : 0.2f) < 2.7f ? (o->f640 > 0.2f ? o->f640 : 0.2f) : 2.7f);
                }
                if (o->f25CC == 9 && o->f1D3C - o->f658 > 6.0f && (moby->f54 == 0xC ? 1 : moby->f54 == 0xD)
                    && o->f1780 < times(times(D_003D3898.f18, 0.020000001f), 0.1f) * o->f2FC0 && o->f1B4 < 0.050000004f) {
                    f32 rate = 7.0f / o->f640;
                    func_00524030(o, 0xE, ((s32)o->f658 + 4) / 2, 0, (rate < 8.0f ? rate : 8.0f));
                    o->f25CC = 7;
                }
                if ((s32)o->f658 == (s32)o->f1D3C) {
                    if (o->f2CC > 1.25f) {
                        o->f14->f3C(o, 6, 1, 0, 1);
                    } else {
                        o->f2EF0->f48 = 0;
                        o->f640 = 0.0f;
                    }
                }
            }
        }
        if (o->f1D0C != 0) {
            if (o->f25CC == 0xA) {
                if (o->f14->f3C(o, 3, 0, 0, 1) != 0) {
                    func_00524030(o, 9, 0, 0, -2.0f);
                    o->f1A0 = vu0_scale_xyz(o->f1A0, vu0_const_x(0x3F4CCCCD));
                }
                break;
            }
            if (o->f438 == 0 && o->f3BA == 0 && func_00490330(func_004913B8(0x40, o->f2F10), 7, 0, o->f2F00) != 0 && o->f2FE < 3) {
                if ((o->f5F4 != 0 || ((kind = o->f1AE0) == 1 && func_00490330(0x28, 2, 0, o->f2F00) != 0 && func_005167E8(o) != kind && func_005167E8(o) != 0xF)) && o->f25CC != 0x10 && o->f2E08 > 0.9f && func_00522270(o) != 2 && (D_00171DB8.fA8[o->f2F10] != 2 || o->f5F7 != 3)) {
                    o->f14->f3C(o, 0xB, 1, 0, 1);
                } else if (D_003D3898.fC * o->f2FC0 < o->f1780 && func_00454410(o->f17A0, o->fB0.f[2]) < 1.0471976f
                           && times(times(D_003D3898.f18 * o->f2FC0, 0.020000001f), 0.85f) < o->f1B4) {
                    o->f14->f3C(o, 9, 1, 0, 1);
                } else {
                    o->f14->f3C(o, 7, 1, 0, 1);
                }
                break;
            }
        }
        if (o->f1D0C >= 2 && o->f25CC != 0xA) {
            func_00523310(o);
        } else if (o->f1D0E != 0 && o->f370 >= o->f1D9A && o->f2CC > o->f1D80) {
            o->f14->f3C(o, 6, 1, 0, 1);
        }
        if (o->f25CC == 0x10 && o->f370 >= 0x33 && o->f2CC > 1.5f) {
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        if ((o->f25CC == 0xA || o->f25CC == 0x10) && o->f370 >= 0x16 && o->f2FA != 0) {
            o->f1D96 = 0x11;
        }
        {
            s32 wait = o->f25CC == 0x10 ? 7 : 0x11;
            s32 n;
            if (o->f25CC == 0xE && o->f2CC > 4.0f) {
                if (o->f1D0E == 0 && o->f640 < 1.3f) {
                    func_00476080(&o->f640, 1.3f, 0.120000005f);
                }
                wait = 0xE;
                o->f1D96 = 0xE;
            }
            n = o->f370 - 4;
            n = n < 2 ? 2 : n;
            n = n > 0x19 ? 0x19 : n;
            if (o->f1D0C == 0 && o->f1D0F == 0) {
                if (func_00490330(func_004913B8(0x40, o->f2F10), n, 0, o->f2F00) != 0 || o->f25CC == 0xE || o->f25CC == 0xF || o->f25CC == 0xD) {
                if (o->f25CC != 0xE && (o->f438 == 0 || (o->f2CC < 0.4f) == 0) && o->f1D9F != 0
                    && o->f370 >= 0x9 && (o->f1D0E == 0 || (o->f2CC > 0.7f && fabs_asm(func_00525D80(o, &o->f130)) < 0.11600001f))) {
                    o->f14->f3C(o, 0xE, 1, 0, 1);
                } else if (o->f2E2C == 0 && (o->f2F00->f1A0 & func_004913B8(0x40, o->f2F10)) && wait < o->f370 && o->f1D96 < o->f370) {
                    f32 h = 0.6f;
                    if (o->f25CC == 9 || o->f25CC == 7) {
                        h = 1.0f;
                    }
                    if (o->f25CC == 0xE) {
                        h = 1.5f;
                    }
                    if (h < o->f2CC) {
                        o->f14->f3C(o, 8, 1, 0, 1);
                    }
                }
                }
            }
        }
        if (o->f1DC8 != 0 && o->f25CC != 0xB) {
            o->f14->f3C(o, 0x17, 1, 0, 1);
        }
        break;
    }
    case 0x90:
        if (o->f370 >= 0x22) {
            if (o->f2E20 <= 0.0f) {
                o->f14->f3C(o, 0x39, 1, 0, 1);
            } else {
                o->f14->f3C(o, 0, 1, 0, 1);
            }
        }
        break;
    case 0x16:
        if (o->f658 > 16.0f && o->f2FE != 0 && o->f2CC > 1.0f) {
            if (o->f25D8 == 0x8F) {
                if (o->f2E20 <= 0.0f) {
                    o->f14->f3C(o, 0x76, 1, 0, 1);
                    break;
                }
                o->f14->f3C(o, 0x8F, 0, 0, 1);
                func_00524030(o, 0x6F, 0, 0, 9.0f);
                break;
            }
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        if (o->f370 >= 0x17) {
            if (o->f2E20 <= 0.0f) {
                if (o->f435 != 0) {
                    o->f14->f3C(o, 0x7B, 1, 0, 1);
                } else if (o->f25D8 == 0x8F) {
                    o->f14->f3C(o, 0x76, 1, 0, 1);
                } else {
                    o->f14->f3C(o, 0x39, 1, 0, 1);
                }
                break;
            }
            if (o->f2ED0 != 0) {
                o->f14->f3C(o, 0x1D, 1, 0, 1);
                break;
            }
            if (o->f25D8 == 0x8F) {
                o->f14->f3C(o, 0x8F, 1, 0, 1);
                break;
            }
            func_0051E7E8(o, 0.2f);
            o->f14->f3C(o, 0, 0, 0, 1);
        }
        break;
    case 0x8E:
        if (o->f648 & 2) {
            func_00524030(o, 0x36, 0, 0, 2.0f);
        }
        if (o->f370 >= 0x33 || (o->f266D == 0 && o->f370 >= 0x22)) {
            func_0051AA80(o, 0);
        }
        break;
    case 0x1:
    case 0x1D: {
        s32 now;

        if (o->f2FE >= 4 && o->f2CC > 0.4f) {
            if (o->f25D8 != 8 || o->f370 >= 0xC) {
                o->f14->f3C(o, 6, 1, 0, 1);
            }
            break;
        }
        if (o->f2ECE != 0) {
            if (o->f658 > 34.0f || o->f22F0[0].f28 != 1) {
                o->f2ECE = 0;
            }
            if (func_0051C2B0(o, 32.0f) != 0) {
                func_00521CD8(o);
            }
            break;
        }
        now = moby->f54;
        if (now != func_00513728(o, 0) && (o->f648 & 2) && !firing(o)) {
            o->f265A = 0;
            func_00524030(o, func_00513728(o, 0), 0, 0, -2.0f);
        }
        if (o->f2658 == 0 || o->f2662 != 0) {
            if (o->f2ECD == 0) {
                func_004913B8(8, o->f2F10);
            }
            if (!(o->f2F00->f1A0 & func_004913B8(8, o->f2F10)) && o->f2EF0->f54 != 0 && o->f2EF0->f54 != 6) {
                o->f2ECD = 0;
            }
        }
        if (!(o->f2F00->f1A0 & func_004913B8(4, o->f2F10)) || (o->f266D != 0 && func_00497A90(o->f14->f4C(o)) != 0)) {
            s32 want;
            s32 frames;

            func_004913B8(8, o->f2F10);
            if (D_00171DB8.fA8[o->f2F10] != 0) {
                o->f2F9C = 0x11;
            }
            o->f14->f3C(o, 0, 0, 0, 1);
            want = func_00513728(o, 1);
            if (o->f22F0[0].f28 == 1) {
                want = o->f22F0[0].f1A == 0 ? want : 0x2D;
            }
            frames = o->f2EF0->f54 == 0x2D ? 0xA : 7;
            if (o->f2EF0->f54 != want) {
                if (want == 0x2D) {
                    o->f14->f3C(o, 0x15, 1, 0, 1);
                    func_00524030(o, 0x2D, 1, 0, frames);
                } else {
                    func_00524030(o, want, 0, 0, frames);
                }
            }
            D_003D74B8[0] = 0;
        }
        break;
    }
    case 0x1F:
        if (o->f22F0[0].f0 != NULL && o->f64C == 0 && o->f658 > 20.0f) {
            o->f14->f3C(o, 0, 0, 0, 1);
        }
        break;
    case 0x22:
        if (o->f658 > 19.0f && func_00490330(func_004913B8(0x40, o->f2F10), 0x9, 0, o->f2F00) != 0) {
            func_004913B8(8, o->f2F10);
            o->f14->f3C(o, 7, 1, 0, 1);
            break;
        }
        if (o->f658 >= 21.0f) {
            o->f14->f3C(o, 0, 0, 0, 1);
        }
        break;
    }
end:
    if (state != o->f25D4) {
        func_00514048(o);
    }
    if (sub != o->f25D0) {
        o->f378 = 0;
    }
    if (anim != moby->f54) {
        o->f37C = 0;
    }
}
