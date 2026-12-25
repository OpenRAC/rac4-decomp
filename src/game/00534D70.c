/* cflags: -mvu0-use-vf0-vf6 -ffast-math @divpad -Wa,-mips4 */
#include "common.h"
#include "vu0.h"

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

/* vu0_ones, written here: the vector lives on the stack in the disc, behind three addresses that gcse saves with it. gcse
 * numbers them by a hash of the asm's text, file and line, and vu0.h's own line comes in front of the three. The spaces and
 * the line (62 to 98) keep the place. */
static __inline__ vu0_q ones_here(void) {
    vu0_q v;
    __asm__("vmaxw     %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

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

extern TypeI D_0021EDD4;
extern s32 D_0021EDD8, D_0021DE10, D_002212E4, D_0021EE28, D_0021EE2C, D_0021F198, D_0021F19C, D_0021F1A4, D_0021DDB4;
extern s32 D_00354694[];
extern u8 D_0021DE3C;
extern f32 D_0022135C;
extern TypeJ D_0021DDF4, D_0021DDF8;
extern TypeE *D_0021DFF0;
extern char D_00220D48[], D_00220D58[], D_003392F8[][0x80];
extern s32 D_00220BC0[2];
extern s32 D_00220BC4;
extern u8 D_0047EBC0[], D_0047EC08[];
extern TypeA D_003D7D88[];
extern Type6 D_003D3A28[];
extern TypeB D_003D3858;
extern TypeC D_00171D38;
extern TypeF D_00339290;
extern TypeG D_001711A8;
extern Type1 *D_003367B8[];
extern Type2 *D_00239758[];
extern s8 D_003D7478[];

s32 func_0011D920(char *, const char *, ...);
void func_001633C0(s32);
s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);
s32 func_004420A0(vu0_q *, f32, s32, s32);
void func_004494E8(s32, s32);
s32 func_004534D0(void *);
s32 func_00453508(s16 *);
f32 func_00453B10(f32, f32);
f32 func_00453B58(f32, f32);
f32 func_00453BF8(f32, f32);
void func_00457D08(void *, vu0_q *, f32, f32);
void func_0045D950(s32, s32, s32);
char *func_0045E038(s32);
Type7 *func_0046B4E0(void *);
void *func_0046D428(s32, s32, s32);
s32 func_00472590(s32, s32);
f32 func_00472690(void);
void func_00473868(void *, s32, s32, f32);
f32 func_00473D78(vu0_q, vu0_q, s32, f32);
f32 func_00474E20(vu0_q, vu0_q, s32, f32, f32);
f32 func_004757A0(f32 *, f32, f32);
Type2 *func_00476690(void *);
s32 func_00478FF8(void *, f32);
s32 func_0047EC78(s32);
s32 func_0048F808(TypePad *);
s32 func_0048F878(s32, s32, void *, TypePad *);
s32 func_004908D0(s32, s32);
s32 func_00495518(s32, vu0_q *, s32 *, f32 *, f32, s32);
s32 func_00495FB8(s32, void *, void *, void *, void *, s32, f32, f32, f32);
s32 func_00496B88(s32);
void func_00496BB0(s32, s32);
s32 func_00496C10(s32);
void func_00496C90(s32, char *);
void func_00496CF0(s32, char *, s32);
void func_00496DB0(s32, s32, void *, void *, s32, s32);
void func_00496DD8(s32, char *);
void func_00496DF8(s32, char *);
void func_00496E18(s32);
s32 func_00496E38(s32);
s32 func_00496E58(s32);
void func_00497980(s32);
void func_004A52C0(s32, f32);
vu0_q func_004FE080(vu0_q, f32);
Type1 *func_00510BE8(s32);
s32 func_00512650(void *, s32);
void func_005127A8(void *, f32);
void func_00512D08(void *);
void func_00512D50(void *, s32, s32, s32, s32);
void func_00512F70(void *);
void func_00513628(void *, f32, f32, f32, f32);
void func_005142D0(void *, s32, s32, s32);
s32 func_005148B0(void *, f32 *, f32, f32);
s32 func_00514AA0(void *, void *, void *, s32);
s32 func_00515410(void *, vu0_q, s32 *, void *, s32 *, s32 *, s32 *, s32, s32, s32);
s32 func_00515718(void *);
void func_005168E0(void *);
s32 func_005185D0(void *, s32);
void func_00519958(void *, s32);
void func_0051A110(void *);
void func_0051A790(void *);
s32 func_0051AE28(void *, f32);
s32 func_0051B130(void *, f32);
void func_0051B168(void *, s32, f32);
void func_0051D668(void *, f32);
s32 func_0051FCA8(void *, s32, s32);
void func_0051FCD0(void *, s32);
void func_0051FDC0(void *, void *, void *, s32, s32, s32, s32, s32);
void func_00520B18(void *);
s32 func_00521078(void *);
s32 func_005210B0(void *);
s32 func_00521720(void *, s32, s32);
void func_00521818(void *);
s32 func_00521EB0(void *, s32 *);
void func_00522118(void *);
s32 func_00522380(void *);
s32 func_00522438(void *);
s32 func_005225D0(void *);
void func_00522700(void *);
void func_00522BF8(void *, s32);
void func_00522C70(void *);
void func_00522E38(void *, s32, s32, s32, f32);
void func_00523210(void *, s32, s32);
f32 func_005232C0(void *, f32, f32, f32);
void func_00523B00(void *, s32, s32, s32, s32, f32, f32);
f32 func_00524B88(void *, void *);
void func_00524BF0(void *, void *, void *, f32);
void func_00524F40(void *, void *, void *, s32 *, f32);
void func_00525CB0(void *);
void func_00534A18(void *);
void func_00534C40(void *);
s32 func_0053B578(void *);
s32 func_0053C3D8(void *);
s32 func_0053C800(void *);
TypeD *func_00548D28(s32, s32);

TypeH D_00220D40 = { D_003392F8 };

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
    if (vec_z(pos) < D_0022135C && o->f2CC > 2.0f && o->f266E == 0 && o->f25CC != 0x76 && o->f25CC != 0x99 && o->f25CC != 0x7E && o->f25CC != 0x7A) {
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
    if (moved < len_xyz(o->f130.q) * 0.75f || func_005148B0(o, NULL, 1.0f, 1.25f) != 0) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 stalled(Type1 *o) {
    s64 r = 0;
    if (o->f1D0C == 0 && (o->f25CC == 0xA || o->f25CC == 0x10) && o->f218 < 0.9f && o->f226 != 0 && len_xyz(o->f130.q) > 0.116666675f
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
    return func_00495518(path, p, idx, t, step, wrap) != 0;
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_00534D70(Type1 *o) __attribute__((register_precision(s2, 128)));

/* The hero's per-frame state machine: checks each state's way out and changes to the next one. */
void func_00534D70(Type1 *o) {
    Type2 *moby;
    s32 state;
    s32 sub;
    s32 anim;

    moby = o->f2EF0;
    state = o->f25D4;
    sub = o->f25D0;
    anim = moby->f54;
    if (func_005185D0(o, 1) != 0) {
        goto end;
    }
    func_00522700(o);
    if (o->f2E20 <= 0.0f) {
        if (o->f266D != 0 || !riding(o) || o->f2F28->f4->f44 <= 0.0f) {
            if (o->f25CC < 3 || o->f25CC == 0x7D || o->f25CC == 0x37 || o->f25CC == 0x1D || o->f25CC == 7 || o->f25CC == 0xB || o->f25CC == 0x11 || o->f25CC == 0x12 || o->f25CC == 0x17 || o->f25CC == 0x18 || o->f25CC == 0x13 || o->f25CC == 0x91 || o->f25CC == 0x95 || o->f25CC == 0x96 || o->f25CC == 0x97 || o->f25CC == 0x2B) {
                o->f14->f3C(o, 0x39, 1, 0, 1);
                goto end;
            }
        }
    }
    if (func_0053B578(o) != 0) {
        goto end;
    }
    if (D_0021EDD4.f0 != 1) {
        if (func_0053C3D8(o) != 0) {
            goto end;
        }
        if (func_0053C800(o) != 0) {
            goto end;
        }
    }
    if ((o->f2F00->f1A4 & func_004908D0(0x10, 0)) || (o->f2F00->f1C4 & func_004908D0(0x10, 0))) {
        if (o->f22F0[0].f1C != 2 && D_003D7D88[o->f2F10].f0 == 0 && D_002212E4 >= 8 && !strafing(o) && o->f25D4 != 0x14 && o->f266C == 0
            && (o->f2664 == 0 || o->f38A != 0) && (o->f2666 == 0 || o->f38A != 0)) {
            o->f2ED8 = 0x168;
        }
    }
    if (below_floor(o, o->fA0.q)) {
        if (D_0021DE10 % 20 == 5) {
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
            func_00534C40(o);
        }
        loose = 1;
        o->f5F6 = 0;
        if (o->f22F0[3].f24 == 2) {
            if (o->f22F0[3].f0 != NULL && (o->f22F0[3].f0->f55 & 2) && o->f22F0[3].f0->f54 != 1) {
                func_00473868(o->f22F0[3].f0, 1, 7, 0.0f);
            }
            if (o->f22F0[3].f4 != NULL && (o->f22F0[3].f4->f55 & 2) && o->f22F0[3].f4->f54 != 1) {
                func_00473868(o->f22F0[3].f4, 1, 7, 0.0f);
            }
        }
        if (o->f22F0[0].f28 == 5) {
            loose = 0;
        }
        now = moby->f54;
        if (now == func_00512650(o, 0) && loose) {
            s32 pick;
            if (func_00521EB0(o, &pick) != 0) {
                Type5 *row;
                o->f3CA = 0x78;
                o->f2DD0 = pick;
                row = &o->f2D78[pick];
                row->fC = row->f8 * 60.0f;
                func_00522E38(o, row->f0, 0, 0, 12.0f);
            }
        } else if (o->f648 & 2) {
            if (!firing(o)) {
                o->f265A = 0;
                if (o->f2EF0->f54 == o->f2DD4) {
                    if (o->f22F0[0].f28 == 3) {
                        func_00522E38(o, 0x3E, 0, 0, -2.0f);
                        func_00473868(o->f22F0[0].f0, 4, -2, 0.0f);
                    } else {
                        func_00522E38(o, func_00512650(o, 0), 0, 0, -2.0f);
                    }
                } else {
                    func_00522E38(o, func_00512650(o, 0), 0, 0, -2.0f);
                }
            }
        }
        if (o->f370 >= 0xB) {
            Type2 *item = o->f22F0[3].f4;
            if (item != NULL && item->f54 == 1 && func_004534D0(&o->f265C) != 0 && o->fA78 < 0.55850536f && o->fA74 < 0.34906584f && o->f22F0[3].f24 == 2) {
                o->f265C = func_00472590(0x6E, 0x10E);
                func_00522C70(o);
            }
        }
        if (o->f265A != 0 && o->f64C == 0 && o->f2658 != 0 && o->f2660 == 0) {
            s32 item = -1;
            if (o->f22F0[0].f24 == 2) {
                item = o->f22F0[0].f28;
            }
            if (item != o->f2DD8) {
                func_005168E0(o);
            } else {
                s16 a = func_00548D28(item, 0)->f30;
                if (o->f2EF0->f54 != a) {
                    o->f2DD4 = a;
                    func_00522E38(o, a, 0, 0, -4.0f);
                }
            }
        }
        func_0051B168(o, 0, 1.0f);
        if (o->f438 != 0 && o->f2FC == 0) {
            o->f14->f3C(o, 0x78, 1, 0, 1);
            break;
        }
        if (o->f2FE >= 5 && o->f2CC > 0.4f) {
            if (o->f25D8 != 8 || o->f370 >= 0xF) {
                o->f14->f3C(o, 6, 1, 0, 1);
            }
            break;
        }
        if (o->f3BA != 0) {
            break;
        }
        if (D_0021EDD4.f0 == 1) {
            s32 mask = D_00171D38.fA8[o->f2F10] != 0 ? 1 : 4;
            if ((func_0048F808(o->f2F00) & mask) && o->f25CC != 1 && o->f25CC != 0x1D) {
                if (func_0048F808(o->f2F00) & 0x20) {
                    if (o->f2EE0 == 0) {
                        func_00534A18(o);
                    }
                    o->f2EE0 = 5;
                    if (o->f266D != 0) {
                        func_00496BB0(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x95, 1, 0, 1);
                    break;
                }
                if (func_0048F808(o->f2F00) & 0x10) {
                    if (o->f2EE0 == 0) {
                        func_00534A18(o);
                    }
                    o->f2EE0 = 5;
                    if (o->f266D != 0) {
                        func_00496BB0(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x96, 1, 0, 1);
                    break;
                }
                if (func_0048F808(o->f2F00) & 0x40) {
                    if (o->f2EE0 == 0) {
                        func_00534A18(o);
                    }
                    o->f2EE0 = 5;
                    if (o->f266D != 0) {
                        func_00496BB0(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        {
            s32 ok = 1;
            if (o->f25D8 == 1 || o->f25D8 == 0x1D) {
                if (o->f370 <= 4) {
                    ok = 0;
                }
            }
            if (ok && o->f2F8 != 1) {
                if (func_00521720(o, o->f3BC != 0 ? 1 : 7, 0) != 0) {
                    break;
                }
            }
        }
        if (o->f2F8 == 1 && D_0021EE2C == 0 && func_0048F878(func_004908D0(0x40, o->f2F10), 7, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x70, 1, 0, 1);
            break;
        }
        func_004908D0(8, o->f2F10);
        if (o->f4AC != 0) {
            o->f14->f3C(o, 0x27, 1, 0, 1);
            break;
        }
        go = 1;
        if ((o->f25D8 == 1 || o->f25D8 == 0x1D) && o->f370 < 0x18 && o->f2F8 != 1) {
            func_0051B168(o, 0, 1.0f);
            if (func_00453BF8(o->f17A0, o->f2CE8) > 1.2217305f && dist_xyz(&o->fA0.q, &o->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051AE28(o, 0.17453292f);
        if (go && (turned != 0 || o->f2E08 > 0.22f)) {
            u8 side = o->f43B;
            func_00512D50(o, side, 0, 0, 0x1E);
            func_00512D50(o, side, 1, 0, 0x1E);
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
        if (o->f2FE >= 5 && o->f2CC > 0.4f) {
            if (o->f25D8 != 8 || o->f370 >= 0xF) {
                o->f14->f3C(o, 6, 1, 0, 1);
            }
            break;
        }
        go = 1;
        if ((o->f25D8 == 1 || o->f25D8 == 0x1D) && o->f370 < 0x18 && o->f2F8 != 1) {
            func_0051B168(o, 0, 1.0f);
            if (func_00453BF8(o->f17A0, o->f2CE8) > 1.2217305f && dist_xyz(&o->fA0.q, &o->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051AE28(o, 0.17453292f);
        if (go && (turned != 0 || o->f2E08 > 0.22f)) {
            u8 side = o->f43B;
            func_00512D50(o, side, 0, 0, 0x1E);
            func_00512D50(o, side, 1, 0, 0x1E);
            o->f14->f3C(o, 2, 1, 0, 1);
            break;
        }
        {
            s32 mask = D_00171D38.fA8[o->f2F10] == 0 ? 4 : 1;
            if ((func_0048F808(o->f2F00) & mask) && o->f25CC != 1 && o->f25CC != 0x1D) {
                if (func_0048F808(o->f2F00) & 0x20) {
                    o->f2EE0 = 5;
                    if (o->f266D != 0) {
                        func_00496BB0(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x95, 1, 0, 1);
                    break;
                }
                if (func_0048F808(o->f2F00) & 0x10) {
                    o->f2EE0 = 5;
                    if (o->f266D != 0) {
                        func_00496BB0(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x96, 1, 0, 1);
                    break;
                }
                if (func_0048F808(o->f2F00) & 0x40) {
                    o->f2EE0 = 5;
                    if (o->f266D != 0) {
                        func_00496BB0(o->f14->f4C(o), 2);
                    }
                    o->f14->f3C(o, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        go = 1;
        if ((o->f25D8 == 1 || o->f25D8 == 0x1D) && o->f370 < 0x18 && o->f2F8 != 1) {
            func_0051B168(o, 0, 1.0f);
            if (func_00453BF8(o->f17A0, o->f2CE8) > 1.2217305f && dist_xyz(&o->fA0.q, &o->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051AE28(o, 0.17453292f);
        if (go && (turned != 0 || o->f2E08 > 0.22f)) {
            u8 side = o->f43B;
            func_00512D50(o, side, 0, 0, 0x1E);
            func_00512D50(o, side, 1, 0, 0x1E);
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
            s32 wait = 0x50;
            if (D_0021EDD4.f0 == 1) {
                wait = 1;
            }
            if (o->f3DC != 0) {
                o->f640 = 0.0f;
                o->f2667 = 1;
                func_00453508(&o->f3DC);
                return;
            }
            if (o->f370 > wait) {
                func_00519958(o, kind);
            }
            return;
        }
        if (func_004534D0(&o->f3F8) == 2) {
            func_00519958(o, kind);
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
        if (D_0021EDD4.f0 == 1 && (D_00354694[0] != 0 || o->f3B2 < 0 || D_0021DFF0->f24 < 0) && (u8)mine) {
            if (func_00496E38(o->f14->f4C(o)) != 0) {
                func_00496E18(o->f14->f4C(o));
            }
            return;
        }
        if (D_0021EDD4.f0 != 0 || D_0021EDD8 != 1) {
            if (o->f3B2 != 0) {
                if (D_0021EDD4.f0 == 1 && o->f266D != 0 && o->f3B2 % 60 == 0) {
                    func_00497980(0x1C);
                }
                func_00453508(&o->f3B2);
                if (D_0021EDD4.f0 == 1 && o->f266D != 0) {
                    s32 who;
                    s32 secs;
                    s32 cents;
                    f32 rate;
                    s32 lives;
                    s32 last;

                    who = o->f14->f4C(o);
                    D_00220D40.f0 = D_003392F8;
                    if (o->f3B2 == 0) {
                        func_00497980(0x1C);
                    }
                    if (func_00496B88(who) == 3 || func_00496B88(who) == 4) {
                        D_00220D40.f0 = &D_003392F8[who];
                    }
                    secs = o->f3B2 / 60;
                    rate = 60.0f;
                    cents = (s32)(o->f3B2 / rate * 100.0f) % 100;
                    func_0011D920(*D_00220D40.f0, D_00220D48, func_0045E038(0x25FB), secs, cents);
                    lives = func_0047EC78(who);
                    if (func_00496E38(who) != 0 && lives <= 0) {
                        func_00496E18(who);
                    }
                    if (func_00496E38(who) != 0) {
                        func_00496DF8(who, *D_00220D40.f0);
                        last = lives < 2;
                        func_00496DD8(who, last ? D_00220D58 : func_0045E038(0x25FA));
                        if (!last) {
                            func_0045D950(0x333D, 0x788, 2);
                        }
                    } else {
                        Type1 *p;
                        s32 shown = 0;
                        p = func_00510BE8(who);
                        if (p->f31E0 != NULL && p->f31E0->fBC == 0x2075) {
                            s32 (**cb)(Type2 *) = func_0046D428(0x2075, 0, 0x24);
                            if (cb != NULL && *cb != NULL && p->f2F14 != (*cb)(p->f31E0)) {
                                p->f31E0 = NULL;
                                if (lives > 0) {
                                    func_00496DF8(who, *D_00220D40.f0);
                                    func_00496DD8(who, lives < 2 ? D_00220D58 : func_0045E038(0x25FA));
                                    shown = 1;
                                    func_00496DB0(who, 0x10, D_0047EBC0, D_0047EC08, 3, 0);
                                }
                            }
                        }
                        if (!shown) {
                            func_00496C90(who, *D_00220D40.f0);
                        }
                    }
                    func_004A52C0(who, 2.0f);
                }
            } else if (D_0021EDD4.f0 == 1 && o->f266D != 0) {
                s32 who;
                who = o->f14->f4C(o);
                if (func_00496E38(who) != 0 && func_0047EC78(who) <= 0) {
                    func_00496E18(who);
                }
                if (func_00496E38(who) != 0) {
                    func_00496DF8(who, func_0045E038(0x12A5));
                } else {
                    Type1 *p = func_00510BE8(who);
                    if (p != NULL && p->f31E0 == NULL) {
                        func_00496C90(who, func_0045E038(0x12A5));
                    }
                }
            }
            if (is_mine(o) != 0) {
                s32 again = 0;
                s32 who = o->f14->f4C(o);
                s32 mode;
                if (func_00496C10(who) != 2) {
                    again = (o->f2F00->f1A4 >> 6) & 1;
                }
                mode = D_0021EDD4.f0;
                if (mode == 1) {
                    Type1 *p = func_00510BE8(who);
                    if (p != NULL && p->f31E0 != NULL) {
                        again = 1;
                    }
                }
                if (o->f3B2 == 0 && again) {
                    if (func_00496E38(who) != 0) {
                        if (func_00496E58(who) == 0) {
                            func_00496E18(who);
                        }
                    } else {
                        func_00525CB0(o);
                        func_0051A110(o);
                    }
                }
            }
        } else {
            if (o->f3B2 != 0) {
                func_00453508(&o->f3B2);
                if (D_0021DE10 != 0x1E || D_0021F198 != 4) {
                    func_00496CF0(o->f2F10, func_0045E038(0x25FB), o->f3B2);
                } else {
                    o->f3B2 = 0x64;
                    D_0021F19C = 2;
                }
                {
                    s32 i;
                    Type1 *other;
                    for (i = 0, other = D_003367B8[0]; i < 10; i++, other = D_003367B8[i]) {
                        if (other != NULL && other != o && other->f25CC == 0x99) {
                            D_0021F1A4 = D_0021F1A4 + 1;
                            func_004494E8(0x10, 0);
                            D_00339290.f18 = 1;
                            D_001711A8.f11 = 1;
                        }
                    }
                }
            } else {
                func_00525CB0(o);
                func_0051A110(o);
                o->f39C = 0x2F;
            }
        }
        return;
    }
    case 0x36:
        if (o->f3C4 == 0 && func_0048F878(func_004908D0(0x40, o->f2F10), 8, 0, o->f2F00) != 0 && o->f370 >= 0xB) {
            o->f14->f3C(o, 0x12, 1, 0, 1);
            break;
        }
        o->f2666 = 1;
        if (o->f2661 != 0 && o->f2E14 < 0.4f && o->f14->f3C(o, 0, 0, 0, 1) != 0) {
            func_00522E38(o, func_00512650(o, 0), 0, 0, 18.0f);
        }
        if (o->f2E08 > 0.2f && o->f370 >= 0xB) {
            o->f14->f3C(o, 0x35, 1, 0, 1);
        }
        break;
    case 0x35: {
        s32 a;
        vu0_q zero;

        if (o->f3C4 == 0 && func_0048F878(func_004908D0(0x40, o->f2F10), 8, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x12, 1, 0, 1);
            break;
        }
        if (o->f2661 != 0 && o->f2E14 < 0.7f) {
            o->f14->f3C(o, 0x72, 0, 0, 1);
            a = 0xB;
            if (o->f2EF0->f24->f74 == 0) {
                a = 6;
            }
            func_00522E38(o, a, 0, 0, 17.0f);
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
        if (o->f370 >= 0x33) {
            o->f14->f3C(o, 0x36, 0, 0, 1);
        }
        break;
    case 0x14: {
        Type6 *row;
        s32 early;

        if (o->f25CC == 0x14) {
            s32 n = func_005232C0(o, 60.0f, scaled(D_0021DDF8.f0, 130.0f, o->f25C4), -1.0f);
            s32 k = 0x1A;
            if (o->f2FE != 0 && n >= 0x10) {
                o->f640 = 0.01f;
            } else if (o->f1850 == 0.0f) {
                o->f640 = 0.33f;
            } else if (o->f1850 != 0.0f && o->f2FE != 0 && n != 0 && k - o->f658 > 1.0f) {
                func_00513628(o, k, n, 0.5f, -1.0f);
                if (o->f2CC < 0.7f) {
                    o->f640 = (o->f640 > 0.75f ? o->f640 : 0.75f);
                }
            } else if (o->f2FE == 0 && o->f658 < k) {
                o->f640 = 2.0f;
            } else {
                o->f640 = 1.0f;
            }
        }
        row = &D_003D3A28[o->f184C];
        early = ((s32)o->f658 - row->fC) * 2;
        if (o->f2F0 != 0 && row->f14 < o->f658 && o->f64C == 0 && func_0048F878(func_004908D0(0x40, o->f2F10), early, 0, o->f2F00) != 0) {
            func_004908D0(8, o->f2F10);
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
        Type6 *row = &D_003D3A28[o->f184C];
        s32 early = ((s32)o->f658 - row->fC) * 2;

        if (o->f25CC == 0x15) {
            early = 8;
        }
        if (o->f2F0 != 0 && o->f2ECE == 0 && row->f14 < o->f658 && o->f64C == 0 && !(o->f25CC == 0x15 && o->f2F8 == 1)
            && func_0048F878(func_004908D0(0x40, o->f2F10), early, 0, o->f2F00) != 0) {
            func_004908D0(8, o->f2F10);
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
                    func_00522E38(o, 6, D_00220BC0[o->f25D0], 0, 13.0f);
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
            if (o->f22F0[0].f1A == 0 && o->f658 < 59.0f && o->f658 > 2.5f && o->f370 >= 0xA) {
                func_00523210(o, 0x2D, 8);
            }
        }
        break;
    }
    case 0x85:
        if (o->f658 > 37.0f && o->f64C == 0 && func_0048F878(func_004908D0(0x40, o->f2F10), 7, 0, o->f2F00) != 0) {
            func_004908D0(8, o->f2F10);
            o->f14->f3C(o, 7, 1, 0, 1);
            break;
        }
        if (o->f64C == 0 && o->f658 > 37.0f) {
            o->f14->f3C(o, 0, 0, 0, 1);
            func_00522E38(o, func_00512650(o, 0), 0, 0, 15.0f);
            break;
        }
        if (o->f25CC == 0x15 && o->f370 >= 0x43 && o->f658 < 80.0f) {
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

        if (D_0021EDD4.f0 != 1) {
            func_00534C40(o);
        }
        if (o->f1C8E != 0) {
            o->f1C8E = 0;
        }
        if (o->f438 != 0 && o->f2FC == 0) {
            o->f14->f3C(o, 0x78, 1, 0, 1);
            break;
        }
        if (o->f2FE >= 7 && !(o->f25DC == 0x12 && o->f2661 != 0) && o->f2CC > 1.35f && func_00522438(o) == 0) {
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        frames = o->f3BC != 0 ? 1 : 9;
        if (func_0048F878(func_004908D0(0x40, o->f2F10), frames, 0, o->f2F00) != 0 && (o->f2FE < 8 || o->f3C0 != 0)) {
            func_0051B168(o, 0, 1.0f);
            if (func_00521720(o, frames, 1) == 0) {
                if (o->f2E08 > 0.85f) {
                    s32 kind;
                    if (o->f5F4 != 0 || ((kind = o->f1AE0) == 1 && func_0048F878(0x28, 2, 0, o->f2F00) != 0 && func_00515718(o) != kind && func_00515718(o) != 0xF)) {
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
        func_004908D0(8, o->f2F10);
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
            s32 turned = func_0051AE28(o, 0.034906585f);
            if (o->f25CC == 2) {
                if ((o->f2E08 < 0.17f || o->f3BA != 0) && turned == 0 && (o->f1C90 == 0 || __builtin_fabsf(o->f17A8) < 0.017453292f)) {
                    if (func_005225D0(o) != 0) {
                        break;
                    }
                    if (o->f265A == 0 || o->f22F0[0].f28 == 2 || o->f22F0[0].f28 == 0xD || o->f22F0[0].f28 == 0xB) {
                        if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                            s32 a;
                            o->f1A0 = func_004FE080(o->f1A0, 0.025000002f);
                            o->f1784 = (o->f1784 < 0.025000002f ? o->f1784 : 0.025000002f);
                            a = func_00512650(o, 0);
                            if (o->f22F0[0].f28 == 5 && o->f5F7 < 2) {
                                func_00522E38(o, a, 0, 0, 16.0f);
                            } else {
                                func_00522E38(o, a, 0, 0, -1.0f);
                            }
                        }
                    } else {
                        func_00521818(o);
                    }
                } else {
                    func_00521818(o);
                }
            } else if (o->f25CC == 0x72) {
                if (o->f2F00->f1D4 != 0) {
                    s32 slow = len_xy(o->f130.q) < scaled(D_0021DDF4.f0, 3.2f, o->f25C4);
                    if ((slow & 0xFF) && o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                        func_00522E38(o, func_00512650(o, 0), 0, 0, 17.0f);
                    }
                }
                o->f640 = ((o->f1B0 * 35.0f > 0.6f ? o->f1B0 * 35.0f : 0.6f) < 1.05f ? (o->f1B0 * 35.0f > 0.6f ? o->f1B0 * 35.0f : 0.6f) : 1.05f);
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
        if (o->f370 >= 0x3D) {
            done = 1;
        }
        if (o->f265A != 0) {
            done = 1;
        }
        if (done) {
            if (o->f26A8 != 0) {
                o->f26C0 = 1;
            }
            if (D_00171D38.fA8[o->f2F10] == 1) {
                vu0_q dir;
                dir = resized(o->f40, o->f1AFC);
                dir = vu0_add_xyz(dir, o->fA0.q);
                func_00457D08(&o->f1970, &dir, o->fB0.f[2], 0.0f);
            }
            func_0051FCA8(o, 9, 0);
            o->f3BA = 0x1E;
            o->f14->f3C(o, 3, 0, 0, 1);
            func_00522E38(o, 0xA, 4, 0, 11.0f);
            break;
        }
        if (o->f1E04 != 0) {
            o->f14->f3C(o, 0, 0, 0, 1);
            func_00522E38(o, func_00512650(o, 0), 0, 0, -2.0f);
            break;
        }
        if (o->f226 != 0 && blocked(o)) {
            if (D_00171D38.fA8[o->f2F10] == 1) {
                vu0_q dir;
                dir = resized(o->f40, o->f1AFC);
                dir = vu0_add_xyz(dir, o->fA0.q);
                func_00457D08(&o->f1970, &dir, o->fB0.f[2], 0.0f);
            }
            o->f14->f3C(o, 0x79, 1, 0, 1);
        }
        break;
    }
    case 0x64:
        if (D_0021EE28 != 0) {
            if (len_xyz(between(o->f1C10.q, o->fA0.q)) < 0.4f) {
                if (o->f1B0 < scaled(D_0021DDF4.f0, 2.7f, o->f25C4)) {
                    o->f14->f3C(o, 0x66, 1, 0, 1);
                }
                break;
            }
        } else {
            if (len_xy(between(o->f1C10.q, o->fA0.q)) < 0.3f) {
                if (o->f1B0 < scaled(D_0021DDF4.f0, 2.7f, o->f25C4) && func_00453BF8(o->fB0.f[2], vu0_lane_w(o->f1C10.q)) < 0.034906585f) {
                    o->f14->f3C(o, 0x66, 1, 0, 1);
                }
                break;
            }
        }
        func_00521818(o);
        break;
    case 0x65:
        if (o->f648 & 2) {
            o->f14->f3C(o, 0x64, 1, 0, 1);
        }
        break;
    case 0x66:
        if (D_0021DE3C != 0) {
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
        if (o->f1F70 < 3 && o->f370 > o->f1F70 * 7 + 0xA) {
            vu0_q info;
            if (func_0048F878(func_004908D0(0x40, o->f2F10), 7, &info, o->f2F00) != 0) {
                o->f14->f3C(o, 0x69, 1, 0, 1);
            }
        }
        if (fell(o, 0xAB)) {
            o->f2E20 = 0.0f;
            if (D_0021EDD4.f0 == 1) {
                func_0051FCA8(o, 0x3E, 0);
            } else {
                func_0051FCA8(o, 0x2B, 0);
            }
            func_00519958(o, 0);
            return;
        }
        break;
    }
    case 0x7A:
        if (sank(o, o->fA0.q, 0x97)) {
            o->f2E20 = 0.0f;
            func_00519958(o, 1);
            return;
        }
        break;
    case 0x7B:
        if (sank(o, o->fA0.q, 0x65)) {
            o->f2E20 = 0.0f;
            func_00519958(o, 1);
            return;
        }
        break;
    case 0x92:
        if (D_0021EDD4.f0 == 0) {
            Type7 *spot;
            Type2 *part;
            s32 i;

            if (o->f3B2 != 0) {
                func_00453508(&o->f3B2);
                return;
            }
            o->f2662 = 0;
            o->f2ED5 = -1;
            o->f2EF0->f34 &= 0x7FFF;
            o->f266E = 0;
            func_0051A790(o);
            o->f2DF0 = 0;
            part = func_00476690(o->f2EF0);
            if (part != NULL) {
                part->f3C = 1;
            }
            spot = func_0046B4E0(o);
            if (spot != NULL) {
                func_0051FDC0(o, &spot->f0, &spot->f10, o->f3B2 != 0 ? 0 : 0x93, 1, 1, 1, 1);
            } else {
                func_0051FDC0(o, &o->f2F70, &o->f2F80, o->f3B2 != 0 ? 0 : 0x93, 1, 1, 1, 1);
            }
            if (o->f3B2 == 0) {
                o->f3B2 = 0x14;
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
            if (D_0021EDD4.f0 != 1) {
                func_0051FCA8(o, 0x2A, 0x10);
            } else {
                func_0051FCA8(o, 0x3B, 0x10);
            }
        }
        return;
    case 0x93:
        if (func_00453508(&o->f3B2) != 0 || D_0021DDB4 == 2) {
            o->f14->f3C(o, 0, 1, 1, 1);
            o->f39C = 0x2F;
        }
        break;
    case 0x6F:
        if (D_003D3A28[o->f184C].f18 < o->f658) {
            o->f14->f3C(o, 0, 1, 0, 1);
        }
        break;
    case 0x3:
        func_00534C40(o);
        if (o->f3BA == 0 && (o->f2F00->f1A4 & func_004908D0(0x40, o->f2F10))) {
            o->f14->f3C(o, 7, 1, 0, 1);
            break;
        }
        if (o->f3BA == 0) {
            func_004908D0(8, o->f2F10);
        }
        if (o->f2FE >= 9 && o->f2CC > 0.3f) {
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
    case 0x4:
        if (o->f3BA == 0 && (o->f2F00->f1A0 & func_004908D0(4, o->f2F10)) && func_004534D0(&o->f2F9C) != 0 && o->f370 > 0
            && (D_00171D38.fA8[o->f2F10] != 2 || o->f22F0[0].f28 == 5) && o->f25D4 != 0x14 && o->f14->f50(o) == 0) {
            o->f14->f3C(o, 1, 0, 0, 1);
            break;
        }
        if (!(o->f2F00->f1A0 & func_004908D0(4, o->f2F10)) && D_00171D38.fA8[o->f2F10] != 0) {
            o->f2F9C = 0xA;
        }
        if (o->f438 != 0 && o->f2FC == 0) {
            o->f14->f3C(o, 0x78, 1, 0, 1);
            break;
        }
        if (func_00522380(o) != 0) {
            break;
        }
        if (func_0048F878(0x80, 0xF, 0, o->f2F00) != 0 && o->f22F0[0].f1A == 0 && o->f22F0[0].f28 == 1) {
            if (o->f2EE8 != 0) {
                func_00522BF8(o, 0);
            } else {
                o->f14->f3C(o, 0x15, 1, 0, 1);
            }
        }
        if (o->f2FE >= 9 && (o->f25D8 != 8 || o->f370 >= 0xF)) {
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
        if (o->f370 >= 0x5B) {
            o->f14->f3C(o, 0, 1, 0, 1);
        }
        break;
    case 0x23:
        if (func_00478FF8(o->f2EF0, 8.0f) != 0) {
            o->f14->f3C(o, 0x24, 1, 0, 1);
        }
        break;
    case 0x24: {
        s32 near;

        func_00513628(o, 10.0f, o->f1EAC, 0.5f, -1.0f);
        if (o->f1EAC < 22.0f && o->f1EAC < 30.0f) {
            func_00522E38(o, 0x14, 0, 0, 16.0f);
        }
        near = 0;
        if (o->f25D0 == 1 && o->f1EA0 < 0.06666667f) {
            near = 1;
        }
        if (near) {
            o->f1784 = (o->f1EA0 < 0.116666675f ? o->f1EA0 : 0.116666675f);
            if (o->f2CC < 0.3f) {
                o->f14->f3C(o, 0, 0, 0, 1);
                func_00522E38(o, func_00512650(o, 0), 0, 0, 30.0f);
                break;
            }
            if (o->f2EF0->f54 == 0x14) {
                o->f14->f3C(o, 6, 0, 0, 1);
            } else {
                o->f14->f3C(o, 6, 0, 0, 1);
                func_00522E38(o, 0x14, 0, 0, 17.0f);
            }
            o->f1E84 = scaled(D_0021DDF8.f0, 42.0f, o->f25C4);
            o->f2DDC = 0;
            o->f1E80 = scaled(D_0021DDF8.f0, 29.0f, o->f25C4);
        }
        break;
    }
    case 0x25:
        if (!(o->f2F00->f1A0 & o->f22F0[0].f10)) {
            o->f1784 = (o->f1EA0 < 0.116666675f ? o->f1EA0 : 0.116666675f);
            if (o->f2CC < 0.4f) {
                o->f14->f3C(o, 0, 1, 0, 1);
                break;
            }
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f2DDC = 0;
        }
        break;
    case 0x2B:
        if (!(o->f2F00->f1A0 & o->f22F0[0].f10) && o->f370 >= 0xB) {
            o->f14->f3C(o, 0x2C, 1, 0, 1);
            o->f1E84 = scaled(D_0021DDF8.f0, 7.0f, o->f25C4);
            o->f1E80 = scaled(D_0021DDF8.f0, 27.0f, o->f25C4);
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
                if (func_004420A0(&probe, radius, 2, 0) != 0) {
                    if (D_00239758[0] != NULL && D_00239758[0]->fBC == 0x1212) {
                        D_00239758[0]->fBE |= 4;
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
            if (func_0048F878(func_004908D0(0x40, o->f2F10), 7, 0, o->f2F00) != 0) {
                if (o->f4F8 != 0) {
                    o->f500 = 1;
                } else if (D_0021EDD4.f0 != 1) {
                    o->f14->f3C(o, 0x28, 1, 0, 1);
                } else {
                    o->f14->f3C(o, 7, 1, 0, 1);
                }
                break;
            }
            if (o->f4B0 >= 6 || o->f538 >= 6) {
                if (o->f2CC > 8.0f) {
                    o->f3BA = 0x46;
                }
                o->f388 = 0x46;
                o->f14->f3C(o, 6, 1, 0, 1);
                o->f388 = 0x46;
                o->f3FE = 8;
                break;
            }
            func_00453BF8(o->f2EFC->f18, func_00453B10(o->f4BC, o->f4C8));
            if (func_00453BF8(o->f2EFC->f18, func_00453B10(o->f4BC, o->f4C8)) > 2.0943952f) {
                if (func_00453B58(o->f17A0, func_00453B10(o->fB0.f[2], o->f9C8)) > 0.0f) {
                    o->f53C = -1;
                } else {
                    o->f53C = 1;
                }
                o->f4C8 = func_00453B10(o->f4C8, 3.1415927f);
                o->f14->f3C(o, 0x3F, 1, 0, 1);
                break;
            }
            if (o->f4B0 == 0 && o->f538 == 0) {
                func_0048F878(0x80, 0xA, 0, o->f2F00);
            }
            if (o->f4FC != 0) {
                if (o->f500 != 0) {
                    f32 y;
                    o->f14->f3C(o, 0x28, 1, 0, 1);
                    o->f504 = 1;
                    y = func_00474E20(o->fA0.q, o->f490, 0, o->f1B4, -o->f1D90);
                    {
                        y = func_00473D78(0, vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(y)), 0, o->f1D90);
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
            if (func_0048F878(func_004908D0(0x40, o->f2F10), 5, 0, o->f2F00) != 0 && D_003D3A28[o->f184C].f14 <= o->f658) {
                o->f14->f3C(o, 0x28, 1, 0, 1);
                break;
            }
            if (o->f4B0 == 0 && o->f538 == 0) {
                func_0048F878(0x80, 0xA, 0, o->f2F00);
            }
            if (D_003D3A28[o->f184C].f18 < o->f658) {
                o->f14->f3C(o, 0x27, 1, 0, 1);
                break;
            }
            if (o->f4B0 >= 6 || o->f538 >= 6) {
                o->f14->f3C(o, 6, 1, 0, 1);
                o->f3FE = 8;
                o->f388 = 0x46;
            }
        } else if (o->f25CC - 0x28 < 2 || o->f25CC == 0x3F) {
            if ((o->f4B0 >= 6 || o->f504 != 0) && o->f4AC != 0 && vu0_lane_z(o->fA0.q) - vu0_lane_z(o->f440.q) < 0.35f) {
                o->f14->f3C(o, 0x27, 1, 0, 1);
                break;
            }
            if (o->f4B0 >= 6) {
                o->f14->f3C(o, 6, 1, 0, 1);
                break;
            }
            if (o->f25CC == 0x28 && o->f370 < 0xA && o->f1D0E == 0 && o->f2E08 > 0.5f && o->f4D0 == 0) {
                func_0051B168(o, 0, 1.0f);
                if (func_00453BF8(func_00453BF8(o->f17A0, o->f4BC), 1.5707964f) < 1.2217305f) {
                    f32 side = func_00453B10(o->f4BC, 1.5707964f);
                    f32 r;
                    f32 lim;
                    if (func_00453BF8(o->f17A0, side) > 1.5707964f) {
                        side = func_00453B10(o->f4BC, -1.5707964f);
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
                            vu0_q ahead = vu0_scale_xyz(o->f150.q, vu0_lit_x(48.0f));
                            add_to(&p, &o->fA0.q, &ahead);
                        }
                        move_polar(&p, side, r);
                        if (func_00515410(o, p, &path, &cross, &e0, &e4, &e8, o->f4A0, 0, 1) != 0) {
                            o->f4D8 = o->f4A4;
                            o->f4D4 = o->f4A0;
                            o->f4DC = o->f4A8;
                            o->f4E0 = o->f4C4;
                            o->f480 = o->f440.q;
                            o->f4A0 = path;
                            o->f4C4 = e8;
                            func_00495FB8(path, &o->fA0, &o->f440, &o->f4A4, &o->f4A8, e8, 999.0f, 2.0f, none);
                            o->f4D0 = 1;
                            o->f4E8 = 0;
                            o->f14->f3C(o, 0x29, 1, 0, 1);
                            break;
                        }
                    }
                }
            }
            if (o->f1D1C < o->f370 && func_00524B88(o, &o->f130) < 0.001f) {
                o->f1D0E = 1;
            }
            if (o->f370 >= o->f1D1C + 1 && o->f370 < o->f1D1C + 9 && o->f1D0E == 0 && o->f64C == 0) {
                s32 span;
                func_00524F40(o, &o->fA0, &o->f130, &span, o->f1D90);
                func_00513628(o, o->f1D38, span, 0.5f, 0.25f);
                if (o->f4D0 != 0) {
                    o->f640 = ((o->f640 < 2.0f ? o->f640 : 2.0f) > 0.5f ? (o->f640 < 2.0f ? o->f640 : 2.0f) : 0.5f);
                }
            } else if (o->f1D0E != 0 && o->f1D0C == 0) {
                o->f1D1E = 0x1E;
                if (o->f4B0 == 0) {
                    o->f1D1E = func_005232C0(o, 60.0f, o->f1D90, vu0_lane_z(o->f440.q));
                }
                if (o->f1D1E != 0) {
                    func_00513628(o, o->f1D3C, o->f1D1E, 0.5f, 0.25f);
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
                    o->f3BA = 0x46;
                    o->f3FE = 8;
                    o->f388 = 0x46;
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
                func_00522E38(o, 0x6B, 0, 0, 10.0f);
            } else if (o->f4B0 != 0 && o->f2FE == 0 && o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                func_00522E38(o, 0x15, 4, 0, 6.0f);
            }
        } else if (o->f25CC == 0x3E) {
            s32 near;
            if (vu0_lane_z(o->f130.q) > 0.0f) {
                s32 span;
                f32 rate = scaled(D_0021DDF8.f0, 23.0f, o->f25C4);
                func_00524F40(o, &o->fA0, &o->f130, &span, rate);
                func_00513628(o, 9.0f, span, 0.5f, -1.0f);
            }
            if (o->f4B0 != 0 && o->f2F0 != 0) {
                if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                    func_00522E38(o, 0x15, 4, 0, 6.0f);
                }
                break;
            }
            if (o->f648 & 2) {
                o->f14->f3C(o, 0x27, 1, 0, 1);
                break;
            }
            near = 0;
            if (o->f370 >= 0xB && vu0_lane_z(o->f130.q) < 0.0f && __builtin_fabsf(vu0_lane_z(o->fA0.q) - vu0_lane_z(o->f440.q)) < 0.3f) {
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
            func_00522E38(o, 0x47, 0, 0, 5.0f);
        }
        func_0051B168(o, 0, 1.0f);
        if (func_00514AA0(o, &o->fA0, &o->fB0, 0) == 0) {
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f388 = 0x1E;
            break;
        }
        if ((o->f2E08 > 0.5f && func_0048F878(func_004908D0(0x40, o->f2F10), 9, 0, o->f2F00) != 0 && func_00453BF8(o->f17A0, o->fB0.f[2]) > 2.3561945f) || (o->f2F00->f1A4 & func_004908D0(8, o->f2F10))) {
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f2663 = 1;
            o->f388 = 0xA;
            break;
        }
        if (func_0048F878(func_004908D0(0x40, o->f2F10), 0x11, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x1B, 1, 0, 1);
            break;
        }
        if (o->f2E08 > 0.5f && func_00453BF8(o->f17A0, func_00453B10(o->fB0.f[2], 1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = o->fA0.q;
            add_polar(q, func_00453B10(o->fB0.f[2], 1.5707964f), 0.3f);
            if (func_00514AA0(o, q, &o->fB0, 0) != 0) {
                o->f14->f3C(o, 0x19, 1, 0, 1);
            }
        } else if (o->f2E08 > 0.5f && func_00453BF8(o->f17A0, func_00453B10(o->fB0.f[2], -1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = o->fA0.q;
            add_polar(q, func_00453B10(o->fB0.f[2], -1.5707964f), 0.3f);
            if (func_00514AA0(o, q, &o->fB0, 0) != 0) {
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
        add_polar(q, func_00453B10(o->fB0.f[2], side), 0.3f);
        func_0051B168(o, 0, 1.0f);
        if ((o->f2E08 < 0.5f || func_00453BF8(o->f17A0, func_00453B10(o->fB0.f[2], side)) > 0.7853982f || func_00514AA0(o, q, &o->fB0, 0) == 0)
            && (o->f648 & 2)) {
            o->f14->f3C(o, 0x18, 1, 0, 1);
            break;
        }
        if (o->f2E08 > 0.5f && func_0048F878(func_004908D0(0x40, o->f2F10), 9, 0, o->f2F00) != 0 && func_00453BF8(o->f17A0, o->fB0.f[2]) > 2.3561945f) {
            o->f14->f3C(o, 6, 1, 0, 1);
            o->f2663 = 1;
            o->f388 = 0x28;
            break;
        }
        if (func_0048F878(func_004908D0(0x40, o->f2F10), 9, 0, o->f2F00) != 0) {
            o->f14->f3C(o, 0x1B, 1, 0, 1);
        }
        break;
    }
    case 0x78:
        if (o->f266D != 0 && o->f370 >= 0x12D) {
            func_005127A8(o, 50.0f);
            o->f14->f3C(o, 0x76, 0, 0, 0);
            func_00519958(o, 1);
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
        if (o->f25D0 == 0 && (o->f370 >= 0x12 || o->f2CC > 1.75f)) {
            func_00522E38(o, 0x14, 0, 0, 16.0f);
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

            func_00512D08(o);
            low = vu0_const_x(0xBE19999A);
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
            if (o->f370 >= 0x5A) {
                if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                    func_00522E38(o, 0x15, 4, 0, 6.0f);
                }
                if (hard) {
                    o->f3BA = 0x16;
                }
                func_00523B00(o, 0xA, 4, 0, 1, 0.022f, 0.004f);
                break;
            }
            if (o->f25D0 == 1) {
                if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                    func_00522E38(o, 0x15, 9, 0, -1.0f);
                }
                func_00524BF0(o, &o->f1A0, &o->f1A0, 0.0f);
                o->f1A0 = func_004FE080(o->f1A0, 0.116666675f);
                o->f3BA = 7;
                if (o->f25D8 == 0x2C) {
                    o->f3BA = 0xA;
                }
                if (hard && o->f370 >= 0x33) {
                    o->f3BA = 0x12;
                }
                func_00523B00(o, 0xA, 2, 0, 1, 0.019f, 0.002f);
                break;
            }
            if (o->f2E08 > 0.5f && o->f3BA == 0) {
                o->f14->f3C(o, 2, 1, 0, 1);
                func_00523B00(o, 7, 2, 0, 1, 0.016f, 0.002f);
                break;
            }
            if (o->f1B4 > 0.050000004f) {
                if (o->f14->f3C(o, 3, 0, 0, 1) != 0) {
                    func_00522E38(o, 0xA, 0, 0, 12.0f);
                    o->f1A0 = func_004FE080(o->f1A0, 0.12833333f);
                }
                break;
            }
            o->f14->f3C(o, 0, 1, 0, 1);
            func_00523B00(o, 5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if (o->f2E20 <= 0.0f) {
            break;
        }
        if ((o->f2F00->f1A0 & func_004908D0(0x40, o->f2F10)) && o->f2E2C == 0 && o->f3BA == 0 && o->f2CC > 0.6f) {
            o->f14->f3C(o, 8, 1, 0, 1);
            break;
        }
        if (o->f3C0 >= 0x15) {
            if (func_00521720(o, o->f3BC != 0 ? 1 : 6, 0) != 0) {
                break;
            }
            if (o->f266D != 0) {
                s32 i;
                for (i = 0; i < 10; i++) {
                    vu0_q dir;
                    vu0_q out;
                    f32 a;
                    func_001633C0(o->f31CD);
                    if (i < 4) {
                        a = i * 1.5707964f;
                    } else {
                        a = func_00472690();
                    }
                    turn_about(&dir, o->f20, o->f40, a);
                    dir = resized(dir, 0.3f);
                    out = resized(dir, 0.75f);
                    out = vu0_add_xyz(out, o->fF0);
                    if (func_00441088(&o->fF0, &out, 2, 0, 0) == 0) {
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
        if (o->f370 >= 0x79) {
            o->f2E20 = 0.0f;
            func_00519958(o, 1);
            return;
        }
        break;
    case 0x8F:
        if (o->f2CC < 3.0f) {
            o->f14->f3C(o, 8, 1, 0, 1);
        }
        break;
    case 0x8:
        if (o->f370 >= 0x1F && o->f3FC == 0 && !(o->f2F00->f1A0 & func_004908D0(0x40, o->f2F10)) && !(o->f2F00->f1C0 & func_004908D0(0x40, o->f2F10))) {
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
        if (o->f370 < 0xA) {
            o->f3BC = 0xC - o->f370;
        }
        func_0051B168(o, 0, 1.0f);
        if (o->f25D8 == 0x10 && o->f370 < 4) {
            if (o->f14->f3C(o, 3, 0, 0, 1) != 0) {
                func_00522E38(o, 9, 0, 0, -1.0f);
                o->f3BA = 0x22;
            }
            break;
        }
        if (D_003D3858.fC * o->f2FC0 < o->f1780 && func_00453BF8(o->f17A0, o->fB0.f[2]) < 1.5707964f) {
            if (o->f432 != 0 || o->f2661 != 0) {
                o->f14->f3C(o, 2, 1, 0, 1);
                break;
            }
            o->f14->f3C(o, 2, 0, 0, 1);
            if (o->f25CC == 2) {
                o->f25D0 = 1;
                func_00522E38(o, 7, 2, 0, 8.0f);
                o->f1C8E = 1;
            }
            func_00523B00(o, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (D_003D3858.fC * o->f2FC0 < o->f1780) {
            if (o->f432 != 0 || o->f2661 != 0) {
                o->f14->f3C(o, 2, 1, 0, 1);
                break;
            }
            o->f14->f3C(o, 2, 0, 0, 1);
            if (o->f25CC == 2) {
                o->f25D0 = 1;
                func_00522E38(o, 7, D_00220BC4, 0, 12.0f);
            }
            func_00523B00(o, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (o->f2FE == 0) {
            if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
                func_00522E38(o, func_00512650(o, 0), 0, 0, -2.0f);
                func_00523B00(o, 5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (o->f14->f3C(o, 0, 0, 0, 1) != 0) {
            func_00522E38(o, 0xE, 0x17, 0, 9.0f);
            func_00523B00(o, 5, 2, 0, 1, 0.016f, 0.002f);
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
            s32 n = func_00521078(o);
            if (n > 0 && (o->f370 < n || o->f1D0C != 0) && o->f2F0 != 0 && (o->f25CC != 0xB || func_0048F878(func_004908D0(0x40, o->f2F10), 7, 0, o->f2F00) != 0)) {
                s32 can = 1;
                if (o->f25CC == 0x1B || o->f1D0C != 0) {
                    can = func_0048F878(func_004908D0(0x40, o->f2F10), 7, 0, o->f2F00) == 0 ? 0 : can;
                }
                if (D_00171D38.fA8[o->f2F10] == 2) {
                    can = o->f5F7 == 3 ? 0 : can;
                }
                if (o->f25CC == 0xB) {
                    can = o->f1D0C == 0 ? 0 : can;
                }
                if (can && func_0048F878(0x1F000, 5, 0, o->f2F00) != 0) {
                    func_004908D0(8, o->f2F10);
                }
            }
        }
        if (o->f25CC == 0x1B && o->f370 >= 0x15 && o->f218 > 0.7f) {
            o->f2663 = 0;
            o->f2664 = 0;
        }
        if (o->f370 < 7) {
            func_0048F878(func_004908D0(8, o->f2F10), 2, 0, o->f2F00);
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
            func_0051FCD0(o, 0x19);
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
                    func_00513628(o, o->f1CA8, span, o->f1D84, -1.0f);
                }
            } else if (o->f25CC != 0xE) {
                s32 n;
                func_00524F40(o, &o->fA0, &o->f130, &n, o->f1D90);
                func_00513628(o, o->f1D38, n, o->f1D84, -1.0f);
                o->f640 = (o->f640 < 1.5f ? o->f640 : 1.5f);
            }
            break;
        }
        if (o->f1D0D != 0 && o->f370 >= o->f1CA0 && o->f370 < o->f1CA4) {
            f32 span = o->f1CB0 - o->f1CA0;
            if (span > 0.0f) {
                func_00513628(o, o->f1D38, span, o->f1D84, -1.0f);
            }
            break;
        }
        if (o->f2E8 == 1) {
            func_0051FCA8(o, 0xC, 0);
            func_005142D0(o, 3, 0x18, 1);
        }
        if (o->f1D0C != 0) {
            o->f1D0C = o->f1D0C + o->f25C4;
        } else if (o->f2FE == 0 && o->f1D0E != 0 && !slam) {
            func_00512D08(o);
            o->f1D0C = 1;
            o->f2E41 = 0;
            if (o->f2E08 < 0.2f) {
                o->f1784 = (o->f1784 < 0.041666668f ? o->f1784 : 0.041666668f);
            }
            func_00523B00(o, 5, 2, 0, 1, 0.016f, 0.002f);
            {
                s32 frame = (s32)o->f1D40 + 2;
                if (o->f658 < o->f1D3C - 1.5f) {
                    func_00522E38(o, moby->f54, frame, 0, 7.0f);
                }
            }
        }
        if (o->f1D0C != 0) {
            o->f640 = 1.0f;
        } else {
            if (o->f1D0E != 0) {
                if (moby->f44 < o->f1D40) {
                    if (o->f25CC == 0xE && o->f658 < 37.0f) {
                        func_004757A0(&o->f640, 1.0f, 0.15f);
                    } else {
                        o->f1D1E = func_005232C0(o, 60.0f, o->f1D90, -1.0f);
                        func_00513628(o, o->f1D3C, o->f1D1E, o->f1D84, 0.2f);
                    }
                    if (!slam) {
                        s32 frame = (s32)o->f1D40 + 2;
                        if (o->f640 > 1.8f) {
                            func_00522E38(o, moby->f54, frame, 0, o->f1D1E + 3);
                        }
                    }
                    o->f640 = ((o->f640 > 0.2f ? o->f640 : 0.2f) < 2.7f ? (o->f640 > 0.2f ? o->f640 : 0.2f) : 2.7f);
                }
                if (o->f25CC == 9 && o->f1D3C - o->f658 > 6.0f && (moby->f54 == 0xC ? 1 : moby->f54 == 0xD)
                    && o->f1780 < times(times(D_003D3858.f18, 0.016666668f), 0.1f) * o->f2FC0 && o->f1B4 < 0.041666668f) {
                    f32 rate = 9.0f / o->f640;
                    func_00522E38(o, 0xE, ((s32)o->f658 + 4) / 2, 0, (rate < 10.0f ? rate : 10.0f));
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
                    func_00522E38(o, 9, 0, 0, -2.0f);
                    o->f1A0 = vu0_scale_xyz(o->f1A0, vu0_const_x(0x3F4CCCCD));
                }
                break;
            }
            if (o->f438 == 0 && o->f3BA == 0 && func_0048F878(func_004908D0(0x40, o->f2F10), 8, 0, o->f2F00) != 0 && o->f2FE < 4) {
                if ((o->f5F4 != 0 || ((kind = o->f1AE0) == 1 && func_0048F878(0x28, 2, 0, o->f2F00) != 0 && func_00515718(o) != kind && func_00515718(o) != 0xF)) && o->f25CC != 0x10 && o->f2E08 > 0.9f && func_005210B0(o) != 2 && (D_00171D38.fA8[o->f2F10] != 2 || o->f5F7 != 3)) {
                    o->f14->f3C(o, 0xB, 1, 0, 1);
                } else if (D_003D3858.fC * o->f2FC0 < o->f1780 && func_00453BF8(o->f17A0, o->fB0.f[2]) < 1.0471976f
                           && times(times(D_003D3858.f18 * o->f2FC0, 0.016666668f), 0.85f) < o->f1B4) {
                    o->f14->f3C(o, 9, 1, 0, 1);
                } else {
                    o->f14->f3C(o, 7, 1, 0, 1);
                }
                break;
            }
        }
        if (o->f1D0C >= 2 && o->f25CC != 0xA) {
            func_00522118(o);
        } else if (o->f1D0E != 0 && o->f370 >= o->f1D9A && o->f2CC > o->f1D80) {
            o->f14->f3C(o, 6, 1, 0, 1);
        }
        if (o->f25CC == 0x10 && o->f370 >= 0x3D && o->f2CC > 1.5f) {
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        if ((o->f25CC == 0xA || o->f25CC == 0x10) && o->f370 >= 0x1A && o->f2FA != 0) {
            o->f1D96 = 0x14;
        }
        {
            s32 wait = o->f25CC == 0x10 ? 8 : 0x14;
            s32 n;
            if (o->f25CC == 0xE && o->f2CC > 4.0f) {
                if (o->f1D0E == 0 && o->f640 < 1.3f) {
                    func_004757A0(&o->f640, 1.3f, 0.1f);
                }
                wait = 0x11;
                o->f1D96 = 0x11;
            }
            n = o->f370 - 4;
            n = n < 2 ? 2 : n;
            n = n > 0x1E ? 0x1E : n;
            if (o->f1D0C == 0 && o->f1D0F == 0) {
                if (func_0048F878(func_004908D0(0x40, o->f2F10), n, 0, o->f2F00) != 0 || o->f25CC == 0xE || o->f25CC == 0xF || o->f25CC == 0xD) {
                if (o->f25CC != 0xE && (o->f438 == 0 || (o->f2CC < 0.4f) == 0) && o->f1D9F != 0
                    && o->f370 >= 0xB && (o->f1D0E == 0 || (o->f2CC > 0.7f && fabs_asm(func_00524B88(o, &o->f130)) < 0.09666667f))) {
                    o->f14->f3C(o, 0xE, 1, 0, 1);
                } else if (o->f2E2C == 0 && (o->f2F00->f1A0 & func_004908D0(0x40, o->f2F10)) && wait < o->f370 && o->f1D96 < o->f370) {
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
        if (o->f370 >= 0x29) {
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
                func_00522E38(o, 0x6F, 0, 0, 11.0f);
                break;
            }
            o->f14->f3C(o, 6, 1, 0, 1);
            break;
        }
        if (o->f370 >= 0x1C) {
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
            func_0051D668(o, 0.2f);
            o->f14->f3C(o, 0, 0, 0, 1);
        }
        break;
    case 0x8E:
        if (o->f648 & 2) {
            func_00522E38(o, 0x36, 0, 0, 2.0f);
        }
        if (o->f370 >= 0x3D || (o->f266D == 0 && o->f370 >= 0x29)) {
            func_00519958(o, 0);
        }
        break;
    case 0x1:
    case 0x1D: {
        s32 now;

        if (o->f2FE >= 5 && o->f2CC > 0.4f) {
            if (o->f25D8 != 8 || o->f370 >= 0xF) {
                o->f14->f3C(o, 6, 1, 0, 1);
            }
            break;
        }
        if (o->f2ECE != 0) {
            if (o->f658 > 34.0f || o->f22F0[0].f28 != 1) {
                o->f2ECE = 0;
            }
            if (func_0051B130(o, 32.0f) != 0) {
                func_00520B18(o);
            }
            break;
        }
        now = moby->f54;
        if (now != func_00512650(o, 0) && (o->f648 & 2) && !firing(o)) {
            o->f265A = 0;
            func_00522E38(o, func_00512650(o, 0), 0, 0, -2.0f);
        }
        if (o->f2658 == 0 || o->f2662 != 0) {
            if (o->f2ECD == 0) {
                func_004908D0(8, o->f2F10);
            }
            if (!(o->f2F00->f1A0 & func_004908D0(8, o->f2F10)) && o->f2EF0->f54 != 0 && o->f2EF0->f54 != 6) {
                o->f2ECD = 0;
            }
        }
        if (!(o->f2F00->f1A0 & func_004908D0(4, o->f2F10)) || (o->f266D != 0 && func_00496E38(o->f14->f4C(o)) != 0)) {
            s32 want;
            s32 frames;

            func_004908D0(8, o->f2F10);
            if (D_00171D38.fA8[o->f2F10] != 0) {
                o->f2F9C = 0x14;
            }
            o->f14->f3C(o, 0, 0, 0, 1);
            want = func_00512650(o, 1);
            if (o->f22F0[0].f28 == 1) {
                want = o->f22F0[0].f1A == 0 ? want : 0x2D;
            }
            frames = o->f2EF0->f54 == 0x2D ? 0xC : 8;
            if (o->f2EF0->f54 != want) {
                if (want == 0x2D) {
                    o->f14->f3C(o, 0x15, 1, 0, 1);
                    func_00522E38(o, 0x2D, 1, 0, frames);
                } else {
                    func_00522E38(o, want, 0, 0, frames);
                }
            }
            D_003D7478[0] = 0;
        }
        break;
    }
    case 0x1F:
        if (o->f22F0[0].f0 != NULL && o->f64C == 0 && o->f658 > 20.0f) {
            o->f14->f3C(o, 0, 0, 0, 1);
        }
        break;
    case 0x22:
        if (o->f658 > 19.0f && func_0048F878(func_004908D0(0x40, o->f2F10), 0xB, 0, o->f2F00) != 0) {
            func_004908D0(8, o->f2F10);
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
        func_00512F70(o);
    }
    if (sub != o->f25D0) {
        o->f378 = 0;
    }
    if (anim != moby->f54) {
        o->f37C = 0;
    }
}
