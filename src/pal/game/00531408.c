/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct Player Player;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) ZeroVec;

typedef struct MobyClass { u8 p0[0x74]; s32 f74; u8 p78[0x12C - 0x78]; s32 f12C; } MobyClass;
typedef struct Moby {
    u8 p0[0x10];
    union { vu0_q f10; struct { f32 x10, x14, f18, x1C; } v; } u10;
    u8 p20[4];
    MobyClass *f24;
    u8 p28[4];
    u8 f2C;
    u8 p2D[0x54 - 0x2D];
    u8 f54;
    u8 p55[0x9C - 0x55];
    s32 f9C;
    u8 pA0[0xAC - 0xA0];
    void *fAC;
    u8 pB0[0xBC - 0xB0];
    s16 fBC;
    u8 pBE[0xD0 - 0xBE];
    vu0_q fD0;
    u8 pE0[0xF8 - 0xE0];
    f32 fF8;
} Moby;
typedef struct ActionTable { u8 p0[0x38]; void (*f38)(Player *); s32 (*f3C)(Player *, s32, s32, s32, s32); } ActionTable;
typedef struct DamageRecord { u8 p0[0x2C]; f32 f2C; } DamageRecord;
typedef struct Camera { u8 p0[0x18]; f32 f18; u8 p1C[0x460 - 0x1C]; s32 f460; } Camera;
typedef struct Path { s32 count; u8 p4[12]; vu0_q points[1]; } Path;
typedef struct SwingVars { f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C; } SwingVars;
typedef struct AttackData { s32 f0, f4, f8, fC[8]; } AttackData;
typedef struct DamageSlot { u8 p0[0x3C]; Moby *f3C; } DamageSlot;
typedef struct ProgressEntry { u16 count; u16 pad; u32 maximum; u32 levels; } ProgressEntry;
typedef struct GameSettings { s32 f0; u8 p4[0xA4]; u8 fA8[8]; } GameSettings;
typedef struct StateMessage { u8 player, state, f2, f3; f32 pos[3]; f32 rot[3]; } StateMessage;
typedef struct Session { u8 p0[8]; s32 f8; u8 pC[0x258 - 0xC]; s32 f258; u8 p25C[0x7F8 - 0x25C]; u8 f7F8; } Session;
struct Player {
    u8 p0[0x14];
    ActionTable *f14;
    u8 p18[0x8];
    vu0_q f20;
    u8 p30[0x70];
    union { vu0_q fA0; struct { f32 xA0, xA4, fA8, xAC; } vA0; } uA0;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    u8 pBC[0x4];
    vu0_q fC0;
    u8 pD0[0x60];
    vu0_q f130;
    u8 p140[0x10];
    union { vu0_q f150; struct { f32 x150, x154, f158, x15C; } v150; } u150;
    vu0_q f160;
    u8 p170[0x30];
    vu0_q f1A0;
    f32 f1B0;
    f32 f1B4;
    f32 f1B8;
    u8 p1BC[0x8];
    f32 f1C4;
    u8 p1C8[0x44];
    s32 f20C;
    u8 p210[0x16];
    u8 f226;
    u8 p227[0xA1];
    f32 f2C8;
    f32 f2CC;
    u8 p2D0[0x10];
    f32 f2E0;
    f32 f2E4;
    u8 p2E8[0x4];
    Moby *f2EC;
    s32 f2F0;
    u8 p2F4[0x4];
    s16 f2F8;
    u8 p2FA[0x2];
    s16 f2FC;
    s16 f2FE;
    u8 p300[0x60];
    s32 f360;
    u8 p364[0xC];
    s32 f370;
    s32 f374;
    s32 f378;
    s32 f37C;
    u8 p380[0x8];
    s16 f388;
    u8 p38A[0x12];
    s16 f39C;
    u8 p39E[0x2];
    s16 f3A0;
    u8 p3A2[0x8];
    s16 f3AA;
    u8 p3AC[0x6];
    s16 f3B2;
    u8 p3B4[0xA];
    s16 f3BE;
    s16 f3C0;
    s16 f3C2;
    u8 p3C4[0xE];
    s16 f3D2;
    u8 p3D4[0x6];
    s16 f3DA;
    u8 p3DC[0x1C];
    s32 f3F8;
    u8 p3FC[0x2];
    s16 f3FE;
    u8 p400[0x32];
    u8 f432;
    u8 p433[0x1];
    u8 f434;
    u8 p435[0x3];
    u8 f438;
    u8 p439[0x2];
    u8 f43B;
    u8 p43C[0x4];
    vu0_q f440;
    u8 p450[0x30];
    vu0_q f480;
    u8 p490[0x10];
    Path *f4A0;
    s32 f4A4;
    f32 f4A8;
    u8 p4AC[0x4];
    s32 f4B0;
    f32 f4B4;
    s32 f4B8;
    f32 f4BC;
    f32 f4C0;
    s32 f4C4;
    f32 f4C8;
    s32 f4CC;
    u8 p4D0[0x14];
    s32 f4E4;
    u8 p4E8[0x4];
    s32 f4EC;
    f32 f4F0;
    s32 f4F4;
    s32 f4F8;
    s16 f4FC;
    u8 p4FE[0x2];
    s32 f500;
    s32 f504;
    u8 p508[0x4];
    f32 f50C;
    u8 p510[0x8];
    Moby *f518;
    u8 p51C[0x4];
    s32 f520;
    s32 f524;
    u8 p528[0x6];
    s16 f52E;
    u8 p530[0x4];
    DamageRecord *f534;
    s32 f538;
    u8 p53C[0xA4];
    vu0_q f5E0;
    u8 p5F0[0x4];
    s16 f5F4;
    u8 p5F6[0x4A];
    f32 f640;
    u8 p644[0x14];
    f32 f658;
    u8 p65C[0x111C];
    s32 f1778;
    u8 p177C[0x4];
    f32 f1780;
    f32 f1784;
    u8 p1788[0x8];
    vu0_q f1790;
    f32 f17A0;
    u8 p17A4[0x6C];
    vu0_q f1810;
    vu0_q f1820;
    u8 p1830[0x4];
    s32 f1834;
    s32 f1838;
    f32 f183C;
    f32 f1840;
    f32 f1844;
    u8 p1848[0x4];
    s16 f184C;
    s16 f184E;
    s32 f1850;
    u8 p1854[0x8];
    s32 f185C;
    u8 p1860[0x10];
    s32 f1870;
    u8 p1874[0x220];
    f32 f1A94;
    u8 p1A98[0x48];
    s32 f1AE0;
    u8 p1AE4[0x150];
    s32 f1C34;
    u8 p1C38[0x8];
    f32 f1C40;
    f32 f1C44;
    s32 f1C48;
    f32 f1C4C;
    s32 f1C50;
    u8 p1C54[0x1C];
    vu0_q f1C70;
    u8 p1C80[0x8];
    f32 f1C88;
    u8 f1C8C;
    u8 p1C8D[0x1];
    u8 f1C8E;
    u8 f1C8F;
    s32 f1C90;
    u8 p1C94[0xC];
    s32 f1CA0;
    s32 f1CA4;
    f32 f1CA8;
    f32 f1CAC;
    s32 f1CB0;
    u8 *f1CB4;
    s32 f1CB8;
    u8 p1CBC[0x8];
    f32 f1CC4;
    f32 f1CC8;
    u8 p1CCC[0x14];
    vu0_q f1CE0;
    vu0_q f1CF0;
    f32 f1D00;
    f32 f1D04;
    u8 p1D08[0x4];
    u8 f1D0C;
    u8 f1D0D;
    u8 f1D0E;
    u8 f1D0F;
    f32 f1D10;
    f32 f1D14;
    f32 f1D18;
    s16 f1D1C;
    u8 p1D1E[0x2];
    f32 f1D20;
    s32 f1D24;
    f32 f1D28;
    s32 f1D2C;
    f32 f1D30;
    f32 f1D34;
    f32 f1D38;
    f32 f1D3C;
    f32 f1D40;
    s32 f1D44;
    f32 f1D48;
    f32 f1D4C;
    u8 p1D50[0x20];
    f32 f1D70;
    f32 f1D74;
    f32 f1D78;
    f32 f1D7C;
    f32 f1D80;
    f32 f1D84;
    s16 f1D88;
    s16 f1D8A;
    s16 f1D8C;
    s16 f1D8E;
    f32 f1D90;
    s16 f1D94;
    s16 f1D96;
    s16 f1D98;
    s16 f1D9A;
    u8 f1D9C;
    u8 f1D9D;
    u8 f1D9E;
    u8 f1D9F;
    u8 p1DA0[0x2C];
    f32 f1DCC;
    f32 f1DD0;
    u8 p1DD4[0x30];
    s32 f1E04;
    u8 p1E08[0x34];
    s32 f1E3C;
    u8 p1E40[0xA];
    s16 f1E4A;
    u8 p1E4C[0x34];
    f32 f1E80;
    f32 f1E84;
    u8 p1E88[0x8];
    f32 f1E90;
    f32 f1E94;
    u8 p1E98[0x8];
    s32 f1EA0;
    Moby *f1EA4;
    u8 p1EA8[0xC];
    s32 f1EB4;
    u8 p1EB8[0x4];
    f32 f1EBC;
    u8 p1EC0[0x10];
    Moby *f1ED0;
    Moby *f1ED4;
    u8 p1ED8[0x4];
    s16 f1EDC;
    u8 p1EDE[0x2];
    f32 f1EE0;
    f32 f1EE4;
    f32 f1EE8;
    f32 f1EEC;
    f32 f1EF0;
    s32 f1EF4;
    s32 f1EF8;
    s16 f1EFC;
    s16 f1EFE;
    u8 p1F00[0x4];
    f32 f1F04;
    f32 f1F08;
    f32 f1F0C;
    Moby *f1F10;
    u8 p1F14[0x8];
    s32 f1F1C;
    u8 p1F20[0x50];
    s32 f1F70;
    u8 p1F74[0xBC];
    u8 f2030[0x150];
    u8 f2180[0x4];
    u8 p2184[0x16C];
    Moby *f22F0;
    u8 p22F4[0x1C];
    s32 f2310;
    s32 f2314;
    s32 f2318;
    u8 p231C[0x4C];
    s32 f2368;
    u8 p236C[0x258];
    f32 f25C4;
    u8 p25C8[0x4];
    s32 f25CC;
    s32 f25D0;
    s32 f25D4;
    s32 f25D8;
    s32 f25DC;
    s32 f25E0;
    s32 f25E4;
    s32 f25E8;
    u8 p25EC[0x6C];
    u8 f2658;
    u8 f2659;
    u8 p265A[0x7];
    u8 f2661;
    u8 f2662;
    u8 f2663;
    u8 f2664;
    u8 p2665[0x1];
    u8 f2666;
    u8 p2667[0x2];
    u8 f2669;
    u8 p266A[0x1];
    u8 f266B;
    u8 f266C;
    u8 f266D;
    u8 p266E[0x4];
    u8 f2672;
    u8 p2673[0x5];
    s32 f2678;
    u8 p267C[0x28];
    s32 f26A4;
    s32 f26A8;
    u8 p26AC[0x10];
    s32 f26BC;
    s32 f26C0;
    u8 p26C4[0x20];
    s32 f26E4;
    u8 p26E8[0x5E8];
    vu0_q f2CD0;
    u8 p2CE0[0xFC];
    s32 f2DDC;
    u8 p2DE0[0x28];
    f32 f2E08;
    u8 p2E0C[0x8];
    f32 f2E14;
    u8 p2E18[0x4];
    s32 f2E1C;
    f32 f2E20;
    u8 p2E24[0x18];
    s16 f2E3C;
    s16 f2E3E;
    u8 f2E40;
    u8 f2E41;
    u8 p2E42[0x6];
    f32 f2E48;
    f32 f2E4C;
    s16 f2E50;
    u8 p2E52[0x7B];
    u8 f2ECD;
    u8 f2ECE;
    u8 f2ECF;
    u8 f2ED0;
    u8 p2ED1[0x6];
    u8 f2ED7;
    u8 p2ED8[0x10];
    s32 f2EE8;
    u8 p2EEC[0x4];
    Moby *f2EF0;
    u8 p2EF4[0x8];
    Camera *f2EFC;
    s32 f2F00;
    u8 p2F04[0xC];
    s32 f2F10;
    u8 p2F14[0x10];
    f32 f2F24;
    u8 p2F28[0x2C];
    Moby *f2F54;
    u8 p2F58[0x68];
    f32 f2FC0;
    u8 p2FC4[0x209];
    u8 f31CD;
    u8 f31CE;
};

typedef struct { f32 v; } F4;
extern F4 D_0021DE74, D_0021DE7C, D_0021DE80;
typedef struct { s32 v; } S4;
extern S4 D_0021EE54;
extern s32 D_0021EE58, D_0021DE98, D_0021F218, D_0021EEAC;
extern s32 D_00212178[];
extern u32 D_0021DAF0;
extern s32 D_00221F60, D_L01_002238D8;
extern s32 D_00220C60[2];
extern u8 D_003D38B8[], D_00220DD0[8];
extern AttackData D_003D3A68[];
extern DamageSlot D_002424C0[];
extern ProgressEntry D_001F7750[];
extern s32 D_L00_00222390[2];
extern GameSettings D_00171DB8;
extern Session D_001721E0;
extern s32 func_00439288(s32, s32);
extern void func_004392C8(s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454410(f32, f32);
extern s32 func_0045E168(s32, s32, s32);
extern void func_00461A80(s32);
extern void *func_0046DD08(s32, s32, s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472F10(f32, f32);
extern void func_00474148(void *, s32, s32, f32);
extern f32 func_004748C0(vu0_q, s32, s32, f32, f32);
extern DamageRecord *func_004756A8__pal(Moby *, s32, s32);
extern void func_004799F8(Moby *, void *);
extern void func_00479A20(void *, s32, s32, f32);
extern void func_00479E28(void *);
extern s32 func_00490330(s32, s32, s32, s32);
extern s32 func_00496118(Path *, s32, s32, s32);
extern s32 func_00496170(Path *, vu0_q *, s32 *, f32 *, f32, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_004E9380(s32, s32, s32, f32, f32, f32, f32);
extern vu0_q func_004FF0F0(vu0_q, f32);
extern s32 func_005136E8__pal(Player *);
extern s32 func_00513728(Player *, s32);
extern void func_00513880(Player *, f32);
extern void func_00513E28(Player *, u8, s32, s32, s32);
extern void func_00514048(Player *);
extern void func_005153A0(Player *, s32, s32, s32);
extern void func_00515B28(Player *);
extern s32 func_005167E8(Player *);
extern s32 func_00516810(Player *);
extern f32 func_00516860(Player *, s32);
extern void func_005179B0(Player *);
extern s32 func_0051BF70(Player *, Moby *);
extern void func_0051C2E8(Player *, s32, f32);
extern void func_0051E7E8(Player *, f32);
extern void func_0051FFF8(Player *, f32, f32, f32);
extern f32 func_00520DF8(Player *, void *, s32);
extern s32 func_00520E68(Player *, s32, s32);
extern void func_00520EB8(Player *);
extern s32 func_00522270(Player *);
extern void func_00522410(Player *);
extern s32 func_005224B0(Player *, s32, s32);
extern s32 func_00522518(Player *, s32, s32);
extern s32 func_005237C8(Player *);
extern void func_00523B20(Player *, u8, s32, s16, s32, void *);
extern void func_00524030(Player *, s32, s32, s32, f32);
extern f32 func_00525B60(Player *, vu0_q *);
extern void func_00525DE8(Player *, vu0_q *, vu0_q *, f32);
extern void func_00526848(Player *);
extern void func_005268D8(Player *, s32);
extern void func_00526B08(Player *);
extern s32 func_005283B8(Player *);
extern void func_00549560(s32, s32, s32);
extern void func_0054BDB8(s32, Moby *, Moby *);
extern s32 func_0054BDD8(s32, Moby *);
extern s32 func_0054BDF8(s32, Moby *);
extern s32 func_01E9E270(u8, s32, s32, s32, s32, void *);

static __inline__ f32 swingRate(Player *p, f32 value) { return D_0021DE74.v * value * p->f25C4; }
static __inline__ f32 speedRate(Player *p, f32 value) { return D_0021DE7C.v * value * p->f25C4; }
static __inline__ f32 fallRate(Player *p, f32 value) { return D_0021DE80.v * value * p->f25C4; }
static __inline__ f32 larger(f32 a, f32 b) { return a < b ? b : a; }
static __inline__ f32 smaller(f32 a, f32 b) { return a > b ? b : a; }
static __inline__ vu0_q max_x(vu0_q v, vu0_q a) { __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
static __inline__ vu0_q min_x(vu0_q v, vu0_q a) { __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
static __inline__ vu0_q max_y(vu0_q v, vu0_q a) { __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
static __inline__ vu0_q min_y(vu0_q v, vu0_q a) { __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
static __inline__ vu0_q max_z(vu0_q v, vu0_q a) { __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
static __inline__ vu0_q min_z(vu0_q v, vu0_q a) { __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
static __inline__ vu0_q root_x(vu0_q *saved, vu0_q sum, vu0_q squared) {
    return vu0_sqrt_into(sum, saved, squared);
}
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2], weight = vu0_ones();
    v = vu0_mul(v, v);
    return root_x(saved, vu0_sum_xyz(v, weight), v);
}
static __inline__ vu0_q distance(vu0_q *a, vu0_q *b) {
    vu0_q saved[2], other = *b, weight = vu0_ones(), v;
    v = vu0_square(vu0_sub_xyz(*a, other));
    return root_x(saved, vu0_sum_xyz(v, weight), v);
}
static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    v = vu0_sum_xy(vu0_square(v));
    return vu0_sqrt_into(v, saved, v);
}
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    a = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    saved[0] = a;
    return a;
}
static __inline__ f32 yaw_to(vu0_q from, vu0_q to) { return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from)); }
static __inline__ vu0_q set_z_float(vu0_q v, f32 z) { return vu0_set_z(v, vu0_float_x(z)); }
static __inline__ vu0_q polar(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;
    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0));
}
static __inline__ s32 outsideBounds(vu0_q v) {
    return vec_x(v) < 2.0f || vec_x(v) > 1021.0f || vec_y(v) < 2.0f || vec_y(v) > 1021.0f || vec_z(v) < 2.0f || vec_z(v) > 1021.0f;
}
static __inline__ s32 isIdleAction(Player *p) { s32 r = 0; if (p->f25CC == 1 || p->f25CC == 0x1D) r = 1; return (u8)r; }
static __inline__ s32 isBelow(Player *p, f32 z) { s32 r = vu0_lane_z(p->uA0.fA0) < z; return (u8)r; }
static __inline__ s32 isBelowStart(Player *p, f32 z) { s32 r = p->f1D00 < z; return (u8)r; }
static __inline__ s32 needsReset(Player *p) { s32 r = 0; if (p->f2E0 < vu0_lane_z(p->f2CD0) || p->f25D4 == 0) r = 1; return (u8)r; }
#define STRAFING(p) ((p->f5F4 || (p->f1AE0 == 1 && func_00490330(0x28, 2, 0, p->f2F00) && func_005167E8(p) != 1 && func_005167E8(p) != 0xF)) && p->f25CC != 0x10)
static __inline__ Moby *heldItem(Player *p) { Moby *item = NULL; if (p->f2314 == 2) item = p->f22F0; return item; }
static __inline__ f32 aimOffset(Player *p) {
    if (p->f2659) return func_00520DF8(p, &p->f1810, 0);
    return func_00454410(p->f183C, p->fB8);
}
static __inline__ DamageRecord *mobyDamage(Moby *moby, s32 mask, s32 keep) {
    if (moby->f2C == 0xFF || (moby->f2C + D_002424C0)->f3C != moby) return NULL;
    return func_004756A8__pal(moby, mask, keep);
}
static __inline__ void recordUse2(ProgressEntry *entry) {
    if (entry->maximum < D_0021DAF0) entry->maximum = D_0021DAF0;
    entry->levels = entry->levels | (1 << ((D_0021DE98 - 1) % 20)) | 0x80000000;
}
static __inline__ void sendState(Player *p, u8 state) {
    StateMessage message;
    message.player = p->f2F10;
    message.state = state;
    message.f2 = p->f31CD;
    message.f3 = p->f31CE;
    message.pos[0] = vec_x(p->uA0.fA0);
    message.pos[1] = vec_y(p->uA0.fA0);
    message.pos[2] = vec_z(p->uA0.fA0);
    message.rot[0] = p->fB0;
    message.rot[1] = p->fB4;
    message.rot[2] = p->fB8;
    if (D_001721E0.f258 == 0) func_01E9E270(D_001721E0.f7F8, D_001721E0.f8, -1, D_00212178[0], 0x1C, &message);
}
static __inline__ void sendAction(Player *p) {
    StateMessage message;
    message.player = p->f2F10;
    message.state = p->f25CC;
    message.f2 = p->f31CD;
    message.f3 = p->f31CE;
    message.pos[0] = vec_x(p->uA0.fA0);
    message.pos[1] = vec_y(p->uA0.fA0);
    message.pos[2] = vec_z(p->uA0.fA0);
    message.rot[0] = p->fB0;
    message.rot[1] = p->fB4;
    message.rot[2] = p->fB8;
    if (D_001721E0.f258 == 0) func_01E9E270(D_001721E0.f7F8, D_001721E0.f8, -1, D_00212178[0], 0x1C, &message);
}
/* Changes the player's action: resets the per-action flags, sets up its movement values and starts its animation. */
s32 func_00531408(Player *p, s32 action, s32 animate, s32 force, s32 arg4) {
    Moby *moby;
    s32 oldStep;
    u8 old2666, old266C;
    if (!force && !func_00522518(p, action, animate)) return 0;
    moby = p->f2EF0;
    func_00522410(p);
    oldStep = p->f25D0;
    old2666 = p->f2666;
    old266C = p->f266C;
    p->f25CC = action;
    p->f25D0 = 0;
    if (p->f2662 == 1) p->f2662 = 0;
    p->f2664 = 0;
    p->f2ECE = 0;
    p->f2ECF = 0;
    p->f2ED0 = 0;
    if (!isIdleAction(p)) p->f2ECD = 0;
    if (p->f25CC == 0x66) p->f1C34 = 0;
    p->f2EF0->f9C = 0;
    p->f2672 = 0;
    p->f2666 = 0;
    p->f2669 = 0;
    p->f2663 = 0;
    if (p->f2F0) p->f266C = 0;
    func_00479E28(p->f2030);
    if (p->f3BE == 0) func_004392C8(p->f2F00);
    p->f1778 = 0;
    switch (action) {
    case 0x0:
        p->f25D4 = 0;
        p->f2DDC = 0;
        if (p->f2318 == 3) func_005179B0(p);
        p->f1870 = func_00472E70(0x2A, 0x53);
        func_00515B28(p);
        p->f1A0 = p->f160;
        if (p->f438 && p->f2FC == 0) { p->f14->f3C(p, 0x78, 1, 0, 1); return 0; }
        p->f1778 = 0x68;
        if (animate) func_00524030(p, func_00513728(p, 0), 0, 0, -1.0f);
        break;
    case 0x95:
        p->f1A0 = p->f160;
        p->f25D4 = 0;
        p->f2DDC = 0;
        if (p->f438 && p->f2FC == 0) { p->f14->f3C(p, 0x78, 1, 0, 1); return 0; }
        func_00524030(p, 0x58, 0, 0, -4.0f);
        break;
    case 0x96:
        p->f1A0 = p->f160;
        p->f25D4 = 0;
        p->f2DDC = 0;
        if (p->f438 && p->f2FC == 0) { p->f14->f3C(p, 0x78, 1, 0, 1); return 0; }
        func_00524030(p, 0x59, 0, 0, -4.0f);
        break;
    case 0x97:
        p->f1A0 = p->f160;
        p->f25D4 = 0;
        p->f2DDC = 0;
        if (p->f438 && p->f2FC == 0) { p->f14->f3C(p, 0x78, 1, 0, 1); return 0; }
        func_00524030(p, 0x5A, 0, 0, -4.0f);
        break;
    case 0x66:
        p->f25D4 = 0;
        qzero_r(&p->f1A0);
        p->f2DDC = 0;
        func_0051E7E8(p, 0.0f);
        p->f1778 = 0x68;
        if (animate) func_00524030(p, func_00513728(p, 0), 0, 0, -1.0f);
        break;
    case 0x39:
    case 0x94:
        if (!p->f266D) p->f3F8 = 8;
        p->f25D4 = 0x14;
        p->f1A0 = p->f160;
        p->f2ED7 = 0;
        p->f2DDC = 0;
        if (animate) {
            func_00524030(p, 0x3A, 0, 0x18, 10.0f);
            func_00526B08(p);
        }
        break;
    case 0x7F:
        p->f25D4 = 0x14;
        p->f2DDC = 0;
        func_00513880(p, 50.0f);
        p->f1A0 = p->f160;
        p->f1A0 = func_004FF0F0(p->f1A0, 0.07000001f);
        if (animate) func_00524030(p, 0x3B, 0, 0, 10.0f);
        break;
    case 0x90:
        p->f25D4 = 7;
        p->f2DDC = 0;
        p->f14->f38(p);
        func_00520EB8(p);
        if (animate) func_00524030(p, 0x3B, 0, 0, 10.0f);
        break;
    case 0x7E:
        p->f25D4 = 0x14;
        p->f2DDC = 0;
        func_00513880(p, 50.0f);
        p->f1C50 = 0; p->f2666 = 1; p->f1C44 = vu0_lane_z(p->u150.f150) * 0.2f; p->f1C4C = p->f2E0 - 0.37f; p->f1C44 = larger(p->f1C44, -0.14000002f); p->f1C40 = vu0_lane_z(p->uA0.fA0) - p->f1C4C;
        if (animate) func_00524030(p, 0x4B, 0, 0, 9.0f);
        break;
    case 0x7A:
        p->f25D4 = 0x19;
        p->f3A0 = 10000;
        p->f2DDC = 0;
        if (D_0021EE54.v == 1) func_00520E68(p, 0x3E, 0);
        else func_00520E68(p, 0x2B, 0);
        p->f1778 = 0x68;
        if (animate) func_00524030(p, 0x39, 0, 0, 7.0f);
        break;
    case 0x99: {
        u8 outside;
        p->f25D4 = 0x14;
        p->f2DDC = 0;
        if (D_00171DB8.fA8[p->f2F10] == 2) func_005268D8(p, 1);
        outside = outsideBounds(p->uA0.fA0);
        if (outside) {
            p->uA0.fA0 = max_x(p->uA0.fA0, vu0_const_x(0x40000000));
            p->uA0.fA0 = min_x(p->uA0.fA0, vu0_const_x(0x447F4000));
            p->uA0.fA0 = max_y(p->uA0.fA0, vu0_const_x(0x40000000));
            p->uA0.fA0 = min_y(p->uA0.fA0, vu0_const_x(0x447F4000));
            p->uA0.fA0 = max_z(p->uA0.fA0, vu0_const_x(0x40000000));
            p->uA0.fA0 = min_z(p->uA0.fA0, vu0_const_x(0x447F4000));
        }
        break;
    }
    case 0x36:
        p->f25D4 = 0x12;
        p->f2666 = 1;
        p->f2DDC = 0;
        p->f1E4A = 0;
        if (p->f25DC == 0x11) {
            func_005153A0(p, 3, 10, 0);
            if (D_00221F60) func_004E9380(D_00221F60, D_L01_002238D8, 0, vec_x(p->uA0.fA0), vec_y(p->uA0.fA0), 0.4f, 0.3f);
        } else if (vu0_lane_z(p->u150.f150) < -0.010000001f) { s32 drops = fabs_asm(vu0_lane_z(p->u150.f150)) * 300.0f;
            func_005153A0(p, 3, drops > 40 ? 40 : drops, 1);
            if (D_00221F60) func_004E9380(D_00221F60, D_L01_002238D8, 0, vec_x(p->uA0.fA0), vec_y(p->uA0.fA0), 0.5f, -0.4f);
            p->f1E4A = 0x3E;
        }
        p->f1C48 = 0; p->f1C44 = vu0_lane_z(p->u150.f150) * 0.37f; p->f1C44 = larger(p->f1C44, -0.14000002f); p->f1C40 = (vu0_lane_z(p->uA0.fA0) - p->f2E0) - -0.12f; p->f1C50 = 0; p->f1C4C = p->f2E0; p->f1A0 = p->f160; p->f1A0 = vu0_set_z(p->f1A0, vu0_const_x(0));
        p->f1A0 = func_004FF0F0(p->f1A0, 0.11000001f);
        p->f1778 = 0x68;
        if (animate) func_00524030(p, 0x18, 0, 0, 18.0f);
        break;
    case 0x35:
        p->f25D4 = 0x12;
        p->f2DDC = 0;
        p->f1E3C = 0;
        p->f2666 = 1;
        p->f1C48 = 0x25;
        p->f1778 = 0x68;
        if (animate) func_00524030(p, 0x19, 0, 0, 14.0f);
        break;
    case 0x1:
        p->f2DDC = 4;
        p->f25D4 = 0;
        if (p->f25DC == 0xC) p->f2ECD = 1;
        func_00526848(p);
        if (!p->f2658) {
            s32 seq = func_00513728(p, 1);
            if (p->f2EF0->f54 != seq && animate) func_00524030(p, seq, 0, 0, 15.0f);
        }
        break;
    case 0x2:
    case 0x72:
        p->f25D4 = 1;
        p->f2DDC = 0;
        if (p->f25DC != 4 && p->f25E8 != 4) p->f1784 = func_00525B60(p, &p->f160);
        p->f1C70 = p->f20;
        p->f1C90 = 0;
        p->f1C88 = p->fB8;
        p->f1784 = smaller(p->f1784, 0.14000002f);
        p->f1C8F = 0;
        func_0051C2E8(p, 0, 1.0f);
        if (func_00454410(p->fB8, p->f17A0) > 1.5707964f &&
            (p->f25DC == 4 || p->f25D8 == 3 || p->f25E4 == 3)) p->f1784 = 0.0f;
        p->f1778 = 0x68;
        if (p->f438 && (p->f2FC == 0 || p->f2CC < 0.3f)) { p->f14->f3C(p, 0x78, 1, 0, 1); return 0; }
        if (p->f2661 || p->f25CC == 0x72) {
            p->f25CC = 0x72;
            func_00524030(p, !p->f2EF0->f24->f74 ? 6 : 0xB, 0, 0, 7.0f);
            break;
        }
        p->f25D0 = 0;
        p->f1C8C = 0;
        p->f1C8E = 0;
        if (animate) {
            s32 frames = 7;
            if (func_005136E8__pal(p)) frames = 10;
            if (p->f25E4 == 0x22 || p->f25D8 == 0x22) frames = 12;
            if (p->f25E4 == 0x85 || p->f25D8 == 0x85) frames = 12;
            if (p->f25D8 == 0x13 || p->f25D8 == 0x91) frames = 11;
            if (p->f25E4 == 6 || p->f25E4 == 0x2C) frames = 15;
            if (p->f25E8 == 4 && p->f1D0C > 4) frames = 11;
            if (p->f2E08 > 0.18f) p->f25D0 = -1;
            {
                s32 seq;
                s32 step = 1; if (p->f25D0 >= 0) step = p->f25D0;
                func_00524030(p, p->f25D0 + 6, D_00220C60[step], 0, frames);
                seq = p->f25D0 + 6; if (p->f2318 == 2 && seq == 7) func_00524030(p, 0x56, D_00220C60[step], 0, frames);
            }
        }
        break;
    case 0x7D: {
        s32 frames;
        p->f25D4 = 0x1C;
        p->f1778 = 0x68;
        p->f130 = p->u150.f150;
        p->f2DDC = 0;
        p->f1E04 = 0;
        if (p->f2368 != 0x11) { p->f26A8 = p->f2368; p->f2678 = 0x11; }
        frames = -2;
        if (animate) func_00524030(p, 0x17, 0, 0, frames);
        break;
    }
    case 0x64:
        p->f25D4 = 1; p->f2DDC = 0; vu0_store_x(&p->f1784, length_xy(p->f160)); p->f2664 = 1;
        func_005179B0(p);
        if (animate) {
            func_00524030(p, p->f25D0 + 6, D_00220C60[p->f25D0], 0, 7.0f);
            { s32 seq = p->f25D0 + 6; if (p->f2318 == 2 && seq == 7) func_00524030(p, 0x56, D_00220C60[p->f25D0], 0, 7.0f); }
        }
        break;
    case 0x3:
        p->f25D4 = 1;
        p->f1A0 = p->f160;
        p->f2DDC = 0;
        if (p->f438 && p->f2FC == 0) { p->f14->f3C(p, 0x78, 1, 0, 1); return 0; }
        if (func_005237C8(p)) return 0;
        if (animate) {
            s32 seq = 0xA;
            f32 frame = p->f658;
            if ((moby->f54 == 7 || moby->f54 == 0x56) && frame > 3.0f && frame < 16.0f) seq = 9;
            func_00524030(p, seq, 4, 0, 7.0f);
        }
        break;
    case 0x65:
        p->f25D4 = 1;
        p->f2DDC = 0;
        p->f1784 = func_00525B60(p, &p->f160);
        p->f1A0 = p->f160;
        if (animate) {
            s32 seq = 0xA;
            f32 frame = p->f658;
            if ((moby->f54 == 7 || moby->f54 == 0x56) && frame > 3.0f && frame < 16.0f) seq = 9;
            func_00524030(p, seq, 4, 0, 7.0f);
        }
        break;
    case 0x8C:
        p->f25D4 = 0x21;
        p->f2DDC = 0;
        p->f17A0 = yaw_to(p->uA0.fA0, p->f1F10->u10.f10);
        p->f1F1C = 0;
        if (animate) func_00524030(p, 0x21, 2, 0, 4.0f);
        break;
    case 0x8D:
        p->f25D4 = 0x21;
        p->f2664 = 1;
        p->f2DDC = 0;
        break;
    case 0x23: {
        Moby *target;
        s32 owner;
        p->f25D4 = 0xD;
        p->f2DDC = 7;
        p->f17A0 = yaw_to(p->uA0.fA0, p->f1EA4->u10.f10);
        if (p->f25D8 == 0x28) p->f1A0 = p->f130;
        target = p->f2EC;
        owner = p->f26E4;
        if (target && target->fBC == 0x206B && func_00454410(p->fB8, target->fF8) < 0.7853982f) {
            if (p->f22F0 && p->f22F0->fBC == 0x20F7) func_0054BDB8(owner, p->f22F0, target);
            else func_0054BDD8(owner, target);
            p->f2F54 = target;
        }
        if (animate) func_00524030(p, 0x21, 2, 0, 4.0f);
        break;
    }
    case 0x24:
        p->f25D4 = 0xD;
        p->f2DDC = 7;
        p->f1EA0 = 0;
        p->f1EB4 = 0;
        p->f2664 = 1;
        if (animate) func_00524030(p, 0x22, 0, 0, 8.0f);
        break;
    case 0x25:
        p->f25D4 = 0xD; p->f2DDC = 7; p->f1EA0 = 0; p->f1EB4 = 0; p->f2664 = 1; vu0_store_x(&p->f1EBC, distance(&p->uA0.fA0, &p->f1EA4->u10.f10));
        if (animate) func_00524030(p, 0x22, 1, 0, 4.0f);
        break;
    case 0x2B:
        p->f25D4 = 0xE; p->f2DDC = 7; p->f1ED4 = p->f1ED0; p->f1EDC = 0; p->f1EE8 = 0.0f; p->f1EFC = 0; p->f1EFE = 1; p->f2664 = 1; p->f1EF4 = 0; p->f1EF8 = 0; p->f1F04 = swingRate(p, 0.025f); p->f1F08 = swingRate(p, 0.33f); p->f1F0C = speedRate(p, 11.0f); qzero_r(&p->fC0); p->f3C2 = 0x21;
        if (p->f1ED4) {
            SwingVars *vars = (SwingVars *)p->f1ED4->fAC;
            p->f1EE0 = vars->f4;
            if (vars->f10 == p->f1EE8) vars->f14 = vars->fC; else vars->f14 = vars->f10;
            if (vars->f24 != 0.0f) p->f1F04 = vars->f24;
            if (vars->f28 != 0.0f) p->f1F08 = vars->f28;
            if (vars->f2C != 0.0f) p->f1F0C = vars->f2C;
            p->f1EEC = yaw_to(p->uA0.fA0, p->f1ED4->u10.f10);
            vu0_store_x(&p->f1EE4, distance(&p->uA0.fA0, &p->f1ED4->u10.f10));
        }
        p->f1EF0 = fallRate(p, 27.0f);
        if (p->f25DC == 4) p->f1EF0 = p->f1D90;
        else if (p->f25DC == 2) p->f1EF0 = p->f1E80;
        if (animate) {
            func_00524030(p, 0x1F, 0, 0, 9.0f);
            p->f640 = 0.7f;
        }
        break;
    case 0x2C:
        p->f25D4 = 2; p->f2DDC = 7; qzero_r(&p->fC0); p->f130 = p->f160;
        if (animate) func_00524030(p, 0x14, 0, 0, 12.0f);
        break;
    case 0x27: {
        vu0_q pos;
        s32 segment, next;
        f32 t;
        vu0_q dir, delta;
        p->f25D4 = 0xF;
        p->f2DDC = 3;
        p->f1778 = 0x68;
        p->f4B0 = 0;
        p->f538 = 0;
        p->f4C8 = 0.0f;
        p->f4CC = 0;
        p->f4B8 = 1;
        if (p->f25DC != 0xF) { p->f4E4 = 0; p->f4EC = -1; p->f4F0 = 0.0f; }
        segment = p->f4A4; t = p->f4A8; p->f520 = 0; p->f524 = 0; p->f52E = 0; p->f4F4 = 0; p->f4F8 = 0; p->f4FC = 0; p->f500 = 0;
        func_00496170(p->f4A0, &pos, &segment, &t, 1.0f, p->f4C4);
        { vu0_q other = p->uA0.fA0, raw = vu0_copy(vu0_sub_xyz(pos, other)); dir = vu0_copy(raw); if (vu0_read_x(length(dir)) > 0.001f) { vu0_q unit, *out = &unit; unit = raw; vu0_normalize(out); dir = unit; if (p->f25DC != 0xF) vu0_store_x(&p->f4F0, dot(p->u150.f150, dir)); } }
        if (p->f518) {
            f32 yaw = yaw_to(p->uA0.fA0, p->f518->u10.f10);
            if (func_00454410(yaw, func_00454328(p->f4C8, func_00454208(vec_x(dir), vec_y(dir)))) > 1.5707964f) {
                p->f4C8 = 1.5707964f;
                p->f4CC = 1;
            }
        }
        next = func_00496118(p->f4A0, p->f4A4, p->f4B8, p->f4C4);
        { vu0_q *point = &p->f4A0->points[next]; delta = vu0_sub_xyz(*point, p->uA0.fA0); } p->f4BC = func_00454208(vec_x(delta), vec_y(delta)); p->f4C0 = func_00454208(vu0_read_x(length_xy(delta)), vec_z(delta));
        if (func_00454410(p->f4BC, p->f2EFC->f18) > 1.5707964f) p->f4C8 = 3.1415927f;
        if (animate) func_00524030(p, 0x6B, 0, 0, 5.0f);
        break;
    }
    case 0x3E:
        p->f25D4 = 0xF;
        p->f2DDC = 0;
        if (p->f4B0 == 0) {
            if (p->f534) { func_00513880(p, p->f534->f2C); p->f534 = NULL; }
            else if (D_0021DE98 == 0xE) func_00513880(p, 10.0f);
            else func_00513880(p, 3.0f);
        }
        func_00520E68(p, 0x14, 0);
        if (p->f2E20 <= 0.0f) {
            f32 yaw = func_00454328(func_00454208(vec_x(p->f130), vec_y(p->f130)), 3.1415927f);
            yaw = func_00454328(yaw, func_00472F10(0.5235988f, 0.61086524f));
            p->f160 = vu0_set_xyz(p->f160, polar(yaw, p->f4B4 * 0.7f));
            p->f160 = vu0_set_z(p->f160, vu0_const_x(0x3DB851EC));
            if (p->f4B0 >= 0xD) p->f2E20 = larger(p->f2E20, 2.0f);
            p->f2EF0->f2C = 0xFF;
            p->f14->f3C(p, 0x16, 1, 0, 1);
            p->f3FE = 0x7D; p->f388 = 0x3A;
            return 0;
        }
        p->f39C = 0x64;
        if (D_0021EE54.v != 1 && D_00171DB8.fA8[p->f2F10] == 0) p->f39C = 0x96;
        p->f50C = 0.050000004f; p->f4E4 = 0; qzero_r(&p->u150.f150); p->f4F0 = smaller(p->f4F0, 0.050000004f);
        p->f130 = vu0_zero(); p->f130 = vu0_set_z(p->f130, vu0_const_x(0x3E6147AF)); p->f160 = set_z_float(p->f160, vec_z(p->f130));
        if (animate) func_00524030(p, 0x34, 2, 0, -3.0f);
        break;
    case 0x17:
        p->f25D4 = 3; p->f2DDC = 0xD; p->f266C = 0; p->f1DCC = fallRate(p, 22.0f); p->f1DD0 = vu0_lane_z(p->uA0.fA0);
        if (p->f25DC == 4) { p->f1DCC = p->f1D90; p->f1DD0 = p->f1D00; }
        p->f2663 = 1;
        p->f2664 = 1;
        if (p->f2318 == 3) func_005179B0(p);
        if (animate) {
            if (p->f1B4 > 0.07000001f) func_00524030(p, 0x46, 0, 0, 7.0f);
            else func_00524030(p, 0x46, 1, 0, 9.0f);
        }
        if (p->f266D) sendState(p, 0x17);
        break;
    case 0x18:
        p->f25D4 = 3;
        p->f2663 = 1;
        p->f2DDC = 0xD;
        p->f2664 = 1;
        p->f1778 = 0x68;
        if (animate) func_00524030(p, 0x47, 0, 0, 5.0f);
        break;
    case 0x19:
        p->f25D4 = 3;
        p->f2DDC = 0xD;
        p->f2663 = 1;
        p->f2664 = 1;
        if (animate) func_00524030(p, 0x49, 0, 0, 5.0f);
        break;
    case 0x1A:
        p->f25D4 = 3;
        p->f2DDC = 0xD;
        p->f2663 = 1;
        p->f2664 = 1;
        if (animate) func_00524030(p, 0x4A, 0, 0, 5.0f);
        break;
    case 0x78:
        p->f25D4 = 2;
        p->f130 = p->f160;
        p->f2DDC = 0;
        if (animate) func_00524030(p, 0x14, 0, 0, 15.0f);
        break;
    case 0x6:
    case 0x76:
        p->f25D4 = 2;
        p->f2DDC = 0;
        if (p->f25CC == 0x76) p->f25D4 = 0x14;
        p->f1E80 = fallRate(p, 22.0f);
        p->f1E84 = fallRate(p, 7.0f);
        if (p->f25CC == 0x76) {
            if (arg4) {
                s16 kind = p->f2EF0->fBC;
                if (kind == 0x251C || kind == 0x2580 || kind == 0x23F7) p->f2E3C = func_00520E68(p, 0xE, 0x20);
                p->f1E90 = func_00472F10(0.06283186f, 0.08726647f);
                p->f1E94 = func_00472F10(0.06283186f, 0.08726647f);
            } else {
p->f1E80 = 0.0f; p->f25D0 = 8; p->f1E84 = fallRate(p, 7.0f); p->f1E90 = 0.0f; p->f1E94 = 0.0f;
            }
        }
        p->f1778 = 0x68;
        p->f25D0 = 0;
        p->f130 = p->f160;
        if (animate) {
            if (p->f2CC > 1.75f) { func_00524030(p, 0x14, 0, 0, 10.0f); p->f25D0 = 1; }
            else func_00524030(p, 0x14, 0, 0, 8.0f);
        }
        break;
    case 0x8F:
        p->f25D4 = 0x25; p->f2DDC = 0; p->f130 = 0;
        if (animate) func_00524030(p, 0x6F, 0, 0, 6.0f);
        break;
    case 0x8: {
        f32 limit;
        s32 frames = -2;
p->f25D4 = 5; p->f1778 = 0x68; p->f2DDC = 0; limit = speedRate(p, 4.5f);
        if (p->f1B0 > limit) func_0051E7E8(p, limit / p->f1B0);
        p->f2E1C = 0;
        p->f130 = p->u150.f150;
        if (animate) func_00524030(p, 0x6E, 0, 0, frames);
        break;
    }
    case 0x7: case 0x9: case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12:
    case 0x1B: case 0x28: case 0x29: case 0x38: case 0x3F: case 0x67: case 0x69: case 0x70: case 0x83: {
        if (p->f25CC != 0x83 && p->f2EC && (p->f2F0 || p->f2FE < 6)) {
            f32 rise;
            s32 (**check)(Moby *) = func_0046DD08(p->f2EC->fBC, 4, 4);
            if (check && (*check)(p->f2EC) && (rise = vu0_lane_z(p->uA0.fA0) - vu0_lane_z(p->f2EC->u10.f10), D_0021EE54.v != 1 || rise <= 3.0f)) {
                p->f14->f3C(p, 0x83, 1, 0, 1);
                return 0;
            }
        }
        if (p->f438 && p->f3C0 < 12 && (p->f2FC == 0 || p->f2CC < 1.0f)) { p->f14->f3C(p, 0x78, 1, 0, 1); return 0; }
        if (p->f25CC != 0x70 && p->f2F8 == 1 && action != 0xE && action != 0x38 && !D_0021EEAC) {
            p->f14->f3C(p, 0x70, 1, 0, 1);
            return 0;
        }
        if (p->f25D8 == 0x11 && !p->f2E40) p->f2E41++;
        else p->f2E41 = 0;
        if (p->f3AA) {
            p->f25CC = p->f25D8;
            p->f25D0 = oldStep;
            p->f370 = p->f25E0;
            return 0;
        }
        p->f25D4 = 4;
        if (action == 0x28 || action == 0x29 || action == 0x3F) p->f2DDC = 3;
        else p->f2DDC = 0x50;
        if (p->f25CC == 7 || p->f25CC == 0xF || p->f25CC == 0xD || (p->f25CC == 0xB && p->f25DC != 4) || p->f25CC == 0x67) {
            u8 surface = p->f43B;
            func_00513E28(p, surface, 0, 0, 0x1E);
            func_00513E28(p, surface, 1, 0, 0x1E);
        }
        p->f130 = p->f160;
        if (p->f25CC != 0x12 && p->f434 && isBelow(p, p->f2E0 + 0.5f)) func_005153A0(p, 3, 0x10, 0);
        if (p->f25CC == 0x69) func_00520E68(p, 8, 0);
        p->f1D0E = 0; p->f1D00 = vu0_lane_z(p->uA0.fA0); p->f1D0C = 0; p->f1D90 = fallRate(p, 29.7f); p->f1CB8 = -1; p->f1D20 = 0.0f; p->f1D24 = 0; p->f1D0D = 0; p->f1D70 = fallRate(p, 20.0f); p->f1D74 = fallRate(p, 11.0f); p->f1D9A = 0x3A; p->f1D98 = p->f432; p->f1D8A = 0x43; p->f1D80 = 2.5f; p->f1D94 = 0; p->f1D9C = 0; p->f1D9E = 0; p->f1D9F = 0; p->f1D96 = 0; p->f1D84 = 0.5f; p->f1D14 = speedRate(p, 7.25f) * p->f2FC0; p->f1CC8 = 0.0f; p->f1D04 = speedRate(p, 15.009831f); p->f1D10 = speedRate(p, 50.0f); p->f1D0F = 0; p->f2E3E = 0;
        if (p->f25CC == 7 || p->f25CC == 0x67) {
            p->f1D18 = 1.42f; p->f1D1C = 1; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 27.0f; p->f1D40 = 19.0f;
            p->f1D7C = 2.7f; p->f1D78 = 1.42f; p->f1D88 = 0xE;
            p->f1D9C = 1; p->f1D9E = 1; p->f1D9F = 1; p->f1CC8 = p->f1D90 * 1.17f;
        } else if (p->f25CC == 0x83) {
            p->f1D1C = 1; p->f1D28 = 0.6f; p->f1B8 = 0.0f; p->f1D38 = 18.0f; p->f1D3C = 27.0f; p->f1D18 = p->f2E48; p->f1D40 = 19.0f; p->f1D7C = p->f2E48 + 0.5f; p->f1D78 = p->f2E48; p->f1D88 = 0xE; p->f1D8A = 0x14D; p->f1D80 = 300.0f; p->f130 = p->u150.f150 = 0; p->f1D90 = p->f2E4C * 0.00040000002f; p->f1D96 = 0x3E8; p->f1D9A = 0x3E8; p->f1D14 = p->f2FC0 * 0.14000002f; *(vu0_q *)&p->f1784 = 0;
            if (p->f266D && p->f1AE0 != 2) {
                func_004799F8(p->f2EF0, p->f2030);
                func_00479A20(p->f2030, 0x46, 2, 0.0f);
                func_00479A20(p->f2030, 0x23, 4, 0.0f);
                func_00479A20(p->f2030, 0x11, 6, 0.0f);
            }
        } else if (p->f25CC == 0x12) {
            p->f1D18 = 0.1f; p->f1D1C = 2; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 28.0f; p->f1D40 = 14.0f;
            p->f1D7C = 0.2f; p->f1D78 = 0.1f; p->f1D88 = 8; p->f1D9F = 1;
            if (p->f2E14 < 1.25f) {
                p->f1D78 = 1.95f; p->f1D1C = 4; p->f1D7C = 1.98f; p->f1D18 = p->f1D78;
            } else {
                func_00525DE8(p, &p->f130, &p->f130, p->f1D20);
                p->f1D78 = 1.95f; p->f1D1C = 4; p->f1D7C = 1.98f; p->f1D18 = p->f1D78;
            }
            p->f2666 = 1;
        } else if (p->f25CC == 0x38) {
            p->f1D18 = 5.5f; p->f1D1C = 4; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 35.0f; p->f1D40 = 17.5f;
            p->f1D7C = 5.55f; p->f1D78 = 5.5f; p->f1D88 = 2; p->f1D8A = 0x64; p->f1D0F = 1;
            func_00513880(p, 1.0f);
            if (func_005224B0(p, 0x38, 0x64) || p->f2E20 == 0.0f) {
                p->f1F70++;
                if (p->f1F70 > 2 || p->f2E20 == 0.0f) {
                    if (p->f2EF0->f24->f12C) p->f14->f3C(p, 0x7B, 1, 0, 1);
                    else p->f14->f3C(p, 0x39, 1, 0, 1);
                    return 0;
                }
            } else p->f1F70 = 0;
            p->f1D9A = 0x7D; p->f1D90 = fallRate(p, 15.0f); p->f1D8C = 4; p->f1D8E = 3;
        } else if (p->f25CC == 0x69) {
            f32 rise;
            p->f25D4 = 0x19;
            if (isBelowStart(p, p->f2E4)) rise = p->f2E4 - p->f1D00;
            else rise = p->f1D20;
            p->f1D18 = rise + 1.7f; p->f1D1C = 4; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 30.0f; p->f1D40 = 12.0f;
            p->f1D7C = rise + 1.75f; p->f1D78 = rise + 1.7f; p->f1D88 = 0x10; p->f1D0F = 1;
        } else if (p->f25CC == 0x28 || p->f25CC == 0x3F) {
            p->f1D18 = 2.4f;
            if (p->f25CC == 0x3F) p->f1D18 = 1.0f;
            p->f1D1C = 4; p->f1D28 = 0.8f; p->f1D38 = 18.0f; p->f1D3C = 28.0f; p->f1D40 = 14.0f; p->f1D7C = 2.45f; p->f1D78 = 2.4f;
            if (p->f25CC == 0x3F) { p->f1D7C = 1.5f; p->f1D78 = 1.0f; }
            p->f1D88 = 0xE; p->f25D4 = 0xF; p->f1D90 = fallRate(p, 27.0f); p->f504 = 0;
        } else if (p->f25CC == 0x29) {
            p->f1D18 = 2.5f; p->f1D1C = 2; p->f1D28 = 0.8f; p->f1D38 = 18.0f; p->f1D3C = 31.0f; p->f1D40 = 14.0f; p->f1D7C = 2.55f; p->f1D78 = 2.5f; p->f1D88 = 8; p->f25D4 = 0xF; p->f1D90 = fallRate(p, 24.0f); p->f504 = 0;
        } else if (p->f25CC == 9) {
            p->f1D18 = 1.42f; p->f1D1C = 1; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 27.0f; p->f1D40 = 8.5f; p->f1D7C = 2.7f; p->f1D78 = 1.42f; p->f1D88 = 0xE; p->f1D14 = speedRate(p, 7.25f) * p->f2FC0; p->f1D9C = 1; p->f1D9E = 1; p->f1D9F = 1;
        } else if (p->f25CC == 0x70) {
            p->f1D18 = 2.7f; p->f1D1C = 4; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 30.0f; p->f1D40 = 12.0f;
            p->f1D7C = 2.75f; p->f1D78 = 2.7f; p->f1D88 = 4; p->f1D9C = 1; p->f1D0F = 1; p->f1D9E = 0; p->f1D9F = 0;
        } else if (p->f25CC == 0xA) {
            p->f1D18 = 1.9f; p->f1D1C = 4; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 29.0f; p->f1D40 = 10.0f; p->f1D7C = 1.95f; p->f1D78 = 1.9f; p->f1D88 = 0xC; p->f1D90 = fallRate(p, 11.0f); p->f1D9E = 1; p->f1D8A = 0x64; p->f1D9A = 0x4B; p->f1D96 = 0x3A;
        } else if (p->f25CC == 0x10) {
            p->f1D18 = 1.5f; p->f1D1C = 4; p->f1D28 = 0.8f; p->f1D38 = 18.0f; p->f1D3C = 30.0f; p->f1D40 = 11.0f; p->f1D7C = 1.55f; p->f1D78 = 1.5f; p->f1D88 = 1;
            func_00439288(0x14, p->f2F00);
            p->f1D18 = 0.4f; p->f1D78 = 0.4f; p->f1D7C = 0.9f;
            if ((!p->f266D || p->f1AE0 != 2) && p->f1C4 < 0.40000004f) {
                func_004799F8(p->f2EF0, p->f2030);
                func_00479A20(p->f2030, 0x28, 2, 0.0f);
                func_00479A20(p->f2030, 0x14, 4, 0.0f);
                func_00479A20(p->f2030, 10, 6, 0.0f);
            }
            p->f1D9E = 1;
            p->f1CC4 = speedRate(p, 11.5f);
            if (p->f2CC > 1.4f) p->f1CC4 = speedRate(p, 5.7f);
            p->f1D90 = fallRate(p, 8.5f);
            p->f1D70 = fallRate(p, 44.0f);
            p->f1D74 = fallRate(p, 50.0f);
        } else if (p->f25CC == 0x1B) {
            p->f1D18 = 2.0f; p->f1D1C = 2; p->f1D88 = 1; p->f1D28 = 0.85f; p->f1D2C = 0; p->f1D38 = 16.0f; p->f1D3C = 24.0f; p->f1D40 = 7.0f; p->f1D7C = 2.05f; p->f1D78 = 2.0f; p->f1D84 = 1.0f; p->f1D90 = fallRate(p, 25.0f); p->f1D0F = 1; p->f2663 = 1; p->f2664 = 1; p->f1D9E = 1;
        } else if (p->f25CC == 0xD) {
            p->f1D18 = 4.0f; p->f1D1C = 7; p->f1D28 = 0.6f; p->f1D38 = 26.0f; p->f1D3C = 38.0f; p->f1D40 = 18.0f; p->f1D7C = 4.07f; p->f1D78 = 4.0f; p->f1D88 = 0xC;
            func_00439288(0x14, p->f2F00);
            p->f1D80 = 4.5f; p->f1D8A = 0x64; p->f1D14 = speedRate(p, 1.9f) * p->f2FC0; p->f1D96 = 0x1F;
            if ((!p->f266D || p->f1AE0 != 2) && p->f1C4 < 0.40000004f) {
                func_004799F8(p->f2EF0, p->f2030);
                func_00479A20(p->f2030, 0x28, 3, 0.0f);
                func_00479A20(p->f2030, 0x14, 5, 0.0f);
            }
            p->f1D9E = 1;
        } else if (p->f25CC == 0xF) {
            p->f1D18 = 1.65f; p->f1D1C = 7; p->f1D28 = 0.6f; p->f1D38 = 50.0f; p->f1D3C = 64.0f; p->f1D40 = 28.0f; p->f1D7C = 1.7f; p->f1D78 = 1.65f; p->f1D88 = 4; p->f1D80 = 4.5f; p->f1D8A = 0x6C; p->f1D14 = speedRate(p, 3.3f) * p->f2FC0; p->f1D96 = 0x47; p->f388 = 0x3A; p->f1D0D = 1;
            if (D_00171DB8.f0) p->f1CA0 = 0x1C; else p->f1CA0 = 0x1D;
            p->f1CA4 = p->f1CA0 + 0x1E; p->f1CA8 = 29.0f; p->f1CAC = 50.0f; p->f1CB0 = 0x48; p->f1CB4 = D_00220DD0; p->f1D9E = 1;
        } else if (p->f25CC == 0xE) {
            f32 height = 0.7f;
            if (p->f2CC < 2.0f) height = (2.5f - p->f2CC) * 0.5f + 0.7f;
            p->f1D18 = height; p->f1D1C = -1; p->f1D28 = 0.6f; p->f1D38 = 16.0f; p->f1D3C = 30.0f; p->f1D40 = 22.0f; p->f1D7C = height + 0.05f; p->f1D78 = height; p->f1D88 = 0xC; p->f1D84 = 1.0f; p->f1D14 = p->f2FC0 * 0.095000006f; p->f1D96 = 0x19;
        } else if (p->f25CC == 0xB) {
            p->f1D18 = 3.2f; p->f1D1C = 1; p->f1D28 = 0.6f; p->f1D38 = 18.0f; p->f1D3C = 30.0f; p->f1D40 = 22.0f; p->f1D7C = 3.25f; p->f1D78 = 3.2f; p->f1D88 = 0xC; p->f1D80 = 4.5f; p->f1D9A = 0x2A; p->f1D84 = 1.0f; p->f1D0F = 1;
            p->f1D34 = func_00516860(p, 8);
            p->f1CF0 = p->f20;
            p->f1D44 = func_00522270(p);
            p->f1D30 = p->f17A0;
            p->f1CE0 = p->f1790;
            if (p->f1B4 > 0.030000001f) p->f1D48 = p->f1B4;
            else p->f1D48 = 0.0f;
            p->f1D4C = 0.0f;
            p->f1D9C = 1;
            if (STRAFING(p) && p->f2E08 > 0.3f) {
                func_0051C2E8(p, 0, p->f1780);
                p->f1D30 = p->f17A0;
                p->f1CE0 = p->f5E0;
                p->f1D4C = 0.10000001f;
                p->f1D9D = 1;
            } else p->f1D9D = 0;
            p->f1D9E = 1;
        }
        if (p->f1D80 == 0.0f) p->f1D80 = p->f1D18 * 1.5f;
        if (animate) {
            if (p->f25CC == 7 || p->f25CC == 0x67) func_00524030(p, 0xE, 1, 0, -4.0f);
            else if (p->f25CC == 0x70) func_00524030(p, 0xE, 0, 0, 4.0f);
            else if (p->f25CC == 0x83) func_00524030(p, 0xE, 0, 0, 4.0f);
            else if (p->f25CC == 0x12) func_00524030(p, 0x1A, 1, 0, -4.0f);
            else if (p->f25CC == 0x38) func_00524030(p, 0x38, 0, 0, 3.0f);
            else if (p->f25CC == 0x69) func_00524030(p, 0xE, 0, 0, 4.0f);
            else if (p->f25CC == 0x28) func_00524030(p, 0x6D, 5, 0, 4.0f);
            else if (p->f25CC == 0x3F) func_00524030(p, 0x6D, 5, 0, 4.0f);
            else if (p->f25CC == 0x29) {
                s32 seq = 0x11;
                if (vu0_read_x(dot(({ vu0_q unit; unit = vu0_sub_xyz(p->f440, p->f480); vu0_normalize(&unit); unit; }), p->f2EF0->fD0)) < 0.0f) seq = 0x12;
                func_00524030(p, seq, 0, 0, 4.0f);
            } else if (p->f25CC == 9) {
                s32 frame = p->f658;
                s32 seq = 0xC;
                if (moby->f54 == 7 || moby->f54 == 0x56) seq = D_003D38B8[frame];
                func_00524030(p, seq, 0, 0, 4.0f);
            } else if (p->f25CC == 0xA) func_00524030(p, 0x71, 0, 0, 4.0f);
            else if (p->f25CC == 0x10) {
                if (p->f25DC == 4 || (p->f25D8 == 4 && p->f370 < 6)) {
                    func_00524030(p, 0x16, 0, 0, 7.0f);
                    p->f1D1C += 2;
                } else func_00524030(p, 0x16, 0, 0, 4.0f);
            } else if (p->f25CC == 0x1B) func_00524030(p, 0x48, 2, 0, 2.0f);
            else if (p->f25CC == 0xD) func_00524030(p, 0x70, 0, 0, 4.0f);
            else if (p->f25CC == 0xE) {
                if (func_00522270(p) == -1) func_00524030(p, 0x10, 3, 0, 6.0f);
                else func_00524030(p, 0xF, 3, 0, 6.0f);
                p->f640 = 0.96000004f;
            } else if (p->f25CC == 0xF) func_00524030(p, 0x72, 0, 0, 4.0f);
            else if (p->f25CC == 0xB) {
                s32 seq = p->f1D44 + 0x11;
                if (p->f25DC == 4) { func_00524030(p, seq, 1, 0, 3.0f); p->f1D1C = 1; }
                else func_00524030(p, seq, 0, 0, 4.0f);
            }
        }
        break;
    }
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x85: case 0x91:
        p->f25D4 = 6;
        if (action != 0x85) p->f2DDC = 0;
        p->f1844 = 1.0f;
        p->f1838 = 0;
        p->f1834 = 0;
        p->f184E = 0;
        switch (p->f25CC) {
        case 0x14:
            { if (D_001F7750[11].count < 0xFFFF) D_001F7750[11].count++; recordUse2(&D_001F7750[11]); }
            p->f2DDC = 0x50;
            p->f184C = 4;
            p->f26A4 = 0;
            func_0051FFF8(p, 8.0f, 1.0471976f, -1.0f);
            p->f1850 = 0;
            if (animate) {
                Moby *item;
                s32 frames = 9;
                s32 frame = 4;
                if (p->f25D8 == 0xB) frames = p->f25E0 < 0x23 ? 0xE : 9;
                if (p->f266D) {
                    if (D_0021EE54.v == 1) func_00523B20(p, 8, -1, -1, 0, NULL);
                    else if (p->f2318 == 0xF) func_00549560(p->f26E4, 0xF, 1);
                }
                func_00524030(p, 0x2B, frame, 0, frames);
                item = heldItem(p);
                if (func_0051BF70(p, item)) func_00474148(item, 10, frames + 2, frame);
            }
            break;
        case 0x15:
            p->f184C = 3;
            p->f26A4 = 0;
            func_0051FFF8(p, 14.0f, 0.5235988f, -1.0f);
            p->f185C = p->f185C == 0;
            if (STRAFING(p)) { p->f1838 = 1; p->f183C = p->fB8; }
            if (animate) {
                s32 frames = p->f2EF0->f54 == 0x2D ? 2 : 4;
                if (p->f25D8 == 1 && !p->f2ECE) frames = 0xE;
                func_00524030(p, 0x2D, 0, 0, frames);
            }
            break;
        case 0x85:
            p->f184C = 3;
            if (animate) {
                s32 frames = p->f2EF0->f54 == 0x2D ? 2 : 8;
                if (p->f25D8 == 1) frames = 0xE;
                func_00524030(p, 0x2D, 0, 0, frames);
            }
            break;
        case 0x13: {
            s32 step = 0;
            AttackData *attack;
            p->f26A4 = 0;
            if (p->f2318 == 0xF) break;
            attack = &D_003D3A68[p->f184C];
            if (((p->f25D8 == 0x13 || p->f25D8 == 0x91) && p->f658 < attack->f8) ||
                ((p->f25E4 == 0x13 || p->f25E4 == 0x91) && p->f370 + p->f25E0 < 22)) step = (attack->f4 + 1) % 3;
            p->f184C = step;
            func_0051FFF8(p, 5.0f, 0.7853982f, 0.7853982f);
            if (animate) {
                Moby *item;
                s32 frame, frames;
                if (step == 0) {
                    if (p->f266D && D_0021EE54.v == 1) func_00523B20(p, 8, -1, -1, 0, NULL);
                    frame = 3;
                    frames = 4;
                } else if (step == 1) {
                    if (p->f266D && D_0021EE54.v == 1) func_00523B20(p, 8, -1, -1, 0, NULL);
                    frame = 2;
                    frames = 6;
                } else {
                    if (p->f266D && D_0021EE54.v == 1) func_00523B20(p, 8, -1, -1, 0, NULL);
                    frame = 4;
                    frames = 6;
                }
                if (p->f1838 && step < 2) frames += (s32)(aimOffset(p) * 1.5f);
                frame /= 2;
                if (step != 2) func_00524030(p, step + 0x28, frame, 0, frames);
                else func_00524030(p, 0x2A, frame, 0, frames);
                item = heldItem(p);
                if (func_0051BF70(p, item)) func_00474148(item, step + 3, frames, frame);
            }
            break;
        }
        case 0x91: {
            s32 step;
            AttackData *attack;
            p->f26A4 = 0; attack = &D_003D3A68[p->f184C]; step = 1;
            if (((p->f25D8 == 0x13 || p->f25D8 == 0x91) && p->f658 < attack->f8) ||
                ((p->f25E4 == 0x13 || p->f25E4 == 0x91) && p->f370 + p->f25E0 < 22) ||
                (p->f25D8 == 0x91 && attack->f4 == 2)) step = (attack->f4 + 1) % 4;
            if (D_0021EE54.v != 1) step = 3;
            if (step == 2 && p->f2310 < 10) step = 3;
            p->f184C = step + 7;
            if (D_0021EE54.v != 1 || p->f25D8 != 0x91) func_0051FFF8(p, 5.0f, 0.7853982f, 0.7853982f);
            if (animate) {
                s32 frame, frames;
                if (step == 0) {
                    if (p->f266D) func_00523B20(p, 8, -1, -1, 0, NULL);
                    frame = 30;
                    frames = 4;
                } else if (step == 1) {
                    if (p->f266D) func_00523B20(p, 8, -1, -1, 0, NULL);
                    frame = 10;
                    frames = 4;
                } else if (step == 2) {
                    frame = 4;
                    frames = 6;
                } else {
                    if (p->f266D) func_00523B20(p, 8, -1, -1, 0, NULL);
                    frame = 4;
                    frames = 4;
                }
                if (p->f1838 && step < 2) frames += (s32)(aimOffset(p) * 1.5f);
                if (step == 0) func_004E2EF0(0, 0, p->f22F0);
                else if (step == 1) func_004E2EF0(1, 0, p->f22F0);
                else if (step == 3) func_004E2EF0(2, 0, p->f22F0);
                frame /= 2;
                if (step != 2 && step != 3) func_00524030(p, step + 0x2F, frame, 0, frames);
                else if (step == 2) func_00524030(p, 0x32, frame, 0, 12.0f);
                else func_00524030(p, 0x33, frame, 0, frames);
            }
            break;
        }
        }
        break;
    case 0x6F: {
        s32 step;
        p->f25D4 = 6;
        p->f184E = 0;
        if (p->f25D8 == 0x6F) p->f184C = D_003D3A68[p->f184C].f4 == 0 ? 6 : 5;
        else p->f184C = 5;
        step = D_003D3A68[p->f184C].f4;
        if (animate) {
            Moby *item;
            s32 frame = step == 0;
            func_00524030(p, step + 0x28, frame, 0, 4.0f);
            item = heldItem(p);
            if (func_0051BF70(p, item)) func_00474148(item, step + 12, 4, frame);
        }
        break;
    }
    case 0x2A:
        p->f25D4 = 0xF;
        p->f184E = 0;
        if (p->f25D8 == 0x2A) p->f184C = p->f184C == 0;
        else p->f184C = 0;
        if (animate) {
            Moby *item;
            s32 frame = 0;
            func_00524030(p, p->f184C + 0x6A, frame, 0, 3.0f);
            item = heldItem(p);
            if (func_0051BF70(p, item)) func_00474148(item, p->f184C + 12, 3, frame);
        }
        break;
    case 0x79:
        p->f25D4 = 10;
        p->f2DDC = 0;
        p->f1840 = func_00454328(p->fB8, 3.1415927f);
        p->f1820 = vu0_scale_xyz(p->f20, vu0_const_x(0xBF800000));
        func_00439288(0x1B, p->f2F00);
        p->f1784 = speedRate(p, 9.0f);
        if (animate) {
            func_00524030(p, 0x2C, 5, 8, 7.0f);
            func_00526B08(p);
        }
        break;
    case 0x16: {
        DamageRecord *damage;
        s32 oldMode = p->f2DDC;
        p->f2DDC = 0;
        p->f25D4 = 7;
        func_0051E7E8(p, 5.0f);
        func_00439288(0x12, p->f2F00);
        if (p->f25D8 == 0x1D || p->f25D8 == 1 || p->f1AE0 == 2) {
            if (p->f3DA == 0) p->f3DA = 0xF;
            if (p->f25D8 == 0x1D || p->f25D8 == 1) { p->f2DDC = oldMode; p->f2ED0 = 1; }
        }
        p->f3D2 = 0x25;
        p->f130 = p->f160;
        p->f130 = func_004FF0F0(p->f130, 0.14000002f);
        damage = mobyDamage(p->f2EF0, 1, 0);
        if (damage) func_00513880(p, damage->f2C);
        else func_00513880(p, 0.0f);
        p->f39C = 0x27;
        if (D_0021EE54.v != 1 && D_00171DB8.fA8[p->f2F10] == 0) p->f39C = 0x3A;
        if (animate) {
            func_00524030(p, 0x34, 3, 0x18, -3.0f);
            func_00526B08(p);
        }
        break;
    }
    case 0x8E: {
        f32 ground;
        ground = func_004748C0(p->uA0.fA0, 0, 0, 0.5f, 32.0f) + 0.005f;
        p->uA0.fA0 = set_z_float(p->uA0.fA0, ground); p->f25D4 = 0x14; p->f2DDC = 0;
        func_0051E7E8(p, 0.5f);
        p->f3A0 = 10000; p->f2664 = 1;
        func_00439288(0x12, p->f2F00);
        p->f2E20 = 0.0f; p->f39C = 0x27;
        if (D_0021EE54.v != 1 && D_00171DB8.fA8[p->f2F10] == 0) p->f39C = 0x3A;
        if (animate) func_00524030(p, 0x35, 1, 0, -3.0f);
        break;
    }
    case 0x68:
        p->f25D4 = 0x19;
        p->f2DDC = 0;
        p->f1F70++;
        func_00520E68(p, 7, 0);
        p->f1778 = 0x68;
        p->f1780 = 0.0f;
        p->f1784 = 0.0f;
        p->f360 = 0;
        if (animate) func_00524030(p, 0x39, 0, 0, 7.0f);
        break;
    case 0x7B:
        p->f25D4 = 0x14; p->f3A0 = 10000; p->f2E4 = p->f2C8; p->f2DDC = 0; p->f2E20 = 0.0f;
        func_00520E68(p, 7, 0);
        if (animate) func_00524030(p, 0x39, 0, 0, 7.0f);
        break;
    case 0x92:
        p->f25D4 = 0x14;
        p->f2DDC = 0;
        func_00513880(p, p->f2F24 * 0.1f);
        if (D_00171DB8.fA8[p->f2F10] == 2) func_005268D8(p, 1);
        p->f130 = *(vu0_q *)D_L00_00222390;
        if (p->f25CC != 0x7B) p->f3B2 = 0x21;
        if (D_0021EE54.v != 1) func_00520E68(p, 0x29, 0x10);
        else func_00520E68(p, 0x3A, 0x10);
        if (animate) func_00524030(p, 0, 0, 0, 7.0f);
        break;
    case 0x1C:
        p->f25D4 = 9;
        p->f2DDC = 0;
        p->f2664 = 1;
        func_00524030(p, func_00513728(p, 0), 0, 0, 8.0f);
        break;
    case 0x1D:
        p->f2DDC = 0x51;
        p->f25D4 = 0;
        if (p->f25DC == 0xC) p->f2ECD = 1;
        if (!p->f2ECD && p->f2EF0->f54 != func_00513728(p, 0)) func_00524030(p, func_00513728(p, 0), 0, 0, 4.0f);
        break;
    case 0x1E:
        p->f25D4 = 9;
        p->f2DDC = 0;
        func_00524030(p, func_00513728(p, 0), 0, 0, 8.0f);
        break;
    case 0x71:
        p->f2DDC = 0; p->f25D4 = 9; p->f2666 = 1; p->f2672 = 1; p->f226 = 0; p->f2664 = 1; p->f20C = 0; p->f2E50 = 0;
        func_00479E28(&p->f2180);
        func_005179B0(p);
        if (animate) func_00524030(p, func_00513728(p, 0), 0, 0, 8.0f);
        break;
    case 0x31:
        p->f25D4 = 9; p->f2666 = 1; p->f2672 = 1; p->f2664 = 1; p->f226 = 0; p->f20C = 0; p->f2E50 = 0;
        func_00479E28(&p->f2180);
        if (p->f22F0 && p->f22F0->fBC == 0x1096 && p->f2318 == 5) {
            s32 *vars = (s32 *)p->f22F0->fAC;
            if (vars[8] >= 0) func_00461A80(vars[8]);
            vars[8] = -1;
        }
        if (animate) {
            if (func_005283B8(p) && D_0021EE54.v != 1) func_00524030(p, 0x23, 0, 0, 8.0f);
            else func_00524030(p, 0x24, 0, 0, -1.0f);
        }
        break;
    case 0x98:
        p->f25D4 = 9;
        if (D_0021EE54.v == 1) p->f2666 = 1;
        p->f266B = 1; p->f2672 = 1; p->f2664 = 1;
        func_00479E28(&p->f2180);
        if (animate) func_00524030(p, 0x4C, 0, 0, 9.0f);
        break;
    case 0x37: {
        Moby *item;
        s32 frame = 2;
        if (D_0021EE54.v == 0 && D_0021EE58 == 0 && (D_0021DE98 != 1 || D_0021F218 != 0x25)) func_0045E168(0x2930, 0x2A7, 2);
        p->f2666 = 1; p->f25D4 = 9; p->f2664 = 1;
        func_00524030(p, 0x1B, frame, 0, 7.0f);
        item = p->f22F0;
        if (func_0051BF70(p, item)) func_00474148(item, 11, 11, frame);
        break;
    }
    case 0x62:
    case 0x63:
        p->f25D4 = 0x18;
        p->f2664 = 1;
        func_00479E28(&p->f2180);
        func_005179B0(p);
        if (animate) func_00524030(p, func_00513728(p, 0), 0, 0, -1.0f);
        break;
    }
    if (D_00171DB8.fA8[p->f2F10] == 2) {
        if (p->f25D4 == 0x14) {
            if (p->f1AE0 == 2) {
                p->f1A94 = smaller(p->f1A94, 1.5f);
                func_005268D8(p, 1);
            }
        } else if (p->f1AE0 != 2) func_005268D8(p, 2);
    }
    if (old2666 && !p->f2666) p->f26BC = 1;
    if (old266C && !p->f266C) p->f26BC = 1;
    if (p->f2EE8) p->f26BC = 0;
    if (p->f2F8 == 0 && p->f2368 == 0x12 && p->f26A8) p->f26C0 = 1;
    if (p->f25D4 == 0x14 || p->f25CC == 0x7A) {
        p->f266C = 0;
        if (p->f266D && p->f25CC != 0x99) sendAction(p);
        func_005179B0(p);
        p->f2664 = 1;
        {
            Moby *target = p->f2EC;
            if (target && target->fBC == 0x206B && func_0054BDF8(p->f26E4, target)) func_0054BDD8(p->f26E4, target);
            else if (p->f2F54 && func_0054BDF8(p->f26E4, p->f2F54) && p->f25CC != 0x23 && p->f25CC != 0x24) {
                func_0054BDD8(p->f26E4, p->f2F54);
                p->f2F54 = NULL;
            }
        }
    }
    if (!func_00516810(p) || p->f25D4 == 0x12) {
        if (needsReset(p)) p->f2EFC->f460 = 0;
    }
    if (p->f25D4 != p->f25DC) func_00514048(p);
    p->f370 = 0;
    p->f378 = 0;
    if (p->f25D4 != p->f25DC) p->f374 = 0;
    p->f37C = 0;
    return 1;
}
