/* cflags: -mvu0-use-vf0-vf6 -ffast-math @divpad -Wa,-mips4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* vu0_ones, written here as in the US function: the vector lives on the stack in the disc, behind three addresses that gcse
 * saves with it. gcse numbers them by a hash of the asm's text, file and line, and vu0.h's own line comes in front of the
 * three. This text in this file comes behind them down to line 43. */
static __inline__ vu0_q ones_here(void) {
    vu0_q v;
    __asm__("vmaxw %0,vf0,vf0w" : "=j"(v));
    return v;
}

typedef struct Hero Hero;
typedef struct { u8 f0; } TypeL;
typedef struct { char (*f0)[0x80]; } TypeH;
typedef struct { s32 f0; } TypeI;
typedef struct { f32 f0; } TypeJ;
typedef struct Moby Moby;
typedef union { vu0_q q; f32 f[4]; } Vec;
typedef struct {
    u8 pad0[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*get_player_index)(Hero *);
    s32 (*f50)(Hero *);
} HeroMethods;
typedef struct { u8 pad0[0x74]; s32 f74; } TypeAnim;
struct Moby {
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
    u8 anim_id;
    u8 f55;
    u8 pad56[0x66];
    s16 fBC;
    u8 fBE;
};
typedef struct { u8 pad0[0x1A0]; s32 f1A0; s32 f1A4; u8 pad1A8[0x18]; s32 f1C0; s32 f1C4; u8 pad1C8[0xC]; s32 f1D4; } TypePad;
typedef struct {
    Moby *moby;
    Moby *second_moby;
    u8 pad8[8];
    s32 button_mask;
    u8 pad14[5];
    s8 f19;
    u8 f1A;
    u8 pad1B;
    u8 f1C;
    u8 pad1D[7];
    s32 f24;
    s32 item_id;
    u8 pad2C[0x24];
} HeroGadgetSlot;
typedef struct { s32 f0; s32 f4; f32 f8; s32 fC; } Type5;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C[4]; } AttackTiming;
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

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x8];
    vu0_q f20;
    u8 pad30[0x10];
    vu0_q f40;
    u8 pad50[0x50];
    Vec position;
    Vec rotation;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0x30];
    Vec velocity;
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
    f32 ground_distance;
    u8 pad2D0[0x14];
    f32 f2E4;
    s32 f2E8;
    s32 f2EC;
    s32 f2F0;
    u8 pad2F4[0x4];
    s16 f2F8;
    s16 f2FA;
    s16 f2FC;
    s16 airborne_frames;
    u8 pad300[0x70];
    s32 state_frames;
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
    s32 anim_flags;
    s32 f64C;
    u8 pad650[0x8];
    f32 anim_frame;
    u8 pad65C[0x36C];
    f32 f9C8;
    u8 pad9CC[0xA8];
    f32 fA74;
    f32 fA78;
    u8 padA7C[0xD04];
    f32 f1780;
    f32 f1784;
    u8 pad1788[0x18];
    f32 stick_angle;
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
    Moby *f1F10;
    u8 pad1F14[0x8];
    s32 f1F1C;
    u8 pad1F20[0x50];
    s32 f1F70;
    u8 pad1F74[0x37C];
    HeroGadgetSlot gadgets[6];
    u8 pad24D0[0xF4];
    f32 f25C4;
    u8 pad25C8[0x4];
    u32 state;
    s32 sub_state;
    s32 state_type;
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
    u8 is_local;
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
    f32 stick_magnitude;
    u8 pad2E0C[0x8];
    f32 f2E14;
    u8 pad2E18[0x8];
    f32 health;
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
    Moby *moby;
    u8 pad2EF4[0x8];
    Type8 *f2EFC;
    TypePad *pad;
    u8 pad2F04[0xC];
    s32 player_index;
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
    Moby *f31E0;
};

extern TypeI is_online_game;
extern s32 D_0021EE58, current_level, D_L00_002223C4, D_0021EEA8, D_0021EEAC, current_challenge_index, D_L01_0021EC5C, D_0021F224, D_0021DE3C;
extern s32 D_00354694[];
extern u8 D_0021DEC4;
extern f32 level_death_height;
extern TypeJ seconds_per_frame, seconds_per_frame_squared;
extern TypeE *match_rules;
extern char D_00220DE8[], D_00220DF8[], D_003392F8[][0x80];
extern s32 D_00220C60[2];
extern s32 D_00220C64;
extern u8 D_0047F4F0[], D_0047F538[];
extern TypeA D_003D7DC8[];
extern AttackTiming hero_attack_timings[];
extern TypeB D_003D3898;
extern TypeC D_00171DB8;
extern TypeF D_L00_00346950;
extern TypeG level_asset_load;
extern Hero *hero_list[];
extern Moby *D_00239858[];
extern s8 D_003D74B8[];

s32 libc_sprintf(char *, const char *, ...);
void func_001633C8(s32);
s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
s32 func_004426C8(vu0_q *, f32, s32, s32);
void func_00449B28(s32, s32);
s32 func_00453CE8(void *);
s32 timer_tick_short(s16 *);
f32 func_00454328(f32, f32);
f32 func_00454370(f32, f32);
f32 angle_distance(f32, f32);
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
Moby *func_00476F70(void *);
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
vu0_q vector_limit_length(vu0_q, f32);
Hero *func_00511CC0(s32);
s32 func_00513728(void *, s32);
void hero_take_damage(void *, f32);
void func_00513DE0(void *);
void func_00513E28(void *, s32, s32, s32, s32);
void func_00514048(void *);
void func_005146F8(void *, f32, f32, f32, f32);
void func_005153A0(void *, s32, s32, s32);
s32 hero_check_obstacle_ahead(void *, f32 *, f32, f32);
s32 hero_find_ledge(void *, void *, void *, s32);
s32 hero_find_rail(void *, vu0_q, s32 *, void *, s32 *, s32 *, s32 *, s32, s32, s32);
s32 func_005167E8(void *);
void func_005179B0(void *);
s32 hero_handle_hit(void *, s32);
void func_0051AA80(void *, s32);
void hero_respawn(void *);
void func_0051B910(void *);
s32 func_0051BFA8(void *, f32);
s32 func_0051C2B0(void *, f32);
void hero_read_stick_movement(void *, s32, f32);
void func_0051E7E8(void *, f32);
s32 hero_play_sound(void *, s32, s32);
void func_00520E90(void *, s32);
void hero_teleport(void *, void *, void *, s32, s32, s32, s32, s32);
void hero_throw_held_item(void *);
s32 func_00522238(void *);
s32 func_00522270(void *);
s32 func_005228E0(void *, s32, s32);
void func_005229D8(void *);
s32 func_005230A8(void *, s32 *);
void func_00523310(void *);
s32 func_00523578(void *);
s32 func_00523630(void *);
s32 func_005237C8(void *);
void hero_update_target(void *);
void func_00523DF0(void *, s32);
void func_00523E68(void *);
void hero_set_anim(void *, s32, s32, s32, f32);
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

static __inline__ s64 riding(Hero *o) {
    s64 r = 0;
    if (o != NULL && o->state != 0x9B && o->f2F28 != NULL) {
        { s32 b = o->f2F28->f4 != NULL; r = b; }
    }
    return r & 0xFF;
}

static __inline__ s64 strafing(Hero *o) {
    s64 r = 0;
    if (o->state == 1 || o->state == 0x1D || o->f2ECE != 0 || o->f2ED0 != 0) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 below_floor(Hero *o, vu0_q pos) {
    s64 r = 0;
    if (vec_z(pos) < level_death_height && o->ground_distance > 2.0f && o->f266E == 0 && o->state != 0x76 && o->state != 0x99 && o->state != 0x7E && o->state != 0x7A) {
        { s32 b = o->state != 0x31; r = b; }
    }
    return r & 0xFF;
}

static __inline__ s32 firing(Hero *o) {
    s32 r = 0;
    if (o->f265A != 0 && o->f2658 != 0) {
        { s32 b = o->moby->anim_id == o->f2DD4; r = b; }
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

static __inline__ s32 blocked(Hero *o) {
    s32 r = 0;
    f32 moved = len_xyz(o->f150.q);
    if (moved < len_xyz(o->velocity.q) * 0.75f || hero_check_obstacle_ahead(o, NULL, 1.0f, 1.25f) != 0) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 stalled(Hero *o) {
    s64 r = 0;
    if (o->f1D0C == 0 && (o->state == 0xA || o->state == 0x10) && o->f218 < 0.9f && o->f226 != 0 && len_xyz(o->velocity.q) > 0.14000002f
        && len_xyz(o->f150.q) < len_xyz(o->velocity.q) * 0.5f && o->f1DC8 == 0 && o->ground_distance < 2.0f) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 fell(Hero *o, s32 frames) {
    s64 r = 0;
    if (vu0_lane_z(o->position.q) < o->f2E4 - 1.2f || o->state_frames >= frames) {
        r = 1;
    }
    return r & 0xFF;
}

static __inline__ s64 sank(Hero *o, vu0_q pos, s32 frames) {
    s64 r = 0;
    if (vec_z(pos) < o->f2E4 - 1.2f || o->state_frames >= frames) {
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

static __inline__ u8 is_mine(Hero *o) {
    return o->is_local;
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
void func_00535F90(Hero *o) __attribute__((register_precision(s2, 128)));

/* The hero's per-frame state transitions: checks the ways out of the current movement state
   (input, timers, animation end, falling, death) and changes to the next state. */
void func_00535F90(Hero *hero) {
    Moby *hero_moby;
    s32 previous_state_type;
    s32 previous_sub_state;
    s32 previous_anim;

    hero_moby = hero->moby;
    previous_state_type = hero->state_type;
    previous_sub_state = hero->sub_state;
    previous_anim = hero_moby->anim_id;
    if (hero_handle_hit(hero, 1) != 0) {
        goto end;
    }
    hero_update_target(hero);
    if (hero->health <= 0.0f) {
        if (hero->is_local != 0 || !riding(hero) || hero->f2F28->f4->f44 <= 0.0f) {
            if (hero->state < 3 || hero->state == 0x7D || hero->state == 0x37 || hero->state == 0x1D || hero->state == 7 || hero->state == 0xB || hero->state == 0x11 || hero->state == 0x12 || hero->state == 0x17 || hero->state == 0x18 || hero->state == 0x13 || hero->state == 0x91 || hero->state == 0x95 || hero->state == 0x96 || hero->state == 0x97 || hero->state == 0x2B) {
                hero->methods->set_state(hero, 0x39, 1, 0, 1);
                goto end;
            }
        }
    }
    if (func_0053C920__pal(hero) != 0) {
        goto end;
    }
    if (is_online_game.f0 != 1) {
        if (func_0053D788(hero) != 0) {
            goto end;
        }
        if (func_0053DBB0(hero) != 0) {
            goto end;
        }
    }
    if ((hero->pad->f1A4 & func_004913B8(0x10, 0)) || (hero->pad->f1C4 & func_004913B8(0x10, 0))) {
        if (hero->gadgets[0].f1C != 2 && D_003D7DC8[hero->player_index].f0 == 0 && D_L00_002223C4 >= 8 && !strafing(hero) && hero->state_type != 0x14 && hero->f266C == 0
            && (hero->f2664 == 0 || hero->f38A != 0) && (hero->f2666 == 0 || hero->f38A != 0)) {
            hero->f2ED8 = 0x12C;
        }
    }
    if (below_floor(hero, hero->position.q)) {
        if (current_level % 20 == 5) {
            hero->methods->set_state(hero, 0x7A, 1, 0, 1);
        } else {
            hero->methods->set_state(hero, 0x76, 1, 0, 1);
        }
        goto end;
    }
    switch (hero->state) {
    case 0x0: {
        s32 loose;
        s32 now;
        s32 go;
        s32 turned;

        if (hero->f2EE0 == 0) {
            func_00535E60(hero);
        }
        loose = 1;
        hero->f5F6 = 0;
        if (hero->gadgets[3].f24 == 2) {
            if (hero->gadgets[3].moby != NULL && (hero->gadgets[3].moby->f55 & 2) && hero->gadgets[3].moby->anim_id != 1) {
                func_00474148(hero->gadgets[3].moby, 1, 6, 0.0f);
            }
            if (hero->gadgets[3].second_moby != NULL && (hero->gadgets[3].second_moby->f55 & 2) && hero->gadgets[3].second_moby->anim_id != 1) {
                func_00474148(hero->gadgets[3].second_moby, 1, 6, 0.0f);
            }
        }
        if (hero->gadgets[0].item_id == 5) {
            loose = 0;
        }
        now = hero_moby->anim_id;
        if (now == func_00513728(hero, 0) && loose) {
            s32 pick;
            if (func_005230A8(hero, &pick) != 0) {
                Type5 *row;
                hero->f3CA = 0x64;
                hero->f2DD0 = pick;
                row = &hero->f2D78[pick];
                row->fC = row->f8 * 50.0f;
                hero_set_anim(hero, row->f0, 0, 0, 10.0f);
            }
        } else if (hero->anim_flags & 2) {
            if (!firing(hero)) {
                hero->f265A = 0;
                if (hero->moby->anim_id == hero->f2DD4) {
                    if (hero->gadgets[0].item_id == 3) {
                        hero_set_anim(hero, 0x3E, 0, 0, -2.0f);
                        func_00474148(hero->gadgets[0].moby, 4, -2, 0.0f);
                    } else {
                        hero_set_anim(hero, func_00513728(hero, 0), 0, 0, -2.0f);
                    }
                } else {
                    hero_set_anim(hero, func_00513728(hero, 0), 0, 0, -2.0f);
                }
            }
        }
        if (hero->state_frames >= 0x9) {
            Moby *item = hero->gadgets[3].second_moby;
            if (item != NULL && item->anim_id == 1 && func_00453CE8(&hero->f265C) != 0 && hero->fA78 < 0.55850536f && hero->fA74 < 0.34906584f && hero->gadgets[3].f24 == 2) {
                hero->f265C = func_00472E70(0x5C, 0xE1);
                func_00523E68(hero);
            }
        }
        if (hero->f265A != 0 && hero->f64C == 0 && hero->f2658 != 0 && hero->f2660 == 0) {
            s32 item = -1;
            if (hero->gadgets[0].f24 == 2) {
                item = hero->gadgets[0].item_id;
            }
            if (item != hero->f2DD8) {
                func_005179B0(hero);
            } else {
                s16 a = func_0054A290__pal(item, 0)->f30;
                if (hero->moby->anim_id != a) {
                    hero->f2DD4 = a;
                    hero_set_anim(hero, a, 0, 0, -4.0f);
                }
            }
        }
        hero_read_stick_movement(hero, 0, 1.0f);
        if (hero->f438 != 0 && hero->f2FC == 0) {
            hero->methods->set_state(hero, 0x78, 1, 0, 1);
            break;
        }
        if (hero->airborne_frames >= 4 && hero->ground_distance > 0.4f) {
            if (hero->f25D8 != 8 || hero->state_frames >= 0xC) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            }
            break;
        }
        if (hero->f3BA != 0) {
            break;
        }
        if (is_online_game.f0 == 1) {
            s32 mask = D_00171DB8.fA8[hero->player_index] == 0 ? 4 : 1;
            if ((func_004902C0(hero->pad) & mask) && hero->state != 1 && hero->state != 0x1D) {
                if (func_004902C0(hero->pad) & 0x20) {
                    if (hero->f2EE0 == 0) {
                        func_00535C38(hero);
                    }
                    hero->f2EE0 = 4;
                    if (hero->is_local != 0) {
                        func_00497808(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x95, 1, 0, 1);
                    break;
                }
                if (func_004902C0(hero->pad) & 0x10) {
                    if (hero->f2EE0 == 0) {
                        func_00535C38(hero);
                    }
                    hero->f2EE0 = 4;
                    if (hero->is_local != 0) {
                        func_00497808(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x96, 1, 0, 1);
                    break;
                }
                if (func_004902C0(hero->pad) & 0x40) {
                    if (hero->f2EE0 == 0) {
                        func_00535C38(hero);
                    }
                    hero->f2EE0 = 4;
                    if (hero->is_local != 0) {
                        func_00497808(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        {
            s32 ok = 1;
            if (hero->f25D8 == 1 || hero->f25D8 == 0x1D) {
                if (hero->state_frames <= 3) {
                    ok = 0;
                }
            }
            if (ok && hero->f2F8 != 1) {
                if (func_005228E0(hero, hero->f3BC != 0 ? 1 : 6, 0) != 0) {
                    break;
                }
            }
        }
        if (hero->f2F8 == 1 && D_0021EEAC == 0 && func_00490330(func_004913B8(0x40, hero->player_index), 6, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x70, 1, 0, 1);
            break;
        }
        func_004913B8(8, hero->player_index);
        if (hero->f4AC != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        go = 1;
        if ((hero->f25D8 == 1 || hero->f25D8 == 0x1D) && hero->state_frames < 0x14 && hero->f2F8 != 1) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (angle_distance(hero->stick_angle, hero->f2CE8) > 1.2217305f && dist_xyz(&hero->position.q, &hero->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051BFA8(hero, 0.17453292f);
        if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
            u8 side = hero->f43B;
            func_00513E28(hero, side, 0, 0, 0x1E);
            func_00513E28(hero, side, 1, 0, 0x1E);
            hero->methods->set_state(hero, 2, 1, 0, 1);
            break;
        }
        break;
    }
    case 0x95:
    case 0x96:
    case 0x97: {
        s32 go;
        s32 turned;

        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        if (hero->airborne_frames >= 4 && hero->ground_distance > 0.4f) {
            if (hero->f25D8 != 8 || hero->state_frames >= 0xC) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            }
            break;
        }
        go = 1;
        if ((hero->f25D8 == 1 || hero->f25D8 == 0x1D) && hero->state_frames < 0x14 && hero->f2F8 != 1) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (angle_distance(hero->stick_angle, hero->f2CE8) > 1.2217305f && dist_xyz(&hero->position.q, &hero->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051BFA8(hero, 0.17453292f);
        if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
            u8 side = hero->f43B;
            func_00513E28(hero, side, 0, 0, 0x1E);
            func_00513E28(hero, side, 1, 0, 0x1E);
            hero->methods->set_state(hero, 2, 1, 0, 1);
            break;
        }
        {
            s32 mask = D_00171DB8.fA8[hero->player_index] == 0 ? 4 : 1;
            if ((func_004902C0(hero->pad) & mask) && hero->state != 1 && hero->state != 0x1D) {
                if (func_004902C0(hero->pad) & 0x20) {
                    hero->f2EE0 = 4;
                    if (hero->is_local != 0) {
                        func_00497808(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x95, 1, 0, 1);
                    break;
                }
                if (func_004902C0(hero->pad) & 0x10) {
                    hero->f2EE0 = 4;
                    if (hero->is_local != 0) {
                        func_00497808(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x96, 1, 0, 1);
                    break;
                }
                if (func_004902C0(hero->pad) & 0x40) {
                    hero->f2EE0 = 4;
                    if (hero->is_local != 0) {
                        func_00497808(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        go = 1;
        if ((hero->f25D8 == 1 || hero->f25D8 == 0x1D) && hero->state_frames < 0x14 && hero->f2F8 != 1) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (angle_distance(hero->stick_angle, hero->f2CE8) > 1.2217305f && dist_xyz(&hero->position.q, &hero->f2CD0) < 2.5f) {
                go = 0;
            }
        }
        turned = func_0051BFA8(hero, 0.17453292f);
        if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
            u8 side = hero->f43B;
            func_00513E28(hero, side, 0, 0, 0x1E);
            func_00513E28(hero, side, 1, 0, 0x1E);
            hero->methods->set_state(hero, 2, 1, 0, 1);
            break;
        }
        break;
    }
    case 0x39:
    case 0x6A:
    case 0x7F:
    case 0x81:
    case 0x94: {
        s32 kind = hero->state != 0x39 && hero->state != 0x94;
        if ((hero->anim_flags & 2) || hero->f2667 != 0) {
            s32 wait = 0x43;
            if (is_online_game.f0 == 1) {
                wait = 1;
            }
            if (hero->f3DC != 0) {
                hero->f640 = 0.0f;
                hero->f2667 = 1;
                timer_tick_short(&hero->f3DC);
                return;
            }
            if (hero->state_frames > wait) {
                func_0051AA80(hero, kind);
            }
            return;
        }
        if (func_00453CE8(&hero->f3F8) == 2) {
            func_0051AA80(hero, kind);
        }
        break;
    }
    case 0x99: {
        s64 mine = is_mine(hero);

        if (is_mine(hero) == 0) {
            if (hero->anim_flags & 2) {
                hero->f640 = 0.0f;
            }
            return;
        }
        if (is_online_game.f0 == 1 && (D_00354694[0] != 0 || hero->f3B2 < 0 || match_rules->f24 < 0) && (u8)mine) {
            if (func_00497A90(hero->methods->get_player_index(hero)) != 0) {
                func_00497A70(hero->methods->get_player_index(hero));
            }
            return;
        }
        if (is_online_game.f0 != 0 || D_0021EE58 != 1) {
            if (hero->f3B2 != 0) {
                if (is_online_game.f0 == 1 && hero->is_local != 0 && hero->f3B2 % 60 == 0) {
                    func_004985F0(0x1C);
                }
                timer_tick_short(&hero->f3B2);
                if (is_online_game.f0 == 1 && hero->is_local != 0) {
                    s32 who;
                    s32 secs;
                    s32 cents;
                    f32 rate;
                    s32 lives;
                    s32 last;

                    who = hero->methods->get_player_index(hero);
                    D_00220DE0.f0 = D_003392F8;
                    if (hero->f3B2 == 0) {
                        func_004985F0(0x1C);
                    }
                    if (func_004977E0(who) == 3 || func_004977E0(who) == 4) {
                        D_00220DE0.f0 = &D_003392F8[who];
                    }
                    secs = hero->f3B2 / 60;
                    rate = 60.0f;
                    cents = (s32)(hero->f3B2 / rate * 100.0f) % 100;
                    libc_sprintf(*D_00220DE0.f0, D_00220DE8, func_0045E850(0x25FB), secs, cents);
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
                        Hero *p;
                        s32 shown = 0;
                        p = func_00511CC0(who);
                        if (p->f31E0 != NULL && p->f31E0->fBC == 0x2075) {
                            s32 (**cb)(Moby *) = func_0046DD08(0x2075, 0, 0x24);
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
            } else if (is_online_game.f0 == 1 && hero->is_local != 0) {
                s32 who;
                s32 lives;
                who = hero->methods->get_player_index(hero);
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
                    Hero *p = func_00511CC0(who);
                    if (p != NULL && p->f31E0 == NULL) {
                        func_004978E8(who, func_0045E850(0x12A5));
                    }
                }
            }
            if (is_mine(hero) != 0) {
                s32 again = 0;
                s32 who = hero->methods->get_player_index(hero);
                s32 mode;
                s32 previous_state_type = func_00497868(who);
                if (previous_state_type != 2 && func_004985D0(who) == previous_state_type) {
                    again = (hero->pad->f1A4 >> 6) & 1;
                }
                mode = is_online_game.f0;
                if (mode == 1) {
                    Hero *p = func_00511CC0(who);
                    if (p != NULL && p->f31E0 != NULL) {
                        again = 1;
                    }
                }
                if (hero->f3B2 == 0 && again) {
                    if (func_00497A90(who) != 0) {
                        if (func_00497AB0(who) == 0) {
                            func_00497A70(who);
                        }
                    } else {
                        func_00526EA8(hero);
                        hero_respawn(hero);
                    }
                }
            }
        } else {
            if (hero->f3B2 != 0) {
                timer_tick_short(&hero->f3B2);
                if (current_level != 0x1E || current_challenge_index != 4) {
                    func_00497948(hero->player_index, func_0045E850(0x25FB), hero->f3B2);
                } else {
                    hero->f3B2 = 0x64;
                    D_L01_0021EC5C = 2;
                }
                {
                    s32 i;
                    Hero *other;
                    for (i = 0, other = hero_list[0]; i < 10; i++, other = hero_list[i]) {
                        if (other != NULL && other != hero && other->state == 0x99) {
                            D_0021F224 = D_0021F224 + 1;
                            func_00449B28(0xD, 0);
                            D_L00_00346950.f18 = 1;
                            level_asset_load.f11 = 1;
                        }
                    }
                }
            } else {
                func_00526EA8(hero);
                hero_respawn(hero);
                hero->f39C = 0x27;
            }
        }
        return;
    }
    case 0x36:
        if (hero->f3C4 == 0 && func_00490330(func_004913B8(0x40, hero->player_index), 7, 0, hero->pad) != 0 && hero->state_frames >= 0x9) {
            hero->methods->set_state(hero, 0x12, 1, 0, 1);
            break;
        }
        hero->f2666 = 1;
        if (hero->f2661 != 0 && hero->f2E14 < 0.4f && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
            hero_set_anim(hero, func_00513728(hero, 0), 0, 0, 15.0f);
        }
        if (hero->stick_magnitude > 0.2f && hero->state_frames >= 0x9) {
            hero->methods->set_state(hero, 0x35, 1, 0, 1);
        }
        break;
    case 0x35: {
        s32 a;
        vu0_q zero;

        if (hero->f3C4 == 0 && func_00490330(func_004913B8(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x12, 1, 0, 1);
            break;
        }
        if (hero->f2661 != 0 && hero->f2E14 < 0.7f) {
            hero->methods->set_state(hero, 0x72, 0, 0, 1);
            a = 0xB;
            if (hero->moby->f24->f74 == 0) {
                a = 6;
            }
            hero_set_anim(hero, a, 0, 0, 14.0f);
            zero = vu0_const_x(0);
            hero->velocity.q = vu0_set_z(hero->velocity.q, zero);
            hero->f150.q = vu0_set_z(hero->f150.q, zero);
        }
        if (hero->stick_magnitude < 0.1f && hero->f1784 == 0.0f && hero->f1C48 == 0) {
            hero->methods->set_state(hero, 0x36, 1, 0, 1);
        }
        break;
    }
    case 0x74:
        if (hero->state_frames >= 0x2B) {
            hero->methods->set_state(hero, 0x36, 0, 0, 1);
        }
        break;
    case 0x14: {
        AttackTiming *row;
        s32 early;

        if (hero->state == 0x14) {
            s32 n = func_005244B8(hero, 60.0f, scaled(seconds_per_frame_squared.f0, 130.0f, hero->f25C4), -1.0f);
            s32 k = 0x1A;
            if (hero->airborne_frames != 0 && n >= 0x10) {
                hero->f640 = 0.01f;
            } else if (hero->f1850 == 0.0f) {
                hero->f640 = 0.33f;
            } else if (hero->f1850 != 0.0f && hero->airborne_frames != 0 && n != 0 && k - hero->anim_frame > 1.0f) {
                func_005146F8(hero, k, n, 0.5f, -1.0f);
                if (hero->ground_distance < 0.7f) {
                    hero->f640 = (hero->f640 > 0.75f ? hero->f640 : 0.75f);
                }
            } else if (hero->airborne_frames == 0 && hero->anim_frame < k) {
                hero->f640 = 2.0f;
            } else {
                hero->f640 = 1.0f;
            }
        }
        row = &hero_attack_timings[hero->f184C];
        early = ((s32)hero->anim_frame - row->fC) * 2;
        if (hero->f2F0 != 0 && row->f14 < hero->anim_frame && hero->f64C == 0 && func_00490330(func_004913B8(0x40, hero->player_index), early, 0, hero->pad) != 0) {
            func_004913B8(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->f64C == 0 && row->f18 < hero->anim_frame) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    }
    case 0x91:
        if (hero->gadgets[0].item_id != 0xF) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
    case 0x13:
    case 0x15: {
        AttackTiming *row = &hero_attack_timings[hero->f184C];
        s32 early = ((s32)hero->anim_frame - row->fC) * 2;

        if (hero->state == 0x15) {
            early = 7;
        }
        if (hero->f2F0 != 0 && hero->f2ECE == 0 && row->f14 < hero->anim_frame && hero->f64C == 0 && !(hero->state == 0x15 && hero->f2F8 == 1)
            && func_00490330(func_004913B8(0x40, hero->player_index), early, 0, hero->pad) != 0) {
            func_004913B8(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->f64C == 0 && hero->anim_frame > 34.0f) {
            if (hero->f2ECE != 0) {
                hero->methods->set_state(hero, 1, 1, 0, 1);
                break;
            }
            if (hero->stick_magnitude > 0.9f) {
                hero->methods->set_state(hero, 2, 0, 0, 1);
                if (hero->state == 2) {
                    hero_set_anim(hero, 6, D_00220C60[hero->sub_state], 0, 11.0f);
                }
                break;
            }
        }
        if (hero->f64C == 0 && row->f18 < hero->anim_frame) {
            if (hero->stick_magnitude > 0.8f) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                break;
            }
            if (row->f18 + 5 < hero->anim_frame || (hero->anim_flags & 2)) {
                hero->methods->set_state(hero, 0, 0, 0, 1);
            }
            break;
        }
        if (hero->state == 0x15) {
            if (hero->gadgets[0].item_id != 1) {
                hero->methods->set_state(hero, 0, 1, 0, 1);
                break;
            }
            if (hero->gadgets[0].f1A == 0 && hero->anim_frame < 59.0f && hero->anim_frame > 2.5f && hero->state_frames >= 0x8) {
                func_00524408(hero, 0x2D, 8);
            }
        }
        break;
    }
    case 0x85:
        if (hero->anim_frame > 37.0f && hero->f64C == 0 && func_00490330(func_004913B8(0x40, hero->player_index), 6, 0, hero->pad) != 0) {
            func_004913B8(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->f64C == 0 && hero->anim_frame > 37.0f) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
            hero_set_anim(hero, func_00513728(hero, 0), 0, 0, 12.0f);
            break;
        }
        if (hero->state == 0x15 && hero->state_frames >= 0x38 && hero->anim_frame < 80.0f) {
            break;
        }
    case 0x79:
        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x72: {
        s32 frames;

        if (is_online_game.f0 != 1) {
            func_00535E60(hero);
        }
        if (hero->f1C8E != 0) {
            hero->f1C8E = 0;
        }
        if (hero->f438 != 0 && hero->f2FC == 0) {
            hero->methods->set_state(hero, 0x78, 1, 0, 1);
            break;
        }
        if (hero->airborne_frames >= 6 && !(hero->f25DC == 0x12 && hero->f2661 != 0) && hero->ground_distance > 1.35f && func_00523630(hero) == 0) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        frames = hero->f3BC != 0 ? 1 : 7;
        if (func_00490330(func_004913B8(0x40, hero->player_index), frames, 0, hero->pad) != 0 && (hero->airborne_frames < 7 || hero->f3C0 != 0)) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (func_005228E0(hero, frames, 1) == 0) {
                if (hero->stick_magnitude > 0.85f) {
                    s32 kind;
                    if (hero->f5F4 != 0 || ((kind = hero->f1AE0) == 1 && func_00490330(0x28, 2, 0, hero->pad) != 0 && func_005167E8(hero) != kind && func_005167E8(hero) != 0xF)) {
                        if (hero->state != 0x10) {
                            hero->methods->set_state(hero, 7, 1, 0, 1);
                            break;
                        }
                    }
                    hero->methods->set_state(hero, 9, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 7, 1, 0, 1);
                }
                break;
            }
            break;
        }
        if (hero->airborne_frames != 0) {
            break;
        }
        func_004913B8(8, hero->player_index);
        if (hero->state == 2) {
            if (hero->f2661 != 0) {
                hero->methods->set_state(hero, 0x72, 1, 0, 1);
            }
        } else if (hero->state == 0x72 && hero->f2661 == 0) {
            hero->methods->set_state(hero, 2, 1, 0, 1);
        }
        if (hero->f4AC != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        {
            s32 turned = func_0051BFA8(hero, 0.034906585f);
            if (hero->state == 2) {
                if ((hero->stick_magnitude < 0.17f || hero->f3BA != 0) && turned == 0 && (hero->f1C90 == 0 || __builtin_fabsf(hero->f17A8) < 0.017453292f)) {
                    if (func_005237C8(hero) != 0) {
                        break;
                    }
                    if (hero->f265A == 0 || hero->gadgets[0].item_id == 2 || hero->gadgets[0].item_id == 0xD || hero->gadgets[0].item_id == 0xB) {
                        if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                            s32 a;
                            hero->f1A0 = vector_limit_length(hero->f1A0, 0.030000001f);
                            hero->f1784 = (hero->f1784 < 0.030000001f ? hero->f1784 : 0.030000001f);
                            a = func_00513728(hero, 0);
                            if (hero->gadgets[0].item_id == 5 && hero->f5F7 < 2) {
                                hero_set_anim(hero, a, 0, 0, 13.0f);
                            } else {
                                hero_set_anim(hero, a, 0, 0, -1.0f);
                            }
                        }
                    } else {
                        func_005229D8(hero);
                    }
                } else {
                    func_005229D8(hero);
                }
            } else if (hero->state == 0x72) {
                if (hero->pad->f1D4 != 0) {
                    s32 slow = len_xy(hero->velocity.q) < scaled(seconds_per_frame.f0, 3.2f, hero->f25C4);
                    if ((slow & 0xFF) && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                        hero_set_anim(hero, func_00513728(hero, 0), 0, 0, 14.0f);
                    }
                }
                hero->f640 = ((hero->f1B0 * 29.166666f > 0.6f ? hero->f1B0 * 29.166666f : 0.6f) < 1.05f ? (hero->f1B0 * 29.166666f > 0.6f ? hero->f1B0 * 29.166666f : 0.6f) : 1.05f);
            }
        }
        if (hero->f2F8 == 0 && hero->gadgets[1].item_id == 0x12 && hero->f26A8 != 0) {
            hero->f26C0 = 1;
        }
        break;
    }
    case 0x7D: {
        s32 done;

        done = 0;
        if (hero->f2F8 != 0) {
            done = 1;
        }
        if (hero->state_frames >= 0x33) {
            done = 1;
        }
        if (hero->f265A != 0) {
            done = 1;
        }
        if (done) {
            if (hero->f26A8 != 0) {
                hero->f26C0 = 1;
            }
            if (D_00171DB8.fA8[hero->player_index] == 1) {
                vu0_q dir;
                dir = resized(hero->f40, hero->f1AFC);
                dir = vu0_add_xyz(dir, hero->position.q);
                func_00458520(&hero->f1970, &dir, hero->rotation.f[2], 0.0f);
            }
            hero_play_sound(hero, 9, 0);
            hero->f3BA = 0x19;
            hero->methods->set_state(hero, 3, 0, 0, 1);
            hero_set_anim(hero, 0xA, 4, 0, 9.0f);
            break;
        }
        if (hero->f1E04 != 0) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
            hero_set_anim(hero, func_00513728(hero, 0), 0, 0, -2.0f);
            break;
        }
        if (hero->f226 != 0 && blocked(hero)) {
            if (D_00171DB8.fA8[hero->player_index] == 1) {
                vu0_q dir;
                dir = resized(hero->f40, hero->f1AFC);
                dir = vu0_add_xyz(dir, hero->position.q);
                func_00458520(&hero->f1970, &dir, hero->rotation.f[2], 0.0f);
            }
            hero->methods->set_state(hero, 0x79, 1, 0, 1);
        }
        break;
    }
    case 0x64:
        if (D_0021EEA8 != 0) {
            if (len_xyz(between(hero->f1C10.q, hero->position.q)) < 0.4f) {
                if (hero->f1B0 < scaled(seconds_per_frame.f0, 2.7f, hero->f25C4)) {
                    hero->methods->set_state(hero, 0x66, 1, 0, 1);
                }
                break;
            }
        } else {
            if (len_xy(between(hero->f1C10.q, hero->position.q)) < 0.3f) {
                if (hero->f1B0 < scaled(seconds_per_frame.f0, 2.7f, hero->f25C4) && angle_distance(hero->rotation.f[2], vu0_lane_w(hero->f1C10.q)) < 0.034906585f) {
                    hero->methods->set_state(hero, 0x66, 1, 0, 1);
                }
                break;
            }
        }
        func_005229D8(hero);
        break;
    case 0x65:
        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0x64, 1, 0, 1);
        }
        break;
    case 0x66:
        if (D_0021DEC4 != 0) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
        if (hero->f1C34 == 0 && ((hero->anim_flags & 2) || hero->f1C30 != 0)) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        if (hero->f1C34 == 0 && len_xy(between(hero->f1C10.q, hero->position.q)) > 0.2f) {
            hero->methods->set_state(hero, 0x64, 1, 0, 1);
        }
        break;
    case 0x68: {
        if (hero->f1F70 < 3 && hero->state_frames > hero->f1F70 * 6 + 0x8) {
            vu0_q info;
            if (func_00490330(func_004913B8(0x40, hero->player_index), 6, &info, hero->pad) != 0) {
                hero->methods->set_state(hero, 0x69, 1, 0, 1);
            }
        }
        if (fell(hero, 0x8F)) {
            hero->health = 0.0f;
            if (is_online_game.f0 == 1) {
                hero_play_sound(hero, 0x3E, 0);
            } else {
                hero_play_sound(hero, 0x2B, 0);
            }
            func_0051AA80(hero, 0);
            return;
        }
        break;
    }
    case 0x7A:
        if (sank(hero, hero->position.q, 0x7E)) {
            hero->health = 0.0f;
            func_0051AA80(hero, 1);
            return;
        }
        break;
    case 0x7B:
        if (sank(hero, hero->position.q, 0x54)) {
            hero->health = 0.0f;
            func_0051AA80(hero, 1);
            return;
        }
        break;
    case 0x92:
        if (is_online_game.f0 == 0) {
            Type7 *spot;
            Moby *part;
            s32 i;

            if (hero->f3B2 != 0) {
                timer_tick_short(&hero->f3B2);
                return;
            }
            hero->f2662 = 0;
            hero->f2ED5 = -1;
            hero->moby->f34 &= 0x7FFF;
            hero->f266E = 0;
            func_0051B910(hero);
            hero->f2DF0 = 0;
            part = func_00476F70(hero->moby);
            if (part != NULL) {
                part->f3C = 1;
            }
            spot = func_0046BDA0(hero);
            if (spot != NULL) {
                hero_teleport(hero, &spot->f0, &spot->f10, hero->f3B2 != 0 ? 0 : 0x93, 1, 1, 1, 1);
            } else {
                hero_teleport(hero, &hero->f2F70, &hero->f2F80, hero->f3B2 != 0 ? 0 : 0x93, 1, 1, 1, 1);
            }
            if (hero->f3B2 == 0) {
                hero->f3B2 = 0x11;
                hero->f2662 = 1;
            } else {
                hero->moby->f23 = 0x80;
                for (i = 0; i < 6; i++) {
                    Hero *p = (Hero *)((u8 *)hero + i * 0x50);
                    if (p->gadgets[0].moby != NULL) {
                        p->gadgets[0].moby->f23 = 0x80;
                    }
                    if (p->gadgets[0].second_moby != NULL) {
                        p->gadgets[0].second_moby->f23 = 0x80;
                    }
                }
            }
            if (is_online_game.f0 != 1) {
                hero_play_sound(hero, 0x2A, 0x10);
            } else {
                hero_play_sound(hero, 0x3B, 0x10);
            }
        }
        return;
    case 0x93:
        if (timer_tick_short(&hero->f3B2) != 0 || D_0021DE3C == 2) {
            hero->methods->set_state(hero, 0, 1, 1, 1);
            hero->f39C = 0x27;
        }
        break;
    case 0x6F:
        if (hero_attack_timings[hero->f184C].f18 < hero->anim_frame) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        break;
    case 0x3: {
        f32 low;
        func_00535E60(hero);
        if (hero->f3BA == 0 && (hero->pad->f1A4 & func_004913B8(0x40, hero->player_index))) {
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->f3BA == 0) {
            func_004913B8(8, hero->player_index);
        }
        low = 0.3f;
        if (current_level == 8 || current_level == 0x1C) {
            low = 1.0f;
        }
        if (hero->airborne_frames >= 8 && hero->ground_distance > low) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
        if (hero->f4AC != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        if (hero->stick_magnitude > 0.2f && hero->f3BA == 0) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    }
    case 0x4:
        if (hero->f3BA == 0 && (hero->pad->f1A0 & func_004913B8(4, hero->player_index)) && func_00453CE8(&hero->f2F9C) != 0 && hero->state_frames > 0
            && (D_00171DB8.fA8[hero->player_index] != 2 || hero->gadgets[0].item_id == 5) && hero->state_type != 0x14 && hero->methods->f50(hero) == 0) {
            hero->methods->set_state(hero, 1, 0, 0, 1);
            break;
        }
        if (!(hero->pad->f1A0 & func_004913B8(4, hero->player_index)) && D_00171DB8.fA8[hero->player_index] != 0) {
            hero->f2F9C = 0x8;
        }
        if (hero->f438 != 0 && hero->f2FC == 0) {
            hero->methods->set_state(hero, 0x78, 1, 0, 1);
            break;
        }
        if (func_00523578(hero) != 0) {
            break;
        }
        if (func_00490330(0x80, 0xC, 0, hero->pad) != 0 && hero->gadgets[0].f1A == 0 && hero->gadgets[0].item_id == 1) {
            if (hero->f2EE8 != 0) {
                func_00523DF0(hero, 0);
            } else {
                hero->methods->set_state(hero, 0x15, 1, 0, 1);
            }
        }
        if (hero->airborne_frames >= 8 && (hero->f25D8 != 8 || hero->state_frames >= 0xC)) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
        }
        break;
    case 0x8C:
        if (hero->gadgets[0].item_id != 0xE) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
        if (hero->f1F1C != 0) {
            if (hero->f1F10 != NULL) {
                hero->f1F10->fBE |= 4;
            }
            hero->methods->set_state(hero, 0x8D, 1, 0, 1);
        }
        break;
    case 0x8D:
        if (hero->state_frames >= 0x4C) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        break;
    case 0x23:
        if (func_00479920(hero->moby, 8.0f) != 0) {
            hero->methods->set_state(hero, 0x24, 1, 0, 1);
        }
        break;
    case 0x24: {
        s32 near;

        func_005146F8(hero, 10.0f, hero->f1EAC, 0.5f, -1.0f);
        if (hero->f1EAC < 18.0f && hero->f1EAC < 25.0f) {
            hero_set_anim(hero, 0x14, 0, 0, 13.0f);
        }
        near = 0;
        if (hero->sub_state == 1 && hero->f1EA0 < 0.080000006f) {
            near = 1;
        }
        if (near) {
            hero->f1784 = (hero->f1EA0 < 0.14000002f ? hero->f1EA0 : 0.14000002f);
            if (hero->ground_distance < 0.3f) {
                hero->methods->set_state(hero, 0, 0, 0, 1);
                hero_set_anim(hero, func_00513728(hero, 0), 0, 0, 25.0f);
                break;
            }
            if (hero->moby->anim_id == 0x14) {
                hero->methods->set_state(hero, 6, 0, 0, 1);
            } else {
                hero->methods->set_state(hero, 6, 0, 0, 1);
                hero_set_anim(hero, 0x14, 0, 0, 14.0f);
            }
            hero->f1E84 = scaled(seconds_per_frame_squared.f0, 42.0f, hero->f25C4);
            hero->f2DDC = 0;
            hero->f1E80 = scaled(seconds_per_frame_squared.f0, 29.0f, hero->f25C4);
        }
        break;
    }
    case 0x25:
        if (!(hero->pad->f1A0 & hero->gadgets[0].button_mask)) {
            hero->f1784 = (hero->f1EA0 < 0.14000002f ? hero->f1EA0 : 0.14000002f);
            if (hero->ground_distance < 0.4f) {
                hero->methods->set_state(hero, 0, 1, 0, 1);
                break;
            }
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->f2DDC = 0;
        }
        break;
    case 0x2B:
        if (!(hero->pad->f1A0 & hero->gadgets[0].button_mask) && hero->state_frames >= 0x9) {
            hero->methods->set_state(hero, 0x2C, 1, 0, 1);
            hero->f1E84 = scaled(seconds_per_frame_squared.f0, 7.0f, hero->f25C4);
            hero->f1E80 = scaled(seconds_per_frame_squared.f0, 27.0f, hero->f25C4);
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
    case 0x3F:
        if (hero->state == 0x3E) {
            hero->f4FE = 0;
        }
        if (hero->state == 0x2A) {
            hero->gadgets[0].f19 = 2;
        }
        if (hero->state != 0x3E) {
            s64 hit = 0;
            if (hero->f226 != 0) {
                f32 radius = 0.5f;
                f32 up = 0.02f;
                vu0_q probe;
                if (hero->state - 0x28 < 2) {
                    up = 0.45f;
                }
                turn_yz(&probe, vu0_join(vu0_pair_const_q(0x3E800000, 0), vu0_z_and_zero(up + radius)), -hero->f4C0, hero->f4BC);
                probe = vu0_add_xyz(probe, hero->position.q);
                if (func_004426C8(&probe, radius, 2, 0) != 0) {
                    if (D_00239858[0] != NULL && D_00239858[0]->fBC == 0x1212) {
                        D_00239858[0]->fBE |= 4;
                    }
                    hit = 1;
                }
            }
            if (hit || hero->f4FE != 0) {
                hero->f4FE = 0;
                hero->methods->set_state(hero, 0x3E, 1, 0, 1);
                break;
            }
        }
        if (hero->state == 0x27) {
            if (func_00490330(func_004913B8(0x40, hero->player_index), 6, 0, hero->pad) != 0) {
                if (hero->f4F8 != 0) {
                    hero->f500 = 1;
                } else if (is_online_game.f0 != 1) {
                    hero->methods->set_state(hero, 0x28, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 7, 1, 0, 1);
                }
                break;
            }
            if (hero->f4B0 >= 5 || hero->f538 >= 5) {
                if (hero->ground_distance > 8.0f) {
                    hero->f3BA = 0x3A;
                }
                hero->f388 = 0x3A;
                hero->methods->set_state(hero, 6, 1, 0, 1);
                hero->f388 = 0x3A;
                hero->f3FE = 7;
                break;
            }
            angle_distance(hero->f2EFC->f18, func_00454328(hero->f4BC, hero->f4C8));
            if (angle_distance(hero->f2EFC->f18, func_00454328(hero->f4BC, hero->f4C8)) > 2.0943952f) {
                if (func_00454370(hero->stick_angle, func_00454328(hero->rotation.f[2], hero->f9C8)) > 0.0f) {
                    hero->f53C = -1;
                } else {
                    hero->f53C = 1;
                }
                hero->f4C8 = func_00454328(hero->f4C8, 3.1415927f);
                hero->methods->set_state(hero, 0x3F, 1, 0, 1);
                break;
            }
            if (hero->f4B0 == 0 && hero->f538 == 0) {
                func_00490330(0x80, 0x8, 0, hero->pad);
            }
            if (hero->f4FC != 0) {
                if (hero->f500 != 0) {
                    f32 y;
                    hero->methods->set_state(hero, 0x28, 1, 0, 1);
                    hero->f504 = 1;
                    y = func_004756F8(hero->position.q, hero->f490, 0, hero->f1B4, -hero->f1D90);
                    {
                        y = func_00474650(0, vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(y)), 0, hero->f1D90);
                    }
                    hero->f1D78 = y;
                    hero->f1D90 = hero->f508;
                    hero->f1D18 = y;
                    hero->f1D7C = y + 0.05f;
                }
            }
            hero->f4F8 = 0;
            hero->f4FC = 0;
        } else if (hero->state == 0x2A) {
            if (func_00490330(func_004913B8(0x40, hero->player_index), 4, 0, hero->pad) != 0 && hero_attack_timings[hero->f184C].f14 <= hero->anim_frame) {
                hero->methods->set_state(hero, 0x28, 1, 0, 1);
                break;
            }
            if (hero->f4B0 == 0 && hero->f538 == 0) {
                func_00490330(0x80, 0x8, 0, hero->pad);
            }
            if (hero_attack_timings[hero->f184C].f18 < hero->anim_frame) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
                break;
            }
            if (hero->f4B0 >= 5 || hero->f538 >= 5) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
                hero->f3FE = 7;
                hero->f388 = 0x3A;
            }
        } else if (hero->state - 0x28 < 2 || hero->state == 0x3F) {
            if ((hero->f4B0 >= 5 || hero->f504 != 0) && hero->f4AC != 0 && vu0_lane_z(hero->position.q) - vu0_lane_z(hero->f440.q) < 0.35f) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
                break;
            }
            if (hero->f4B0 >= 5) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
                break;
            }
            if (hero->state == 0x28 && hero->state_frames < 0x8 && hero->f1D0E == 0 && hero->stick_magnitude > 0.5f && hero->f4D0 == 0) {
                hero_read_stick_movement(hero, 0, 1.0f);
                if (angle_distance(angle_distance(hero->stick_angle, hero->f4BC), 1.5707964f) < 1.2217305f) {
                    f32 side = func_00454328(hero->f4BC, 1.5707964f);
                    f32 r;
                    f32 lim;
                    if (angle_distance(hero->stick_angle, side) > 1.5707964f) {
                        side = func_00454328(hero->f4BC, -1.5707964f);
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

                        copy_to(&p, &hero->position.q);
                        idx = hero->f4A4;
                        t = hero->f4A8;
                        /* FAKEMATCH: none is 0.0f. The disc multiplies by it, but -ffast-math makes GCC fold f1B0 * 0.0f in
                         * three passes, and loop.c moves a plain 0.0f in front of the loop. An empty asm with two outputs
                         * hides the value from both: the first alternative is taken, and loads it; the second one is never
                         * chosen ("!"), but keeps the 0.0f in the operand. */
                        __asm__("" : "=f,!r"(none), "=f,f"(unused) : "0,F"(0.0f));
                        if (rail_step(hero->f4A0, &p, &idx, &t, hero->f1B0 * none, hero->f4C4) != 0) {
                            vu0_q ahead = vu0_scale_xyz(hero->f150.q, vu0_lit_x(40.0f));
                            add_to(&p, &hero->position.q, &ahead);
                        }
                        move_polar(&p, side, r);
                        if (hero_find_rail(hero, p, &path, &cross, &e0, &e4, &e8, hero->f4A0, 0, 1) != 0) {
                            hero->f4D8 = hero->f4A4;
                            hero->f4D4 = hero->f4A0;
                            hero->f4DC = hero->f4A8;
                            hero->f4E0 = hero->f4C4;
                            hero->f480 = hero->f440.q;
                            hero->f4A0 = path;
                            hero->f4C4 = e8;
                            func_00496C10__pal(path, &hero->position, &hero->f440, &hero->f4A4, &hero->f4A8, e8, 999.0f, 2.0f, none);
                            hero->f4D0 = 1;
                            hero->f4E8 = 0;
                            hero->methods->set_state(hero, 0x29, 1, 0, 1);
                            break;
                        }
                    }
                }
            }
            if (hero->f1D1C < hero->state_frames && func_00525D80(hero, &hero->velocity) < 0.001f) {
                hero->f1D0E = 1;
            }
            if (hero->state_frames >= hero->f1D1C + 1 && hero->state_frames < hero->f1D1C + 7 && hero->f1D0E == 0 && hero->f64C == 0) {
                s32 span;
                func_00526138(hero, &hero->position, &hero->velocity, &span, hero->f1D90);
                func_005146F8(hero, hero->f1D38, span, 0.5f, 0.36f);
                if (hero->f4D0 != 0) {
                    hero->f640 = ((hero->f640 < 2.0f ? hero->f640 : 2.0f) > 0.5f ? (hero->f640 < 2.0f ? hero->f640 : 2.0f) : 0.5f);
                }
            } else if (hero->f1D0E != 0 && hero->f1D0C == 0) {
                hero->f1D1E = 0x19;
                if (hero->f4B0 == 0) {
                    hero->f1D1E = func_005244B8(hero, 60.0f, hero->f1D90, vu0_lane_z(hero->f440.q));
                }
                if (hero->f1D1E != 0) {
                    func_005146F8(hero, hero->f1D3C, hero->f1D1E, 0.5f, 0.36f);
                }
                if (hero->f4D0 != 0) {
                    hero->f640 = ((hero->f640 < 2.0f ? hero->f640 : 2.0f) > 0.5f ? (hero->f640 < 2.0f ? hero->f640 : 2.0f) : 0.5f);
                }
                if (hero->f4B0 == 0 && hero->f538 == 0 && hero->ground_distance < 0.5f) {
                    f32 z = vu0_lane_z(hero->position.q);
                    f32 next = z + vec_z(hero->velocity.q);
                    f32 floor = vu0_lane_z(hero->f440.q);
                    s32 landed = next < floor;
                    if (landed & 0xFF) {
                        hero->f640 = 1.0f;
                        hero->f1D0C = 1;
                        hero->velocity.q = vu0_set_z(hero->velocity.q, vu0_float_x(floor - z));
                    }
                }
                if (vu0_lane_z(hero->position.q) - vu0_lane_z(hero->f440.q) < -2.5f) {
                    hero->methods->set_state(hero, 6, 1, 0, 1);
                    hero->f3BA = 0x3A;
                    hero->f3FE = 7;
                    hero->f388 = 0x3A;
                    break;
                }
            }
            if (hero->f56C != 0) {
                hero->methods->set_state(hero, 0x73, 1, 0, 1);
                break;
            }
            if (hero->f1D0C != 0) {
                hero->state = 0x27;
                hero->f1D0C = hero->f1D0C + hero->f25C4;
                hero_set_anim(hero, 0x6B, 0, 0, 8.0f);
            } else if (hero->f4B0 != 0 && hero->airborne_frames == 0 && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                hero_set_anim(hero, 0x15, 4, 0, 5.0f);
            }
        } else if (hero->state == 0x3E) {
            s32 near;
            if (vu0_lane_z(hero->velocity.q) > 0.0f) {
                s32 span;
                f32 rate = scaled(seconds_per_frame_squared.f0, 23.0f, hero->f25C4);
                func_00526138(hero, &hero->position, &hero->velocity, &span, rate);
                func_005146F8(hero, 9.0f, span, 0.5f, -1.0f);
            }
            if (hero->f4B0 != 0 && hero->f2F0 != 0) {
                if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0x15, 4, 0, 5.0f);
                }
                break;
            }
            if (hero->anim_flags & 2) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
                break;
            }
            near = 0;
            if (hero->state_frames >= 0x9 && vu0_lane_z(hero->velocity.q) < 0.0f && __builtin_fabsf(vu0_lane_z(hero->position.q) - vu0_lane_z(hero->f440.q)) < 0.3f) {
                near = 1;
            }
            if (near & 0xFF) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
            }
        }
        break;
    case 0x17:
        if (hero->anim_frame > 12.0f) {
            hero->methods->set_state(hero, 0x18, 0, 0, 1);
        }
        break;
    case 0x18: {
        if ((hero->anim_flags & 2) && hero->moby->anim_id == 0x46) {
            hero_set_anim(hero, 0x47, 0, 0, 4.0f);
        }
        hero_read_stick_movement(hero, 0, 1.0f);
        if (hero_find_ledge(hero, &hero->position, &hero->rotation, 0) == 0) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->f388 = 0x19;
            break;
        }
        if ((hero->stick_magnitude > 0.5f && func_00490330(func_004913B8(0x40, hero->player_index), 7, 0, hero->pad) != 0 && angle_distance(hero->stick_angle, hero->rotation.f[2]) > 2.3561945f) || (hero->pad->f1A4 & func_004913B8(8, hero->player_index))) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->f2663 = 1;
            hero->f388 = 0x8;
            break;
        }
        if (func_00490330(func_004913B8(0x40, hero->player_index), 0xE, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x1B, 1, 0, 1);
            break;
        }
        if (hero->stick_magnitude > 0.5f && angle_distance(hero->stick_angle, func_00454328(hero->rotation.f[2], 1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = hero->position.q;
            add_polar(q, func_00454328(hero->rotation.f[2], 1.5707964f), 0.3f);
            if (hero_find_ledge(hero, q, &hero->rotation, 0) != 0) {
                hero->methods->set_state(hero, 0x19, 1, 0, 1);
            }
        } else if (hero->stick_magnitude > 0.5f && angle_distance(hero->stick_angle, func_00454328(hero->rotation.f[2], -1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = hero->position.q;
            add_polar(q, func_00454328(hero->rotation.f[2], -1.5707964f), 0.3f);
            if (hero_find_ledge(hero, q, &hero->rotation, 0) != 0) {
                hero->methods->set_state(hero, 0x1A, 1, 0, 1);
            }
        }
        break;
    }
    case 0x19:
    case 0x1A: {
        f32 side = 1.5707964f;
        vu0_q p;
        vu0_q *q = &p;

        p = hero->position.q;
        if (hero->state == 0x1A) {
            side = -1.5707964f;
        }
        add_polar(q, func_00454328(hero->rotation.f[2], side), 0.3f);
        hero_read_stick_movement(hero, 0, 1.0f);
        if ((hero->stick_magnitude < 0.5f || angle_distance(hero->stick_angle, func_00454328(hero->rotation.f[2], side)) > 0.7853982f || hero_find_ledge(hero, q, &hero->rotation, 0) == 0)
            && (hero->anim_flags & 2)) {
            hero->methods->set_state(hero, 0x18, 1, 0, 1);
            break;
        }
        if (hero->stick_magnitude > 0.5f && func_00490330(func_004913B8(0x40, hero->player_index), 7, 0, hero->pad) != 0 && angle_distance(hero->stick_angle, hero->rotation.f[2]) > 2.3561945f) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->f2663 = 1;
            hero->f388 = 0x21;
            break;
        }
        if (func_00490330(func_004913B8(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x1B, 1, 0, 1);
        }
        break;
    }
    case 0x78:
        if (hero->is_local != 0 && hero->state_frames >= 0xFB) {
            hero_take_damage(hero, 50.0f);
            hero->methods->set_state(hero, 0x76, 0, 0, 0);
            func_0051AA80(hero, 1);
        }
        if (hero->f438 == 0) {
            if (hero->airborne_frames != 0) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            } else {
                hero->methods->set_state(hero, 0, 1, 0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if (hero->sub_state == 0 && (hero->state_frames >= 0xF || hero->ground_distance > 1.75f)) {
            hero_set_anim(hero, 0x14, 0, 0, 13.0f);
            hero->sub_state = 1;
            if (hero->state == 0x2C) {
                hero->f2DDC = 7;
            } else {
                hero->f2DDC = 0;
            }
        }
        if (hero->airborne_frames == 0) {
            s32 hard;
            vu0_q low;

            func_00513DE0(hero);
            low = vu0_const_x(0xBE3851EC);
            hero->f150.q = max_z(hero->f150.q, low);
            hero->velocity.q = max_z(hero->velocity.q, low);
            if (hero->health <= 0.0f) {
                hero->methods->set_state(hero, 0x39, 1, 0, 1);
                break;
            }
            hard = 1;
            if (hero->f2EC != 0) {
                hard = 0;
            }
            if (hero->state_frames >= 0x4B) {
                if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0x15, 4, 0, 5.0f);
                }
                if (hard) {
                    hero->f3BA = 0x12;
                }
                func_00524CF8(hero, 0xA, 4, 0, 1, 0.022f, 0.004f);
                break;
            }
            if (hero->sub_state == 1) {
                if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0x15, 9, 0, -1.0f);
                }
                func_00525DE8(hero, &hero->f1A0, &hero->f1A0, 0.0f);
                hero->f1A0 = vector_limit_length(hero->f1A0, 0.14000002f);
                hero->f3BA = 6;
                if (hero->f25D8 == 0x2C) {
                    hero->f3BA = 0x8;
                }
                if (hard && hero->state_frames >= 0x2B) {
                    hero->f3BA = 0xF;
                }
                func_00524CF8(hero, 0xA, 2, 0, 1, 0.019f, 0.002f);
                break;
            }
            if (hero->stick_magnitude > 0.5f && hero->f3BA == 0) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                func_00524CF8(hero, 7, 2, 0, 1, 0.016f, 0.002f);
                break;
            }
            if (hero->f1B4 > 0.060000002f) {
                if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0xA, 0, 0, 10.0f);
                    hero->f1A0 = vector_limit_length(hero->f1A0, 0.15400001f);
                }
                break;
            }
            hero->methods->set_state(hero, 0, 1, 0, 1);
            func_00524CF8(hero, 5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if (hero->health <= 0.0f) {
            break;
        }
        if ((hero->pad->f1A0 & func_004913B8(0x40, hero->player_index)) && hero->f2E2C == 0 && hero->f3BA == 0 && hero->ground_distance > 0.6f) {
            hero->methods->set_state(hero, 8, 1, 0, 1);
            break;
        }
        if (hero->f3C0 >= 0x12) {
            if (func_005228E0(hero, hero->f3BC != 0 ? 1 : 5, 0) != 0) {
                break;
            }
            if (hero->is_local != 0) {
                s32 i;
                for (i = 0; i < 10; i++) {
                    vu0_q dir;
                    vu0_q out;
                    f32 a;
                    func_001633C8(hero->f31CD);
                    if (i < 4) {
                        a = i * 1.5707964f;
                    } else {
                        a = func_00472F70();
                    }
                    turn_about(&dir, hero->f20, hero->f40, a);
                    dir = resized(dir, 0.3f);
                    out = resized(dir, 0.75f);
                    out = vu0_add_xyz(out, hero->fF0);
                    if (coll_test_line(&hero->fF0, &out, 2, 0, 0) == 0) {
                        hero->f2FCB = 1;
                        dir = vu0_scale_xyz(dir, vu0_const_x(0xBF800000));
                        hero->f1E60 = dir;
                        break;
                    }
                }
            }
        }
        if (hero->f1DC8 != 0) {
            hero->methods->set_state(hero, 0x17, 1, 0, 1);
            break;
        }
        if (hero->f4AC != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
        }
        break;
    case 0x76:
    case 0x7E:
        if (hero->state_frames >= 0x65) {
            hero->health = 0.0f;
            func_0051AA80(hero, 1);
            return;
        }
        break;
    case 0x8F:
        if (hero->ground_distance < 3.0f) {
            hero->methods->set_state(hero, 8, 1, 0, 1);
        }
        break;
    case 0x8:
        if (hero->state_frames >= 0x1A && hero->f3FC == 0 && !(hero->pad->f1A0 & func_004913B8(0x40, hero->player_index)) && !(hero->pad->f1C0 & func_004913B8(0x40, hero->player_index))) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (hero->f1DC8 != 0) {
            hero->methods->set_state(hero, 0x17, 1, 0, 1);
            break;
        }
        if (hero->airborne_frames != 0) {
            if (hero->ground_distance < 0.4f) {
            } else {
                break;
            }
        }
        if (hero->state_frames < 0x8) {
            hero->f3BC = 0xA - hero->state_frames;
        }
        hero_read_stick_movement(hero, 0, 1.0f);
        if (hero->f25D8 == 0x10 && hero->state_frames < 3) {
            if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
                hero_set_anim(hero, 9, 0, 0, -1.0f);
                hero->f3BA = 0x1C;
            }
            break;
        }
        if (D_003D3898.fC * hero->f2FC0 < hero->f1780 && angle_distance(hero->stick_angle, hero->rotation.f[2]) < 1.5707964f) {
            if (hero->f432 != 0 || hero->f2661 != 0) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                break;
            }
            hero->methods->set_state(hero, 2, 0, 0, 1);
            if (hero->state == 2) {
                hero->sub_state = 1;
                hero_set_anim(hero, 7, 2, 0, 7.0f);
                hero->f1C8E = 1;
            }
            func_00524CF8(hero, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (D_003D3898.fC * hero->f2FC0 < hero->f1780) {
            if (hero->f432 != 0 || hero->f2661 != 0) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                break;
            }
            hero->methods->set_state(hero, 2, 0, 0, 1);
            if (hero->state == 2) {
                hero->sub_state = 1;
                hero_set_anim(hero, 7, D_00220C64, 0, 10.0f);
            }
            func_00524CF8(hero, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (hero->airborne_frames == 0) {
            if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                hero_set_anim(hero, func_00513728(hero, 0), 0, 0, -2.0f);
                func_00524CF8(hero, 5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
            hero_set_anim(hero, 0xE, 0x17, 0, 7.0f);
            func_00524CF8(hero, 5, 2, 0, 1, 0.016f, 0.002f);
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

        if (hero->f1D9E != 0) {
            s32 n = func_00522238(hero);
            if (n > 0 && (hero->state_frames < n || hero->f1D0C != 0) && hero->f2F0 != 0 && (hero->state != 0xB || func_00490330(func_004913B8(0x40, hero->player_index), 6, 0, hero->pad) != 0)) {
                s32 can = 1;
                if (hero->state == 0x1B || hero->f1D0C != 0) {
                    can = func_00490330(func_004913B8(0x40, hero->player_index), 6, 0, hero->pad) == 0 ? 0 : can;
                }
                if (D_00171DB8.fA8[hero->player_index] == 2) {
                    can = hero->f5F7 == 3 ? 0 : can;
                }
                if (hero->state == 0xB) {
                    can = hero->f1D0C == 0 ? 0 : can;
                }
                if (can && func_00490330(0x1F000, 4, 0, hero->pad) != 0) {
                    func_004913B8(8, hero->player_index);
                }
            }
        }
        if (hero->state == 0x1B && hero->state_frames >= 0x12 && hero->f218 > 0.7f) {
            hero->f2663 = 0;
            hero->f2664 = 0;
        }
        if (hero->state_frames < 6) {
            func_00490330(func_004913B8(8, hero->player_index), 2, 0, hero->pad);
        }
        if (hero->f4AC != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        if (hero->f1D8A < hero->state_frames && hero->f1D0C == 0) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (stalled(hero)) {
            func_00520E90(hero, 0x19);
            hero->methods->set_state(hero, 0x79, 1, 0, 1);
            break;
        }
        slam = 0;
        if (hero->state == 0xE && hero->anim_frame < 30.0f) {
            slam = 1;
        }
        if (hero->state_frames <= hero->f1D1C) {
            break;
        }
        if (hero->state_frames == hero->f1D1C + 1) {
            if (hero->f1D0D != 0) {
                f32 span = hero->f1CA0 - hero->state_frames;
                if (span > 0.0f) {
                    func_005146F8(hero, hero->f1CA8, span, hero->f1D84, -1.0f);
                }
            } else if (hero->state != 0xE) {
                s32 n;
                func_00526138(hero, &hero->position, &hero->velocity, &n, hero->f1D90);
                func_005146F8(hero, hero->f1D38, n, hero->f1D84, -1.0f);
                hero->f640 = (hero->f640 < 1.5f ? hero->f640 : 1.5f);
            }
            break;
        }
        if (hero->f1D0D != 0 && hero->state_frames >= hero->f1CA0 && hero->state_frames < hero->f1CA4) {
            f32 span = hero->f1CB0 - hero->f1CA0;
            if (span > 0.0f) {
                func_005146F8(hero, hero->f1D38, span, hero->f1D84, -1.0f);
            }
            break;
        }
        if (hero->f2E8 == 1) {
            hero_play_sound(hero, 0xC, 0);
            func_005153A0(hero, 3, 0x18, 1);
        }
        if (hero->f1D0C != 0) {
            hero->f1D0C = hero->f1D0C + hero->f25C4;
        } else if (hero->airborne_frames == 0 && hero->f1D0E != 0 && !slam) {
            func_00513DE0(hero);
            hero->f1D0C = 1;
            hero->f2E41 = 0;
            if (hero->stick_magnitude < 0.2f) {
                hero->f1784 = (hero->f1784 < 0.050000004f ? hero->f1784 : 0.050000004f);
            }
            func_00524CF8(hero, 5, 2, 0, 1, 0.016f, 0.002f);
            {
                s32 frame = (s32)hero->f1D40 + 2;
                if (hero->anim_frame < hero->f1D3C - 1.5f) {
                    hero_set_anim(hero, hero_moby->anim_id, frame, 0, 6.0f);
                }
            }
        }
        if (hero->f1D0C != 0) {
            hero->f640 = 1.0f;
        } else {
            if (hero->f1D0E != 0) {
                if (hero_moby->f44 < hero->f1D40) {
                    if (hero->state == 0xE && hero->anim_frame < 37.0f) {
                        func_00476080(&hero->f640, 1.0f, 0.21600002f);
                    } else {
                        hero->f1D1E = func_005244B8(hero, 60.0f, hero->f1D90, -1.0f);
                        func_005146F8(hero, hero->f1D3C, hero->f1D1E, hero->f1D84, 0.28800002f);
                    }
                    if (!slam) {
                        s32 frame = (s32)hero->f1D40 + 2;
                        if (hero->f640 > 1.8f) {
                            hero_set_anim(hero, hero_moby->anim_id, frame, 0, hero->f1D1E + 3);
                        }
                    }
                    hero->f640 = ((hero->f640 > 0.2f ? hero->f640 : 0.2f) < 2.7f ? (hero->f640 > 0.2f ? hero->f640 : 0.2f) : 2.7f);
                }
                if (hero->state == 9 && hero->f1D3C - hero->anim_frame > 6.0f && (hero_moby->anim_id == 0xC ? 1 : hero_moby->anim_id == 0xD)
                    && hero->f1780 < times(times(D_003D3898.f18, 0.020000001f), 0.1f) * hero->f2FC0 && hero->f1B4 < 0.050000004f) {
                    f32 rate = 7.0f / hero->f640;
                    hero_set_anim(hero, 0xE, ((s32)hero->anim_frame + 4) / 2, 0, (rate < 8.0f ? rate : 8.0f));
                    hero->state = 7;
                }
                if ((s32)hero->anim_frame == (s32)hero->f1D3C) {
                    if (hero->ground_distance > 1.25f) {
                        hero->methods->set_state(hero, 6, 1, 0, 1);
                    } else {
                        hero->moby->f48 = 0;
                        hero->f640 = 0.0f;
                    }
                }
            }
        }
        if (hero->f1D0C != 0) {
            if (hero->state == 0xA) {
                if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 9, 0, 0, -2.0f);
                    hero->f1A0 = vu0_scale_xyz(hero->f1A0, vu0_const_x(0x3F4CCCCD));
                }
                break;
            }
            if (hero->f438 == 0 && hero->f3BA == 0 && func_00490330(func_004913B8(0x40, hero->player_index), 7, 0, hero->pad) != 0 && hero->airborne_frames < 3) {
                if ((hero->f5F4 != 0 || ((kind = hero->f1AE0) == 1 && func_00490330(0x28, 2, 0, hero->pad) != 0 && func_005167E8(hero) != kind && func_005167E8(hero) != 0xF)) && hero->state != 0x10 && hero->stick_magnitude > 0.9f && func_00522270(hero) != 2 && (D_00171DB8.fA8[hero->player_index] != 2 || hero->f5F7 != 3)) {
                    hero->methods->set_state(hero, 0xB, 1, 0, 1);
                } else if (D_003D3898.fC * hero->f2FC0 < hero->f1780 && angle_distance(hero->stick_angle, hero->rotation.f[2]) < 1.0471976f
                           && times(times(D_003D3898.f18 * hero->f2FC0, 0.020000001f), 0.85f) < hero->f1B4) {
                    hero->methods->set_state(hero, 9, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 7, 1, 0, 1);
                }
                break;
            }
        }
        if (hero->f1D0C >= 2 && hero->state != 0xA) {
            func_00523310(hero);
        } else if (hero->f1D0E != 0 && hero->state_frames >= hero->f1D9A && hero->ground_distance > hero->f1D80) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
        }
        if (hero->state == 0x10 && hero->state_frames >= 0x33 && hero->ground_distance > 1.5f) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if ((hero->state == 0xA || hero->state == 0x10) && hero->state_frames >= 0x16 && hero->f2FA != 0) {
            hero->f1D96 = 0x11;
        }
        {
            s32 wait = hero->state == 0x10 ? 7 : 0x11;
            s32 n;
            if (hero->state == 0xE && hero->ground_distance > 4.0f) {
                if (hero->f1D0E == 0 && hero->f640 < 1.3f) {
                    func_00476080(&hero->f640, 1.3f, 0.120000005f);
                }
                wait = 0xE;
                hero->f1D96 = 0xE;
            }
            n = hero->state_frames - 4;
            n = n < 2 ? 2 : n;
            n = n > 0x19 ? 0x19 : n;
            if (hero->f1D0C == 0 && hero->f1D0F == 0) {
                if (func_00490330(func_004913B8(0x40, hero->player_index), n, 0, hero->pad) != 0 || hero->state == 0xE || hero->state == 0xF || hero->state == 0xD) {
                if (hero->state != 0xE && (hero->f438 == 0 || (hero->ground_distance < 0.4f) == 0) && hero->f1D9F != 0
                    && hero->state_frames >= 0x9 && (hero->f1D0E == 0 || (hero->ground_distance > 0.7f && fabs_asm(func_00525D80(hero, &hero->velocity)) < 0.11600001f))) {
                    hero->methods->set_state(hero, 0xE, 1, 0, 1);
                } else if (hero->f2E2C == 0 && (hero->pad->f1A0 & func_004913B8(0x40, hero->player_index)) && wait < hero->state_frames && hero->f1D96 < hero->state_frames) {
                    f32 h = 0.6f;
                    if (hero->state == 9 || hero->state == 7) {
                        h = 1.0f;
                    }
                    if (hero->state == 0xE) {
                        h = 1.5f;
                    }
                    if (h < hero->ground_distance) {
                        hero->methods->set_state(hero, 8, 1, 0, 1);
                    }
                }
                }
            }
        }
        if (hero->f1DC8 != 0 && hero->state != 0xB) {
            hero->methods->set_state(hero, 0x17, 1, 0, 1);
        }
        break;
    }
    case 0x90:
        if (hero->state_frames >= 0x22) {
            if (hero->health <= 0.0f) {
                hero->methods->set_state(hero, 0x39, 1, 0, 1);
            } else {
                hero->methods->set_state(hero, 0, 1, 0, 1);
            }
        }
        break;
    case 0x16:
        if (hero->anim_frame > 16.0f && hero->airborne_frames != 0 && hero->ground_distance > 1.0f) {
            if (hero->f25D8 == 0x8F) {
                if (hero->health <= 0.0f) {
                    hero->methods->set_state(hero, 0x76, 1, 0, 1);
                    break;
                }
                hero->methods->set_state(hero, 0x8F, 0, 0, 1);
                hero_set_anim(hero, 0x6F, 0, 0, 9.0f);
                break;
            }
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (hero->state_frames >= 0x17) {
            if (hero->health <= 0.0f) {
                if (hero->f435 != 0) {
                    hero->methods->set_state(hero, 0x7B, 1, 0, 1);
                } else if (hero->f25D8 == 0x8F) {
                    hero->methods->set_state(hero, 0x76, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 0x39, 1, 0, 1);
                }
                break;
            }
            if (hero->f2ED0 != 0) {
                hero->methods->set_state(hero, 0x1D, 1, 0, 1);
                break;
            }
            if (hero->f25D8 == 0x8F) {
                hero->methods->set_state(hero, 0x8F, 1, 0, 1);
                break;
            }
            func_0051E7E8(hero, 0.2f);
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    case 0x8E:
        if (hero->anim_flags & 2) {
            hero_set_anim(hero, 0x36, 0, 0, 2.0f);
        }
        if (hero->state_frames >= 0x33 || (hero->is_local == 0 && hero->state_frames >= 0x22)) {
            func_0051AA80(hero, 0);
        }
        break;
    case 0x1:
    case 0x1D: {
        s32 now;

        if (hero->airborne_frames >= 4 && hero->ground_distance > 0.4f) {
            if (hero->f25D8 != 8 || hero->state_frames >= 0xC) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            }
            break;
        }
        if (hero->f2ECE != 0) {
            if (hero->anim_frame > 34.0f || hero->gadgets[0].item_id != 1) {
                hero->f2ECE = 0;
            }
            if (func_0051C2B0(hero, 32.0f) != 0) {
                hero_throw_held_item(hero);
            }
            break;
        }
        now = hero_moby->anim_id;
        if (now != func_00513728(hero, 0) && (hero->anim_flags & 2) && !firing(hero)) {
            hero->f265A = 0;
            hero_set_anim(hero, func_00513728(hero, 0), 0, 0, -2.0f);
        }
        if (hero->f2658 == 0 || hero->f2662 != 0) {
            if (hero->f2ECD == 0) {
                func_004913B8(8, hero->player_index);
            }
            if (!(hero->pad->f1A0 & func_004913B8(8, hero->player_index)) && hero->moby->anim_id != 0 && hero->moby->anim_id != 6) {
                hero->f2ECD = 0;
            }
        }
        if (!(hero->pad->f1A0 & func_004913B8(4, hero->player_index)) || (hero->is_local != 0 && func_00497A90(hero->methods->get_player_index(hero)) != 0)) {
            s32 want;
            s32 frames;

            func_004913B8(8, hero->player_index);
            if (D_00171DB8.fA8[hero->player_index] != 0) {
                hero->f2F9C = 0x11;
            }
            hero->methods->set_state(hero, 0, 0, 0, 1);
            want = func_00513728(hero, 1);
            if (hero->gadgets[0].item_id == 1) {
                want = hero->gadgets[0].f1A == 0 ? want : 0x2D;
            }
            frames = hero->moby->anim_id == 0x2D ? 0xA : 7;
            if (hero->moby->anim_id != want) {
                if (want == 0x2D) {
                    hero->methods->set_state(hero, 0x15, 1, 0, 1);
                    hero_set_anim(hero, 0x2D, 1, 0, frames);
                } else {
                    hero_set_anim(hero, want, 0, 0, frames);
                }
            }
            D_003D74B8[0] = 0;
        }
        break;
    }
    case 0x1F:
        if (hero->gadgets[0].moby != NULL && hero->f64C == 0 && hero->anim_frame > 20.0f) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    case 0x22:
        if (hero->anim_frame > 19.0f && func_00490330(func_004913B8(0x40, hero->player_index), 0x9, 0, hero->pad) != 0) {
            func_004913B8(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->anim_frame >= 21.0f) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    }
end:
    if (previous_state_type != hero->state_type) {
        func_00514048(hero);
    }
    if (previous_sub_state != hero->sub_state) {
        hero->f378 = 0;
    }
    if (previous_anim != hero_moby->anim_id) {
        hero->f37C = 0;
    }
}
