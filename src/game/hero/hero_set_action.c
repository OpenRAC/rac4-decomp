/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Player Player;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) ZeroVec;

typedef struct MobyClass { u8 p0[0x74]; s32 f74; u8 p78[0x12C - 0x78]; s32 f12C; } MobyClass;
typedef struct Moby {
    u8 p0[0x10];
    union { vu0_q f10; struct { f32 x10, x14, f18, x1C; } v; } u10;
    u8 p20[4];
    MobyClass *moby_class;
    u8 p28[4];
    u8 f2C;
    u8 p2D[0x54 - 0x2D];
    u8 anim_seq;
    u8 p55[0x9C - 0x55];
    s32 f9C;
    u8 pA0[0xAC - 0xA0];
    void *fAC;
    u8 pB0[0xBC - 0xB0];
    s16 o_class;
    u8 pBE[0xD0 - 0xBE];
    vu0_q fD0;
    u8 pE0[0xF8 - 0xE0];
    f32 yaw;
} Moby;
typedef struct ActionTable { u8 p0[0x38]; void (*f38)(Player *); s32 (*f3C)(Player *, s32, s32, s32, s32); } ActionTable;
typedef struct DamageRecord { u8 p0[0x2C]; f32 amount; } DamageRecord;
typedef struct Camera { u8 p0[0x18]; f32 yaw; u8 p1C[0x460 - 0x1C]; s32 f460; } Camera;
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
    ActionTable *actions;
    u8 p18[0x8];
    vu0_q f20;
    u8 p30[0x70];
    union { vu0_q fA0; struct { f32 xA0, xA4, fA8, xAC; } vA0; } uA0;
    f32 rot_x;
    f32 rot_y;
    f32 yaw;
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
    f32 ground_height;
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
    s32 action_timer;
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
    f32 target_yaw;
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
    s16 combo_step;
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
    f32 jump_start_height;
    f32 f1D04;
    u8 p1D08[0x4];
    u8 f1D0C;
    u8 f1D0D;
    u8 f1D0E;
    u8 f1D0F;
    f32 f1D10;
    f32 f1D14;
    f32 jump_height;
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
    f32 jump_gravity;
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
    Moby *held_moby;
    u8 p22F4[0x1C];
    s32 f2310;
    s32 f2314;
    s32 gadget_id;
    u8 p231C[0x4C];
    s32 f2368;
    u8 p236C[0x258];
    f32 time_scale;
    u8 p25C8[0x4];
    s32 f25CC;
    s32 f25D0;
    s32 action_group;
    s32 previous_action;
    s32 previous_group;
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
    u8 is_local;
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
    f32 health;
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
    Moby *moby;
    u8 p2EF4[0x8];
    Camera *camera;
    s32 f2F00;
    u8 p2F04[0xC];
    s32 player_index;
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
extern F4 D_0021DDEC, seconds_per_frame, seconds_per_frame_squared;
typedef struct { s32 v; } S4;
extern S4 is_online_game;
extern s32 D_0021EDD8, current_level, current_challenge_index, D_0021EE2C;
extern s32 D_002120F8[];
extern u32 D_0021DA70;
extern s32 D_00221E60, D_00221E68;
extern s32 D_00220BC0[2];
extern u8 D_003D3878[], D_00220D30[8];
extern AttackData hero_attack_timings[];
extern DamageSlot damage_queue[];
extern ProgressEntry D_001F76C8[];
extern s32 D_002212B0[2];
extern GameSettings D_00171D38;
extern Session online_session_state;
extern s32 func_00438C90(s32, s32);
extern void func_00438CD0(s32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 message_request_once(s32, s32, s32);
extern void func_00461240(s32);
extern void *class_vtable_get(s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_anim(void *, s32, s32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern DamageRecord *moby_damage_get(Moby *, s32, s32);
extern void func_004790C0(Moby *, void *);
extern void func_004790E8(void *, s32, s32, f32);
extern void func_004794F0(void *);
extern s32 func_0048F878(s32, s32, s32, s32);
extern s32 step_index(Path *, s32, s32, s32);
extern s32 func_00495518(Path *, vu0_q *, s32 *, f32 *, f32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void func_004E8458(s32, s32, s32, f32, f32, f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 hero_is_health_low(Player *);
extern s32 func_00512650(Player *, s32);
extern void hero_take_damage(Player *, f32);
extern void func_00512D50(Player *, u8, s32, s32, s32);
extern void func_00512F70(Player *);
extern void func_005142D0(Player *, s32, s32, s32);
extern void func_00514A58(Player *);
extern s32 func_00515718(Player *);
extern s32 func_00515740(Player *);
extern f32 hero_get_history_value(Player *, s32);
extern void func_005168E0(Player *);
extern s32 func_0051ADF0(Player *, Moby *);
extern void hero_read_stick_movement(Player *, s32, f32);
extern void func_0051D668(Player *, f32);
extern void hero_pick_lock_on_target(Player *, f32, f32, f32);
extern f32 hero_local_heading(Player *, void *, s32);
extern s32 hero_play_sound(Player *, s32, s32);
extern void func_0051FCF8(Player *);
extern s32 func_005210B0(Player *);
extern void func_00521250(Player *);
extern s32 hero_had_recent_action(Player *, s32, s32);
extern s32 func_00521358(Player *, s32, s32);
extern s32 func_005225D0(Player *);
extern void func_00522928(Player *, u8, s32, s16, s32, void *);
extern void hero_set_anim(Player *, s32, s32, f32, s32);
extern f32 hero_get_ground_speed(Player *, vu0_q *);
extern void func_00524BF0(Player *, vu0_q *, vu0_q *, f32);
extern void func_00525650(Player *);
extern void func_005256E0(Player *, s32);
extern void func_00525910(Player *);
extern s32 func_005271C0(Player *);
extern void weapon_remove_ammo(s32, s32, s32);
extern void func_0054A850(s32, Moby *, Moby *);
extern s32 func_0054A870(s32, Moby *);
extern s32 func_0054A890(s32, Moby *);
extern s32 dme_send_app(u8, s32, s32, s32, s32, void *);

/* Scales a swing rate by the value at D_0021DDEC and the hero's time scale. */
static __inline__ f32 swingRate(Player *hero, f32 value) { return D_0021DDEC.v * value * hero->time_scale; }
/* Turns a per-second speed into a per-frame one, including the hero's time scale. */
static __inline__ f32 speedRate(Player *hero, f32 speed) { return seconds_per_frame.v * speed * hero->time_scale; }
/* Turns a per-second-squared acceleration into a per-frame one, including the hero's time scale. */
static __inline__ f32 fallRate(Player *hero, f32 accel) { return seconds_per_frame_squared.v * accel * hero->time_scale; }
/* Returns the greater of two floats. */
static __inline__ f32 larger(f32 a, f32 b) { return a < b ? b : a; }
/* Returns the lesser of two floats. */
static __inline__ f32 smaller(f32 a, f32 b) { return a > b ? b : a; }
/* Raises the x component of v to at least the x component of a. */
static __inline__ vu0_q max_x(vu0_q v, vu0_q a) { __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
/* Lowers the x component of v to at most the x component of a. */
static __inline__ vu0_q min_x(vu0_q v, vu0_q a) { __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
/* Raises the y component of v to at least the x component of a. */
static __inline__ vu0_q max_y(vu0_q v, vu0_q a) { __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
/* Lowers the y component of v to at most the x component of a. */
static __inline__ vu0_q min_y(vu0_q v, vu0_q a) { __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
/* Raises the z component of v to at least the x component of a. */
static __inline__ vu0_q max_z(vu0_q v, vu0_q a) { __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
/* Lowers the z component of v to at most the x component of a. */
static __inline__ vu0_q min_z(vu0_q v, vu0_q a) { __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(a)); return v; }
/* Returns the square root of sum computed into the x component, using saved as scratch space. */
static __inline__ vu0_q root_x(vu0_q *saved, vu0_q sum, vu0_q squared) {
    return vu0_sqrt_into(sum, saved, squared);
}
/* Returns the length of the xyz part of a vector, in x. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2], weight = vu0_ones();
    v = vu0_mul(v, v);
    return root_x(saved, vu0_sum_xyz(v, weight), v);
}
/* Returns the distance between two points in xyz, in x. */
static __inline__ vu0_q distance(vu0_q *a, vu0_q *b) {
    vu0_q saved[2], other = *b, weight = vu0_ones(), v;
    v = vu0_square(vu0_sub_xyz(*a, other));
    return root_x(saved, vu0_sum_xyz(v, weight), v);
}
/* Returns the horizontal (xy) length of a vector, in x. */
static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    v = vu0_sum_xy(vu0_square(v));
    return vu0_sqrt_into(v, saved, v);
}
/* Returns the dot product of the xyz parts of two vectors, in x. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    a = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    saved[0] = a;
    return a;
}
/* Returns the horizontal heading angle from one point to another. */
static __inline__ f32 yaw_to(vu0_q from, vu0_q to) { return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from)); }
/* Returns v with its z component replaced by a float. */
static __inline__ vu0_q set_z_float(vu0_q v, f32 z) { return vu0_set_z(v, vu0_float_x(z)); }
/* Returns a horizontal vector with the given heading angle and radius. */
static __inline__ vu0_q polar(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;
    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0));
}
/* Tells whether any component of a position is outside the range 2 to 1021. */
static __inline__ s32 outsideBounds(vu0_q position) {
    return vec_x(position) < 2.0f || vec_x(position) > 1021.0f || vec_y(position) < 2.0f || vec_y(position) > 1021.0f || vec_z(position) < 2.0f || vec_z(position) > 1021.0f;
}
/* Tells whether the hero is in action 1 or 0x1D. */
static __inline__ s32 isIdleAction(Player *hero) { s32 result = 0; if (hero->f25CC == 1 || hero->f25CC == 0x1D) result = 1; return (u8)result; }
/* Tells whether the hero is below the height z. */
static __inline__ s32 isBelow(Player *hero, f32 z) { s32 result = vu0_lane_z(hero->uA0.fA0) < z; return (u8)result; }
/* Tells whether the recorded jump start height is below z. */
static __inline__ s32 isBelowStart(Player *hero, f32 z) { s32 result = hero->jump_start_height < z; return (u8)result; }
/* Tells whether the ground height is under the z of the point at f2CD0 or the hero is in action
   group 0. */
static __inline__ s32 needsReset(Player *hero) { s32 result = 0; if (hero->ground_height < vu0_lane_z(hero->f2CD0) || hero->action_group == 0) result = 1; return (u8)result; }
#define STRAFING(p) ((p->f5F4 || (p->f1AE0 == 1 && func_0048F878(0x28, 2, 0, p->f2F00) && func_00515718(p) != 1 && func_00515718(p) != 0xF)) && p->f25CC != 0x10)
/* Returns the moby the hero holds when f2314 is 2, otherwise NULL. */
static __inline__ Moby *heldItem(Player *hero) { Moby *item = NULL; if (hero->f2314 == 2) item = hero->held_moby; return item; }
/* Returns an angle difference for the current aim: from the point at f1810 when f2659 is set,
   otherwise between the stored attack yaw and the hero yaw. */
static __inline__ f32 aimOffset(Player *hero) {
    if (hero->f2659) return hero_local_heading(hero, &hero->f1810, 0);
    return angle_distance(hero->f183C, hero->yaw);
}
/* Returns the pending damage record of a moby that matches the mask, or NULL when the moby owns
   no damage slot. */
static __inline__ DamageRecord *mobyDamage(Moby *moby, s32 mask, s32 keep) {
    if (moby->f2C == 0xFF || (moby->f2C + damage_queue)->f3C != moby) return NULL;
    return moby_damage_get(moby, mask, keep);
}
/* Updates a progress entry: keeps the highest value of D_0021DA70 and sets the bit of the
   current level (modulo 20) along with the top bit. */
static __inline__ void recordUse2(ProgressEntry *entry) {
    if (entry->maximum < D_0021DA70) entry->maximum = D_0021DA70;
    entry->levels = entry->levels | (1 << ((current_level - 1) % 20)) | 0x80000000;
}
/* Sends the hero's position and rotation with the given state to the other players, unless the
   session's f258 is set. */
static __inline__ void sendState(Player *hero, u8 state) {
    StateMessage message;
    message.player = hero->player_index;
    message.state = state;
    message.f2 = hero->f31CD;
    message.f3 = hero->f31CE;
    message.pos[0] = vec_x(hero->uA0.fA0);
    message.pos[1] = vec_y(hero->uA0.fA0);
    message.pos[2] = vec_z(hero->uA0.fA0);
    message.rot[0] = hero->rot_x;
    message.rot[1] = hero->rot_y;
    message.rot[2] = hero->yaw;
    if (online_session_state.f258 == 0) dme_send_app(online_session_state.f7F8, online_session_state.f8, -1, D_002120F8[0], 0x1C, &message);
}
/* Sends the hero's current action, position and rotation to the other players, unless the
   session's f258 is set. */
static __inline__ void sendAction(Player *hero) {
    StateMessage message;
    message.player = hero->player_index;
    message.state = hero->f25CC;
    message.f2 = hero->f31CD;
    message.f3 = hero->f31CE;
    message.pos[0] = vec_x(hero->uA0.fA0);
    message.pos[1] = vec_y(hero->uA0.fA0);
    message.pos[2] = vec_z(hero->uA0.fA0);
    message.rot[0] = hero->rot_x;
    message.rot[1] = hero->rot_y;
    message.rot[2] = hero->yaw;
    if (online_session_state.f258 == 0) dme_send_app(online_session_state.f7F8, online_session_state.f8, -1, D_002120F8[0], 0x1C, &message);
}
/* Changes the hero's action: resets the per-action flags, sets up its movement and jump values,
   optionally starts its animation and tells other players. Returns 0 when the change is refused
   (unless forced) or redirected to another action, otherwise 1; arg4 only matters for action
   0x76. */
s32 hero_set_action(Player *hero, s32 action, s32 play_anim, s32 force, s32 arg4) {
    Moby *moby;
    s32 previous_step;
    u8 old2666, old266C;
    if (!force && !func_00521358(hero, action, play_anim)) return 0;
    moby = hero->moby;
    func_00521250(hero);
    previous_step = hero->f25D0;
    old2666 = hero->f2666;
    old266C = hero->f266C;
    hero->f25CC = action;
    hero->f25D0 = 0;
    if (hero->f2662 == 1) hero->f2662 = 0;
    hero->f2664 = 0;
    hero->f2ECE = 0;
    hero->f2ECF = 0;
    hero->f2ED0 = 0;
    if (!isIdleAction(hero)) hero->f2ECD = 0;
    if (hero->f25CC == 0x66) hero->f1C34 = 0;
    hero->moby->f9C = 0;
    hero->f2672 = 0;
    hero->f2666 = 0;
    hero->f2669 = 0;
    hero->f2663 = 0;
    if (hero->f2F0) hero->f266C = 0;
    func_004794F0(hero->f2030);
    if (hero->f3BE == 0) func_00438CD0(hero->f2F00);
    hero->f1778 = 0;
    switch (action) {
    case 0x0:
        hero->action_group = 0;
        hero->f2DDC = 0;
        if (hero->gadget_id == 3) func_005168E0(hero);
        hero->f1870 = rand_int(0x32, 0x64);
        func_00514A58(hero);
        hero->f1A0 = hero->f160;
        if (hero->f438 && hero->f2FC == 0) { hero->actions->f3C(hero, 0x78, 1, 0, 1); return 0; }
        hero->f1778 = 0x68;
        if (play_anim) hero_set_anim(hero, func_00512650(hero, 0), 0, -1.0f, 0);
        break;
    case 0x95:
        hero->f1A0 = hero->f160;
        hero->action_group = 0;
        hero->f2DDC = 0;
        if (hero->f438 && hero->f2FC == 0) { hero->actions->f3C(hero, 0x78, 1, 0, 1); return 0; }
        hero_set_anim(hero, 0x58, 0, -4.0f, 0);
        break;
    case 0x96:
        hero->f1A0 = hero->f160;
        hero->action_group = 0;
        hero->f2DDC = 0;
        if (hero->f438 && hero->f2FC == 0) { hero->actions->f3C(hero, 0x78, 1, 0, 1); return 0; }
        hero_set_anim(hero, 0x59, 0, -4.0f, 0);
        break;
    case 0x97:
        hero->f1A0 = hero->f160;
        hero->action_group = 0;
        hero->f2DDC = 0;
        if (hero->f438 && hero->f2FC == 0) { hero->actions->f3C(hero, 0x78, 1, 0, 1); return 0; }
        hero_set_anim(hero, 0x5A, 0, -4.0f, 0);
        break;
    case 0x66:
        hero->action_group = 0;
        qzero_r(&hero->f1A0);
        hero->f2DDC = 0;
        func_0051D668(hero, 0.0f);
        hero->f1778 = 0x68;
        if (play_anim) hero_set_anim(hero, func_00512650(hero, 0), 0, -1.0f, 0);
        break;
    case 0x39:
    case 0x94:
        if (!hero->is_local) hero->f3F8 = 10;
        hero->action_group = 0x14;
        hero->f1A0 = hero->f160;
        hero->f2ED7 = 0;
        hero->f2DDC = 0;
        if (play_anim) {
            hero_set_anim(hero, 0x3A, 0, 12.0f, 0x18);
            func_00525910(hero);
        }
        break;
    case 0x7F:
        hero->action_group = 0x14;
        hero->f2DDC = 0;
        hero_take_damage(hero, 50.0f);
        hero->f1A0 = hero->f160;
        hero->f1A0 = vector_limit_length(hero->f1A0, 0.058333337f);
        if (play_anim) hero_set_anim(hero, 0x3B, 0, 12.0f, 0);
        break;
    case 0x90:
        hero->action_group = 7;
        hero->f2DDC = 0;
        hero->actions->f38(hero);
        func_0051FCF8(hero);
        if (play_anim) hero_set_anim(hero, 0x3B, 0, 12.0f, 0);
        break;
    case 0x7E:
        hero->action_group = 0x14;
        hero->f2DDC = 0;
        hero_take_damage(hero, 50.0f);
        hero->f1C50 = 0; hero->f2666 = 1; hero->f1C44 = vu0_lane_z(hero->u150.f150) * 0.2f; hero->f1C4C = hero->ground_height - 0.37f; hero->f1C44 = larger(hero->f1C44, -0.116666675f); hero->f1C40 = vu0_lane_z(hero->uA0.fA0) - hero->f1C4C;
        if (play_anim) hero_set_anim(hero, 0x4B, 0, 11.0f, 0);
        break;
    case 0x7A:
        hero->action_group = 0x19;
        hero->f3A0 = 10000;
        hero->f2DDC = 0;
        if (is_online_game.v == 1) hero_play_sound(hero, 0x3E, 0);
        else hero_play_sound(hero, 0x2B, 0);
        hero->f1778 = 0x68;
        if (play_anim) hero_set_anim(hero, 0x39, 0, 8.0f, 0);
        break;
    case 0x99: {
        u8 outside;
        hero->action_group = 0x14;
        hero->f2DDC = 0;
        if (D_00171D38.fA8[hero->player_index] == 2) func_005256E0(hero, 1);
        outside = outsideBounds(hero->uA0.fA0);
        if (outside) {
            hero->uA0.fA0 = max_x(hero->uA0.fA0, vu0_const_x(0x40000000));
            hero->uA0.fA0 = min_x(hero->uA0.fA0, vu0_const_x(0x447F4000));
            hero->uA0.fA0 = max_y(hero->uA0.fA0, vu0_const_x(0x40000000));
            hero->uA0.fA0 = min_y(hero->uA0.fA0, vu0_const_x(0x447F4000));
            hero->uA0.fA0 = max_z(hero->uA0.fA0, vu0_const_x(0x40000000));
            hero->uA0.fA0 = min_z(hero->uA0.fA0, vu0_const_x(0x447F4000));
        }
        break;
    }
    case 0x36:
        hero->action_group = 0x12;
        hero->f2666 = 1;
        hero->f2DDC = 0;
        hero->f1E4A = 0;
        if (hero->previous_group == 0x11) {
            func_005142D0(hero, 3, 10, 0);
            if (D_00221E60) func_004E8458(D_00221E60, D_00221E68, 0, vec_x(hero->uA0.fA0), vec_y(hero->uA0.fA0), 0.4f, 0.3f);
        } else if (vu0_lane_z(hero->u150.f150) < -0.008333334f) { s32 drops = fabs_asm(vu0_lane_z(hero->u150.f150)) * 300.0f;
            func_005142D0(hero, 3, drops > 40 ? 40 : drops, 1);
            if (D_00221E60) func_004E8458(D_00221E60, D_00221E68, 0, vec_x(hero->uA0.fA0), vec_y(hero->uA0.fA0), 0.5f, -0.4f);
            hero->f1E4A = 0x4B;
        }
        hero->f1C48 = 0; hero->f1C44 = vu0_lane_z(hero->u150.f150) * 0.37f; hero->f1C44 = larger(hero->f1C44, -0.116666675f); hero->f1C40 = (vu0_lane_z(hero->uA0.fA0) - hero->ground_height) - -0.12f; hero->f1C50 = 0; hero->f1C4C = hero->ground_height; hero->f1A0 = hero->f160; hero->f1A0 = vu0_set_z(hero->f1A0, vu0_const_x(0));
        hero->f1A0 = vector_limit_length(hero->f1A0, 0.09166667f);
        hero->f1778 = 0x68;
        if (play_anim) hero_set_anim(hero, 0x18, 0, 22.0f, 0);
        break;
    case 0x35:
        hero->action_group = 0x12;
        hero->f2DDC = 0;
        hero->f1E3C = 0;
        hero->f2666 = 1;
        hero->f1C48 = 0x2D;
        hero->f1778 = 0x68;
        if (play_anim) hero_set_anim(hero, 0x19, 0, 17.0f, 0);
        break;
    case 0x1:
        hero->f2DDC = 4;
        hero->action_group = 0;
        if (hero->previous_group == 0xC) hero->f2ECD = 1;
        func_00525650(hero);
        if (!hero->f2658) {
            s32 seq = func_00512650(hero, 1);
            if (hero->moby->anim_seq != seq && play_anim) hero_set_anim(hero, seq, 0, 18.0f, 0);
        }
        break;
    case 0x2:
    case 0x72:
        hero->action_group = 1;
        hero->f2DDC = 0;
        if (hero->previous_group != 4 && hero->f25E8 != 4) hero->f1784 = hero_get_ground_speed(hero, &hero->f160);
        hero->f1C70 = hero->f20;
        hero->f1C90 = 0;
        hero->f1C88 = hero->yaw;
        hero->f1784 = smaller(hero->f1784, 0.116666675f);
        hero->f1C8F = 0;
        hero_read_stick_movement(hero, 0, 1.0f);
        if (angle_distance(hero->yaw, hero->target_yaw) > 1.5707964f &&
            (hero->previous_group == 4 || hero->previous_action == 3 || hero->f25E4 == 3)) hero->f1784 = 0.0f;
        hero->f1778 = 0x68;
        if (hero->f438 && (hero->f2FC == 0 || hero->f2CC < 0.3f)) { hero->actions->f3C(hero, 0x78, 1, 0, 1); return 0; }
        if (hero->f2661 || hero->f25CC == 0x72) {
            hero->f25CC = 0x72;
            hero_set_anim(hero, !hero->moby->moby_class->f74 ? 6 : 0xB, 0, 8.0f, 0);
            break;
        }
        hero->f25D0 = 0;
        hero->f1C8C = 0;
        hero->f1C8E = 0;
        if (play_anim) {
            s32 frames = 8;
            if (hero_is_health_low(hero)) frames = 12;
            if (hero->f25E4 == 0x22 || hero->previous_action == 0x22) frames = 15;
            if (hero->f25E4 == 0x85 || hero->previous_action == 0x85) frames = 15;
            if (hero->previous_action == 0x13 || hero->previous_action == 0x91) frames = 13;
            if (hero->f25E4 == 6 || hero->f25E4 == 0x2C) frames = 18;
            if (hero->f25E8 == 4 && hero->f1D0C > 5) frames = 13;
            if (hero->f2E08 > 0.18f) hero->f25D0 = -1;
            {
                s32 seq;
                s32 step = 1; if (hero->f25D0 >= 0) step = hero->f25D0;
                hero_set_anim(hero, hero->f25D0 + 6, D_00220BC0[step], frames, 0);
                seq = hero->f25D0 + 6; if (hero->gadget_id == 2 && seq == 7) hero_set_anim(hero, 0x56, D_00220BC0[step], frames, 0);
            }
        }
        break;
    case 0x7D: {
        s32 frames;
        hero->action_group = 0x1C;
        hero->f1778 = 0x68;
        hero->f130 = hero->u150.f150;
        hero->f2DDC = 0;
        hero->f1E04 = 0;
        if (hero->f2368 != 0x11) { hero->f26A8 = hero->f2368; hero->f2678 = 0x11; }
        frames = -2;
        if (play_anim) hero_set_anim(hero, 0x17, 0, frames, 0);
        break;
    }
    case 0x64:
        hero->action_group = 1; hero->f2DDC = 0; vu0_store_x(&hero->f1784, length_xy(hero->f160)); hero->f2664 = 1;
        func_005168E0(hero);
        if (play_anim) {
            hero_set_anim(hero, hero->f25D0 + 6, D_00220BC0[hero->f25D0], 8.0f, 0);
            { s32 seq = hero->f25D0 + 6; if (hero->gadget_id == 2 && seq == 7) hero_set_anim(hero, 0x56, D_00220BC0[hero->f25D0], 8.0f, 0); }
        }
        break;
    case 0x3:
        hero->action_group = 1;
        hero->f1A0 = hero->f160;
        hero->f2DDC = 0;
        if (hero->f438 && hero->f2FC == 0) { hero->actions->f3C(hero, 0x78, 1, 0, 1); return 0; }
        if (func_005225D0(hero)) return 0;
        if (play_anim) {
            s32 seq = 0xA;
            f32 frame = hero->f658;
            if ((moby->anim_seq == 7 || moby->anim_seq == 0x56) && frame > 3.0f && frame < 16.0f) seq = 9;
            hero_set_anim(hero, seq, 4, 9.0f, 0);
        }
        break;
    case 0x65:
        hero->action_group = 1;
        hero->f2DDC = 0;
        hero->f1784 = hero_get_ground_speed(hero, &hero->f160);
        hero->f1A0 = hero->f160;
        if (play_anim) {
            s32 seq = 0xA;
            f32 frame = hero->f658;
            if ((moby->anim_seq == 7 || moby->anim_seq == 0x56) && frame > 3.0f && frame < 16.0f) seq = 9;
            hero_set_anim(hero, seq, 4, 9.0f, 0);
        }
        break;
    case 0x8C:
        hero->action_group = 0x21;
        hero->f2DDC = 0;
        hero->target_yaw = yaw_to(hero->uA0.fA0, hero->f1F10->u10.f10);
        hero->f1F1C = 0;
        if (play_anim) hero_set_anim(hero, 0x21, 2, 5.0f, 0);
        break;
    case 0x8D:
        hero->action_group = 0x21;
        hero->f2664 = 1;
        hero->f2DDC = 0;
        break;
    case 0x23: {
        Moby *target;
        s32 owner;
        hero->action_group = 0xD;
        hero->f2DDC = 7;
        hero->target_yaw = yaw_to(hero->uA0.fA0, hero->f1EA4->u10.f10);
        if (hero->previous_action == 0x28) hero->f1A0 = hero->f130;
        target = hero->f2EC;
        owner = hero->f26E4;
        if (target && target->o_class == 0x206B && angle_distance(hero->yaw, target->yaw) < 0.7853982f) {
            if (hero->held_moby && hero->held_moby->o_class == 0x20F7) func_0054A850(owner, hero->held_moby, target);
            else func_0054A870(owner, target);
            hero->f2F54 = target;
        }
        if (play_anim) hero_set_anim(hero, 0x21, 2, 5.0f, 0);
        break;
    }
    case 0x24:
        hero->action_group = 0xD;
        hero->f2DDC = 7;
        hero->f1EA0 = 0;
        hero->f1EB4 = 0;
        hero->f2664 = 1;
        if (play_anim) hero_set_anim(hero, 0x22, 0, 10.0f, 0);
        break;
    case 0x25:
        hero->action_group = 0xD; hero->f2DDC = 7; hero->f1EA0 = 0; hero->f1EB4 = 0; hero->f2664 = 1; vu0_store_x(&hero->f1EBC, distance(&hero->uA0.fA0, &hero->f1EA4->u10.f10));
        if (play_anim) hero_set_anim(hero, 0x22, 1, 5.0f, 0);
        break;
    case 0x2B:
        hero->action_group = 0xE; hero->f2DDC = 7; hero->f1ED4 = hero->f1ED0; hero->f1EDC = 0; hero->f1EE8 = 0.0f; hero->f1EFC = 0; hero->f1EFE = 1; hero->f2664 = 1; hero->f1EF4 = 0; hero->f1EF8 = 0; hero->f1F04 = swingRate(hero, 0.025f); hero->f1F08 = swingRate(hero, 0.33f); hero->f1F0C = speedRate(hero, 11.0f); qzero_r(&hero->fC0); hero->f3C2 = 0x28;
        if (hero->f1ED4) {
            SwingVars *vars = (SwingVars *)hero->f1ED4->fAC;
            hero->f1EE0 = vars->f4;
            if (vars->f10 == hero->f1EE8) vars->f14 = vars->fC; else vars->f14 = vars->f10;
            if (vars->f24 != 0.0f) hero->f1F04 = vars->f24;
            if (vars->f28 != 0.0f) hero->f1F08 = vars->f28;
            if (vars->f2C != 0.0f) hero->f1F0C = vars->f2C;
            hero->f1EEC = yaw_to(hero->uA0.fA0, hero->f1ED4->u10.f10);
            vu0_store_x(&hero->f1EE4, distance(&hero->uA0.fA0, &hero->f1ED4->u10.f10));
        }
        hero->f1EF0 = fallRate(hero, 27.0f);
        if (hero->previous_group == 4) hero->f1EF0 = hero->jump_gravity;
        else if (hero->previous_group == 2) hero->f1EF0 = hero->f1E80;
        if (play_anim) {
            hero_set_anim(hero, 0x1F, 0, 11.0f, 0);
            hero->f640 = 0.7f;
        }
        break;
    case 0x2C:
        hero->action_group = 2; hero->f2DDC = 7; qzero_r(&hero->fC0); hero->f130 = hero->f160;
        if (play_anim) hero_set_anim(hero, 0x14, 0, 15.0f, 0);
        break;
    case 0x27: {
        vu0_q pos;
        s32 segment, next;
        f32 t;
        vu0_q dir, delta;
        hero->action_group = 0xF;
        hero->f2DDC = 3;
        hero->f1778 = 0x68;
        hero->f4B0 = 0;
        hero->f538 = 0;
        hero->f4C8 = 0.0f;
        hero->f4CC = 0;
        hero->f4B8 = 1;
        if (hero->previous_group != 0xF) { hero->f4E4 = 0; hero->f4EC = -1; hero->f4F0 = 0.0f; }
        segment = hero->f4A4; t = hero->f4A8; hero->f520 = 0; hero->f524 = 0; hero->f52E = 0; hero->f4F4 = 0; hero->f4F8 = 0; hero->f4FC = 0; hero->f500 = 0;
        func_00495518(hero->f4A0, &pos, &segment, &t, 1.0f, hero->f4C4);
        { vu0_q other = hero->uA0.fA0, raw = vu0_copy(vu0_sub_xyz(pos, other)); dir = vu0_copy(raw); if (vu0_read_x(length(dir)) > 0.001f) { vu0_q unit, *out = &unit; unit = raw; vu0_normalize(out); dir = unit; if (hero->previous_group != 0xF) vu0_store_x(&hero->f4F0, dot(hero->u150.f150, dir)); } }
        if (hero->f518) {
            f32 yaw = yaw_to(hero->uA0.fA0, hero->f518->u10.f10);
            if (angle_distance(yaw, angle_add(hero->f4C8, math_atan2(vec_x(dir), vec_y(dir)))) > 1.5707964f) {
                hero->f4C8 = 1.5707964f;
                hero->f4CC = 1;
            }
        }
        next = step_index(hero->f4A0, hero->f4A4, hero->f4B8, hero->f4C4);
        { vu0_q *point = &hero->f4A0->points[next]; delta = vu0_sub_xyz(*point, hero->uA0.fA0); } hero->f4BC = math_atan2(vec_x(delta), vec_y(delta)); hero->f4C0 = math_atan2(vu0_read_x(length_xy(delta)), vec_z(delta));
        if (angle_distance(hero->f4BC, hero->camera->yaw) > 1.5707964f) hero->f4C8 = 3.1415927f;
        if (play_anim) hero_set_anim(hero, 0x6B, 0, 6.0f, 0);
        break;
    }
    case 0x3E:
        hero->action_group = 0xF;
        hero->f2DDC = 0;
        if (hero->f4B0 == 0) {
            if (hero->f534) { hero_take_damage(hero, hero->f534->amount); hero->f534 = NULL; }
            else if (current_level == 0xE) hero_take_damage(hero, 10.0f);
            else hero_take_damage(hero, 3.0f);
        }
        hero_play_sound(hero, 0x14, 0);
        if (hero->health <= 0.0f) {
            f32 yaw = angle_add(math_atan2(vec_x(hero->f130), vec_y(hero->f130)), 3.1415927f);
            yaw = angle_add(yaw, rand_range_signed(0.5235988f, 0.61086524f));
            hero->f160 = vu0_set_xyz(hero->f160, polar(yaw, hero->f4B4 * 0.7f));
            hero->f160 = vu0_set_z(hero->f160, vu0_const_x(0x3D99999A));
            if (hero->f4B0 >= 0x10) hero->health = larger(hero->health, 2.0f);
            hero->moby->f2C = 0xFF;
            hero->actions->f3C(hero, 0x16, 1, 0, 1);
            hero->f3FE = 0x96; hero->f388 = 0x46;
            return 0;
        }
        hero->f39C = 0x78;
        if (is_online_game.v != 1 && D_00171D38.fA8[hero->player_index] == 0) hero->f39C = 0xB4;
        hero->f50C = 0.041666668f; hero->f4E4 = 0; qzero_r(&hero->u150.f150); hero->f4F0 = smaller(hero->f4F0, 0.041666668f);
        hero->f130 = vu0_zero(); hero->f130 = vu0_set_z(hero->f130, vu0_const_x(0x3E3BBBBC)); hero->f160 = set_z_float(hero->f160, vec_z(hero->f130));
        if (play_anim) hero_set_anim(hero, 0x34, 2, -3.0f, 0);
        break;
    case 0x17:
        hero->action_group = 3; hero->f2DDC = 0xD; hero->f266C = 0; hero->f1DCC = fallRate(hero, 22.0f); hero->f1DD0 = vu0_lane_z(hero->uA0.fA0);
        if (hero->previous_group == 4) { hero->f1DCC = hero->jump_gravity; hero->f1DD0 = hero->jump_start_height; }
        hero->f2663 = 1;
        hero->f2664 = 1;
        if (hero->gadget_id == 3) func_005168E0(hero);
        if (play_anim) {
            if (hero->f1B4 > 0.058333337f) hero_set_anim(hero, 0x46, 0, 9.0f, 0);
            else hero_set_anim(hero, 0x46, 1, 11.0f, 0);
        }
        if (hero->is_local) sendState(hero, 0x17);
        break;
    case 0x18:
        hero->action_group = 3;
        hero->f2663 = 1;
        hero->f2DDC = 0xD;
        hero->f2664 = 1;
        hero->f1778 = 0x68;
        if (play_anim) hero_set_anim(hero, 0x47, 0, 6.0f, 0);
        break;
    case 0x19:
        hero->action_group = 3;
        hero->f2DDC = 0xD;
        hero->f2663 = 1;
        hero->f2664 = 1;
        if (play_anim) hero_set_anim(hero, 0x49, 0, 6.0f, 0);
        break;
    case 0x1A:
        hero->action_group = 3;
        hero->f2DDC = 0xD;
        hero->f2663 = 1;
        hero->f2664 = 1;
        if (play_anim) hero_set_anim(hero, 0x4A, 0, 6.0f, 0);
        break;
    case 0x78:
        hero->action_group = 2;
        hero->f130 = hero->f160;
        hero->f2DDC = 0;
        if (play_anim) hero_set_anim(hero, 0x14, 0, 18.0f, 0);
        break;
    case 0x6:
    case 0x76:
        hero->action_group = 2;
        hero->f2DDC = 0;
        if (hero->f25CC == 0x76) hero->action_group = 0x14;
        hero->f1E80 = fallRate(hero, 22.0f);
        hero->f1E84 = fallRate(hero, 7.0f);
        if (hero->f25CC == 0x76) {
            if (arg4) {
                s16 kind = hero->moby->o_class;
                if (kind == 0x251C || kind == 0x2580 || kind == 0x23F7) hero->f2E3C = hero_play_sound(hero, 0xE, 0x20);
                hero->f1E90 = rand_range_signed(0.052359883f, 0.072722055f);
                hero->f1E94 = rand_range_signed(0.052359883f, 0.072722055f);
            } else {
hero->f1E80 = 0.0f; hero->f25D0 = 8; hero->f1E84 = fallRate(hero, 7.0f); hero->f1E90 = 0.0f; hero->f1E94 = 0.0f;
            }
        }
        hero->f1778 = 0x68;
        hero->f25D0 = 0;
        hero->f130 = hero->f160;
        if (play_anim) {
            if (hero->f2CC > 1.75f) { hero_set_anim(hero, 0x14, 0, 12.0f, 0); hero->f25D0 = 1; }
            else hero_set_anim(hero, 0x14, 0, 10.0f, 0);
        }
        break;
    case 0x8F:
        hero->action_group = 0x25; hero->f2DDC = 0; hero->f130 = 0;
        if (play_anim) hero_set_anim(hero, 0x6F, 0, 7.0f, 0);
        break;
    case 0x8: {
        f32 limit;
        s32 frames = -2;
hero->action_group = 5; hero->f1778 = 0x68; hero->f2DDC = 0; limit = speedRate(hero, 4.5f);
        if (hero->f1B0 > limit) func_0051D668(hero, limit / hero->f1B0);
        hero->f2E1C = 0;
        hero->f130 = hero->u150.f150;
        if (play_anim) hero_set_anim(hero, 0x6E, 0, frames, 0);
        break;
    }
    case 0x7: case 0x9: case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12:
    case 0x1B: case 0x28: case 0x29: case 0x38: case 0x3F: case 0x67: case 0x69: case 0x70: case 0x83: {
        if (hero->f25CC != 0x83 && hero->f2EC && (hero->f2F0 || hero->f2FE < 6)) {
            f32 rise;
            s32 (**check)(Moby *) = class_vtable_get(hero->f2EC->o_class, 4, 4);
            if (check && (*check)(hero->f2EC) && (rise = vu0_lane_z(hero->uA0.fA0) - vu0_lane_z(hero->f2EC->u10.f10), is_online_game.v != 1 || rise <= 3.0f)) {
                hero->actions->f3C(hero, 0x83, 1, 0, 1);
                return 0;
            }
        }
        if (hero->f438 && hero->f3C0 < 15 && (hero->f2FC == 0 || hero->f2CC < 1.0f)) { hero->actions->f3C(hero, 0x78, 1, 0, 1); return 0; }
        if (hero->f25CC != 0x70 && hero->f2F8 == 1 && action != 0xE && action != 0x38 && !D_0021EE2C) {
            hero->actions->f3C(hero, 0x70, 1, 0, 1);
            return 0;
        }
        if (hero->previous_action == 0x11 && !hero->f2E40) hero->f2E41++;
        else hero->f2E41 = 0;
        if (hero->f3AA) {
            hero->f25CC = hero->previous_action;
            hero->f25D0 = previous_step;
            hero->action_timer = hero->f25E0;
            return 0;
        }
        hero->action_group = 4;
        if (action == 0x28 || action == 0x29 || action == 0x3F) hero->f2DDC = 3;
        else hero->f2DDC = 0x50;
        if (hero->f25CC == 7 || hero->f25CC == 0xF || hero->f25CC == 0xD || (hero->f25CC == 0xB && hero->previous_group != 4) || hero->f25CC == 0x67) {
            u8 surface = hero->f43B;
            func_00512D50(hero, surface, 0, 0, 0x1E);
            func_00512D50(hero, surface, 1, 0, 0x1E);
        }
        hero->f130 = hero->f160;
        if (hero->f25CC != 0x12 && hero->f434 && isBelow(hero, hero->ground_height + 0.5f)) func_005142D0(hero, 3, 0x10, 0);
        if (hero->f25CC == 0x69) hero_play_sound(hero, 8, 0);
        hero->f1D0E = 0; hero->jump_start_height = vu0_lane_z(hero->uA0.fA0); hero->f1D0C = 0; hero->jump_gravity = fallRate(hero, 29.7f); hero->f1CB8 = -1; hero->f1D20 = 0.0f; hero->f1D24 = 0; hero->f1D0D = 0; hero->f1D70 = fallRate(hero, 20.0f); hero->f1D74 = fallRate(hero, 11.0f); hero->f1D9A = 0x46; hero->f1D98 = hero->f432; hero->f1D8A = 0x50; hero->f1D80 = 2.5f; hero->f1D94 = 0; hero->f1D9C = 0; hero->f1D9E = 0; hero->f1D9F = 0; hero->f1D96 = 0; hero->f1D84 = 0.5f; hero->f1D14 = speedRate(hero, 7.25f) * hero->f2FC0; hero->f1CC8 = 0.0f; hero->f1D04 = speedRate(hero, 15.009831f); hero->f1D10 = speedRate(hero, 50.0f); hero->f1D0F = 0; hero->f2E3E = 0;
        if (hero->f25CC == 7 || hero->f25CC == 0x67) {
            hero->jump_height = 1.42f; hero->f1D1C = 1; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 27.0f; hero->f1D40 = 19.0f;
            hero->f1D7C = 2.7f; hero->f1D78 = 1.42f; hero->f1D88 = 0x11;
            hero->f1D9C = 1; hero->f1D9E = 1; hero->f1D9F = 1; hero->f1CC8 = hero->jump_gravity * 1.17f;
        } else if (hero->f25CC == 0x83) {
            hero->f1D1C = 1; hero->f1D28 = 0.6f; hero->f1B8 = 0.0f; hero->f1D38 = 18.0f; hero->f1D3C = 27.0f; hero->jump_height = hero->f2E48; hero->f1D40 = 19.0f; hero->f1D7C = hero->f2E48 + 0.5f; hero->f1D78 = hero->f2E48; hero->f1D88 = 0x11; hero->f1D8A = 0x190; hero->f1D80 = 300.0f; hero->f130 = hero->u150.f150 = 0; hero->jump_gravity = hero->f2E4C * 0.00027777778f; hero->f1D96 = 0x4B0; hero->f1D9A = 0x4B0; hero->f1D14 = hero->f2FC0 * 0.116666675f; *(vu0_q *)&hero->f1784 = 0;
            if (hero->is_local && hero->f1AE0 != 2) {
                func_004790C0(hero->moby, hero->f2030);
                func_004790E8(hero->f2030, 0x46, 2, 0.0f);
                func_004790E8(hero->f2030, 0x23, 4, 0.0f);
                func_004790E8(hero->f2030, 0x11, 6, 0.0f);
            }
        } else if (hero->f25CC == 0x12) {
            hero->jump_height = 0.1f; hero->f1D1C = 2; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 28.0f; hero->f1D40 = 14.0f;
            hero->f1D7C = 0.2f; hero->f1D78 = 0.1f; hero->f1D88 = 10; hero->f1D9F = 1;
            if (hero->f2E14 < 1.25f) {
                hero->f1D78 = 1.95f; hero->f1D1C = 5; hero->f1D7C = 1.98f; hero->jump_height = hero->f1D78;
            } else {
                func_00524BF0(hero, &hero->f130, &hero->f130, hero->f1D20);
                hero->f1D78 = 1.95f; hero->f1D1C = 5; hero->f1D7C = 1.98f; hero->jump_height = hero->f1D78;
            }
            hero->f2666 = 1;
        } else if (hero->f25CC == 0x38) {
            hero->jump_height = 5.5f; hero->f1D1C = 5; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 35.0f; hero->f1D40 = 17.5f;
            hero->f1D7C = 5.55f; hero->f1D78 = 5.5f; hero->f1D88 = 2; hero->f1D8A = 0x78; hero->f1D0F = 1;
            hero_take_damage(hero, 1.0f);
            if (hero_had_recent_action(hero, 0x38, 0x78) || hero->health == 0.0f) {
                hero->f1F70++;
                if (hero->f1F70 > 2 || hero->health == 0.0f) {
                    if (hero->moby->moby_class->f12C) hero->actions->f3C(hero, 0x7B, 1, 0, 1);
                    else hero->actions->f3C(hero, 0x39, 1, 0, 1);
                    return 0;
                }
            } else hero->f1F70 = 0;
            hero->f1D9A = 0x96; hero->jump_gravity = fallRate(hero, 15.0f); hero->f1D8C = 5; hero->f1D8E = 4;
        } else if (hero->f25CC == 0x69) {
            f32 rise;
            hero->action_group = 0x19;
            if (isBelowStart(hero, hero->f2E4)) rise = hero->f2E4 - hero->jump_start_height;
            else rise = hero->f1D20;
            hero->jump_height = rise + 1.7f; hero->f1D1C = 5; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 30.0f; hero->f1D40 = 12.0f;
            hero->f1D7C = rise + 1.75f; hero->f1D78 = rise + 1.7f; hero->f1D88 = 0x13; hero->f1D0F = 1;
        } else if (hero->f25CC == 0x28 || hero->f25CC == 0x3F) {
            hero->jump_height = 2.4f;
            if (hero->f25CC == 0x3F) hero->jump_height = 1.0f;
            hero->f1D1C = 5; hero->f1D28 = 0.8f; hero->f1D38 = 18.0f; hero->f1D3C = 28.0f; hero->f1D40 = 14.0f; hero->f1D7C = 2.45f; hero->f1D78 = 2.4f;
            if (hero->f25CC == 0x3F) { hero->f1D7C = 1.5f; hero->f1D78 = 1.0f; }
            hero->f1D88 = 0x11; hero->action_group = 0xF; hero->jump_gravity = fallRate(hero, 27.0f); hero->f504 = 0;
        } else if (hero->f25CC == 0x29) {
            hero->jump_height = 2.5f; hero->f1D1C = 2; hero->f1D28 = 0.8f; hero->f1D38 = 18.0f; hero->f1D3C = 31.0f; hero->f1D40 = 14.0f; hero->f1D7C = 2.55f; hero->f1D78 = 2.5f; hero->f1D88 = 10; hero->action_group = 0xF; hero->jump_gravity = fallRate(hero, 24.0f); hero->f504 = 0;
        } else if (hero->f25CC == 9) {
            hero->jump_height = 1.42f; hero->f1D1C = 1; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 27.0f; hero->f1D40 = 8.5f; hero->f1D7C = 2.7f; hero->f1D78 = 1.42f; hero->f1D88 = 0x11; hero->f1D14 = speedRate(hero, 7.25f) * hero->f2FC0; hero->f1D9C = 1; hero->f1D9E = 1; hero->f1D9F = 1;
        } else if (hero->f25CC == 0x70) {
            hero->jump_height = 2.7f; hero->f1D1C = 5; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 30.0f; hero->f1D40 = 12.0f;
            hero->f1D7C = 2.75f; hero->f1D78 = 2.7f; hero->f1D88 = 5; hero->f1D9C = 1; hero->f1D0F = 1; hero->f1D9E = 0; hero->f1D9F = 0;
        } else if (hero->f25CC == 0xA) {
            hero->jump_height = 1.9f; hero->f1D1C = 5; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 29.0f; hero->f1D40 = 10.0f; hero->f1D7C = 1.95f; hero->f1D78 = 1.9f; hero->f1D88 = 0xE; hero->jump_gravity = fallRate(hero, 11.0f); hero->f1D9E = 1; hero->f1D8A = 0x78; hero->f1D9A = 0x5A; hero->f1D96 = 0x46;
        } else if (hero->f25CC == 0x10) {
            hero->jump_height = 1.5f; hero->f1D1C = 5; hero->f1D28 = 0.8f; hero->f1D38 = 18.0f; hero->f1D3C = 30.0f; hero->f1D40 = 11.0f; hero->f1D7C = 1.55f; hero->f1D78 = 1.5f; hero->f1D88 = 1;
            func_00438C90(0x14, hero->f2F00);
            hero->jump_height = 0.4f; hero->f1D78 = 0.4f; hero->f1D7C = 0.9f;
            if ((!hero->is_local || hero->f1AE0 != 2) && hero->f1C4 < 0.33333334f) {
                func_004790C0(hero->moby, hero->f2030);
                func_004790E8(hero->f2030, 0x28, 2, 0.0f);
                func_004790E8(hero->f2030, 0x14, 4, 0.0f);
                func_004790E8(hero->f2030, 10, 6, 0.0f);
            }
            hero->f1D9E = 1;
            hero->f1CC4 = speedRate(hero, 11.5f);
            if (hero->f2CC > 1.4f) hero->f1CC4 = speedRate(hero, 5.7f);
            hero->jump_gravity = fallRate(hero, 8.5f);
            hero->f1D70 = fallRate(hero, 44.0f);
            hero->f1D74 = fallRate(hero, 50.0f);
        } else if (hero->f25CC == 0x1B) {
            hero->jump_height = 2.0f; hero->f1D1C = 2; hero->f1D88 = 1; hero->f1D28 = 0.85f; hero->f1D2C = 0; hero->f1D38 = 16.0f; hero->f1D3C = 24.0f; hero->f1D40 = 7.0f; hero->f1D7C = 2.05f; hero->f1D78 = 2.0f; hero->f1D84 = 1.0f; hero->jump_gravity = fallRate(hero, 25.0f); hero->f1D0F = 1; hero->f2663 = 1; hero->f2664 = 1; hero->f1D9E = 1;
        } else if (hero->f25CC == 0xD) {
            hero->jump_height = 4.0f; hero->f1D1C = 9; hero->f1D28 = 0.6f; hero->f1D38 = 26.0f; hero->f1D3C = 38.0f; hero->f1D40 = 18.0f; hero->f1D7C = 4.07f; hero->f1D78 = 4.0f; hero->f1D88 = 0xE;
            func_00438C90(0x14, hero->f2F00);
            hero->f1D80 = 4.5f; hero->f1D8A = 0x78; hero->f1D14 = speedRate(hero, 1.9f) * hero->f2FC0; hero->f1D96 = 0x25;
            if ((!hero->is_local || hero->f1AE0 != 2) && hero->f1C4 < 0.33333334f) {
                func_004790C0(hero->moby, hero->f2030);
                func_004790E8(hero->f2030, 0x28, 3, 0.0f);
                func_004790E8(hero->f2030, 0x14, 5, 0.0f);
            }
            hero->f1D9E = 1;
        } else if (hero->f25CC == 0xF) {
            hero->jump_height = 1.65f; hero->f1D1C = 9; hero->f1D28 = 0.6f; hero->f1D38 = 50.0f; hero->f1D3C = 64.0f; hero->f1D40 = 28.0f; hero->f1D7C = 1.7f; hero->f1D78 = 1.65f; hero->f1D88 = 5; hero->f1D80 = 4.5f; hero->f1D8A = 0x82; hero->f1D14 = speedRate(hero, 3.3f) * hero->f2FC0; hero->f1D96 = 0x55; hero->f388 = 0x46; hero->f1D0D = 1;
            if (D_00171D38.f0) hero->f1CA0 = 0x22; else hero->f1CA0 = 0x23;
            hero->f1CA4 = hero->f1CA0 + 0x24; hero->f1CA8 = 29.0f; hero->f1CAC = 50.0f; hero->f1CB0 = 0x56; hero->f1CB4 = D_00220D30; hero->f1D9E = 1;
        } else if (hero->f25CC == 0xE) {
            f32 height = 0.7f;
            if (hero->f2CC < 2.0f) height = (2.5f - hero->f2CC) * 0.5f + 0.7f;
            hero->jump_height = height; hero->f1D1C = -1; hero->f1D28 = 0.6f; hero->f1D38 = 16.0f; hero->f1D3C = 30.0f; hero->f1D40 = 22.0f; hero->f1D7C = height + 0.05f; hero->f1D78 = height; hero->f1D88 = 0xE; hero->f1D84 = 1.0f; hero->f1D14 = hero->f2FC0 * 0.07916667f; hero->f1D96 = 0x1E;
        } else if (hero->f25CC == 0xB) {
            hero->jump_height = 3.2f; hero->f1D1C = 1; hero->f1D28 = 0.6f; hero->f1D38 = 18.0f; hero->f1D3C = 30.0f; hero->f1D40 = 22.0f; hero->f1D7C = 3.25f; hero->f1D78 = 3.2f; hero->f1D88 = 0xE; hero->f1D80 = 4.5f; hero->f1D9A = 0x32; hero->f1D84 = 1.0f; hero->f1D0F = 1;
            hero->f1D34 = hero_get_history_value(hero, 10);
            hero->f1CF0 = hero->f20;
            hero->f1D44 = func_005210B0(hero);
            hero->f1D30 = hero->target_yaw;
            hero->f1CE0 = hero->f1790;
            if (hero->f1B4 > 0.025000002f) hero->f1D48 = hero->f1B4;
            else hero->f1D48 = 0.0f;
            hero->f1D4C = 0.0f;
            hero->f1D9C = 1;
            if (STRAFING(hero) && hero->f2E08 > 0.3f) {
                hero_read_stick_movement(hero, 0, hero->f1780);
                hero->f1D30 = hero->target_yaw;
                hero->f1CE0 = hero->f5E0;
                hero->f1D4C = 0.083333336f;
                hero->f1D9D = 1;
            } else hero->f1D9D = 0;
            hero->f1D9E = 1;
        }
        if (hero->f1D80 == 0.0f) hero->f1D80 = hero->jump_height * 1.5f;
        if (play_anim) {
            if (hero->f25CC == 7 || hero->f25CC == 0x67) hero_set_anim(hero, 0xE, 1, -4.0f, 0);
            else if (hero->f25CC == 0x70) hero_set_anim(hero, 0xE, 0, 5.0f, 0);
            else if (hero->f25CC == 0x83) hero_set_anim(hero, 0xE, 0, 5.0f, 0);
            else if (hero->f25CC == 0x12) hero_set_anim(hero, 0x1A, 1, -4.0f, 0);
            else if (hero->f25CC == 0x38) hero_set_anim(hero, 0x38, 0, 4.0f, 0);
            else if (hero->f25CC == 0x69) hero_set_anim(hero, 0xE, 0, 5.0f, 0);
            else if (hero->f25CC == 0x28) hero_set_anim(hero, 0x6D, 5, 5.0f, 0);
            else if (hero->f25CC == 0x3F) hero_set_anim(hero, 0x6D, 5, 5.0f, 0);
            else if (hero->f25CC == 0x29) {
                s32 seq = 0x11;
                if (vu0_read_x(dot(({ vu0_q unit; unit = vu0_sub_xyz(hero->f440, hero->f480); vu0_normalize(&unit); unit; }), hero->moby->fD0)) < 0.0f) seq = 0x12;
                hero_set_anim(hero, seq, 0, 5.0f, 0);
            } else if (hero->f25CC == 9) {
                s32 frame = hero->f658;
                s32 seq = 0xC;
                if (moby->anim_seq == 7 || moby->anim_seq == 0x56) seq = D_003D3878[frame];
                hero_set_anim(hero, seq, 0, 5.0f, 0);
            } else if (hero->f25CC == 0xA) hero_set_anim(hero, 0x71, 0, 5.0f, 0);
            else if (hero->f25CC == 0x10) {
                if (hero->previous_group == 4 || (hero->previous_action == 4 && hero->action_timer < 7)) {
                    hero_set_anim(hero, 0x16, 0, 8.0f, 0);
                    hero->f1D1C += 3;
                } else hero_set_anim(hero, 0x16, 0, 5.0f, 0);
            } else if (hero->f25CC == 0x1B) hero_set_anim(hero, 0x48, 2, 3.0f, 0);
            else if (hero->f25CC == 0xD) hero_set_anim(hero, 0x70, 0, 5.0f, 0);
            else if (hero->f25CC == 0xE) {
                if (func_005210B0(hero) == -1) hero_set_anim(hero, 0x10, 3, 7.0f, 0);
                else hero_set_anim(hero, 0xF, 3, 7.0f, 0);
                hero->f640 = 0.8f;
            } else if (hero->f25CC == 0xF) hero_set_anim(hero, 0x72, 0, 5.0f, 0);
            else if (hero->f25CC == 0xB) {
                s32 seq = hero->f1D44 + 0x11;
                if (hero->previous_group == 4) { hero_set_anim(hero, seq, 1, 4.0f, 0); hero->f1D1C = 1; }
                else hero_set_anim(hero, seq, 0, 5.0f, 0);
            }
        }
        break;
    }
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x85: case 0x91:
        hero->action_group = 6;
        if (action != 0x85) hero->f2DDC = 0;
        hero->f1844 = 1.0f;
        hero->f1838 = 0;
        hero->f1834 = 0;
        hero->f184E = 0;
        switch (hero->f25CC) {
        case 0x14:
            { if (D_001F76C8[11].count < 0xFFFF) D_001F76C8[11].count++; recordUse2(&D_001F76C8[11]); }
            hero->f2DDC = 0x50;
            hero->combo_step = 4;
            hero->f26A4 = 0;
            hero_pick_lock_on_target(hero, 8.0f, 1.0471976f, -1.0f);
            hero->f1850 = 0;
            if (play_anim) {
                Moby *item;
                s32 frames = 11;
                s32 frame = 4;
                if (hero->previous_action == 0xB) frames = hero->f25E0 < 0x2A ? 0x11 : 11;
                if (hero->is_local) {
                    if (is_online_game.v == 1) func_00522928(hero, 8, -1, -1, 0, NULL);
                    else if (hero->gadget_id == 0xF) weapon_remove_ammo(hero->f26E4, 0xF, 1);
                }
                hero_set_anim(hero, 0x2B, frame, frames, 0);
                item = heldItem(hero);
                if (func_0051ADF0(hero, item)) moby_set_anim(item, 10, frames + 2, frame);
            }
            break;
        case 0x15:
            hero->combo_step = 3;
            hero->f26A4 = 0;
            hero_pick_lock_on_target(hero, 14.0f, 0.5235988f, -1.0f);
            hero->f185C = hero->f185C == 0;
            if (STRAFING(hero)) { hero->f1838 = 1; hero->f183C = hero->yaw; }
            if (play_anim) {
                s32 frames = hero->moby->anim_seq == 0x2D ? 3 : 5;
                if (hero->previous_action == 1 && !hero->f2ECE) frames = 0x11;
                hero_set_anim(hero, 0x2D, 0, frames, 0);
            }
            break;
        case 0x85:
            hero->combo_step = 3;
            if (play_anim) {
                s32 frames = hero->moby->anim_seq == 0x2D ? 3 : 10;
                if (hero->previous_action == 1) frames = 0x11;
                hero_set_anim(hero, 0x2D, 0, frames, 0);
            }
            break;
        case 0x13: {
            s32 step = 0;
            AttackData *attack;
            hero->f26A4 = 0;
            if (hero->gadget_id == 0xF) break;
            attack = &hero_attack_timings[hero->combo_step];
            if (((hero->previous_action == 0x13 || hero->previous_action == 0x91) && hero->f658 < attack->f8) ||
                ((hero->f25E4 == 0x13 || hero->f25E4 == 0x91) && hero->action_timer + hero->f25E0 < 27)) step = (attack->f4 + 1) % 3;
            hero->combo_step = step;
            hero_pick_lock_on_target(hero, 5.0f, 0.7853982f, 0.7853982f);
            if (play_anim) {
                Moby *item;
                s32 frame, frames;
                if (step == 0) {
                    if (hero->is_local && is_online_game.v == 1) func_00522928(hero, 8, -1, -1, 0, NULL);
                    frame = 3;
                    frames = 5;
                } else if (step == 1) {
                    if (hero->is_local && is_online_game.v == 1) func_00522928(hero, 8, -1, -1, 0, NULL);
                    frame = 2;
                    frames = 7;
                } else {
                    if (hero->is_local && is_online_game.v == 1) func_00522928(hero, 8, -1, -1, 0, NULL);
                    frame = 4;
                    frames = 7;
                }
                if (hero->f1838 && step < 2) frames += (s32)(aimOffset(hero) * 1.5f);
                frame /= 2;
                if (step != 2) hero_set_anim(hero, step + 0x28, frame, frames, 0);
                else hero_set_anim(hero, 0x2A, frame, frames, 0);
                item = heldItem(hero);
                if (func_0051ADF0(hero, item)) moby_set_anim(item, step + 3, frames, frame);
            }
            break;
        }
        case 0x91: {
            s32 step;
            AttackData *attack;
            hero->f26A4 = 0; attack = &hero_attack_timings[hero->combo_step]; step = 1;
            if (((hero->previous_action == 0x13 || hero->previous_action == 0x91) && hero->f658 < attack->f8) ||
                ((hero->f25E4 == 0x13 || hero->f25E4 == 0x91) && hero->action_timer + hero->f25E0 < 27) ||
                (hero->previous_action == 0x91 && attack->f4 == 2)) step = (attack->f4 + 1) % 4;
            if (is_online_game.v != 1) step = 3;
            if (step == 2 && hero->f2310 < 10) step = 3;
            hero->combo_step = step + 7;
            if (is_online_game.v != 1 || hero->previous_action != 0x91) hero_pick_lock_on_target(hero, 5.0f, 0.7853982f, 0.7853982f);
            if (play_anim) {
                s32 frame, frames;
                if (step == 0) {
                    if (hero->is_local) func_00522928(hero, 8, -1, -1, 0, NULL);
                    frame = 30;
                    frames = 5;
                } else if (step == 1) {
                    if (hero->is_local) func_00522928(hero, 8, -1, -1, 0, NULL);
                    frame = 10;
                    frames = 5;
                } else if (step == 2) {
                    frame = 4;
                    frames = 7;
                } else {
                    if (hero->is_local) func_00522928(hero, 8, -1, -1, 0, NULL);
                    frame = 4;
                    frames = 5;
                }
                if (hero->f1838 && step < 2) frames += (s32)(aimOffset(hero) * 1.5f);
                if (step == 0) sound_play_moby(0, 0, hero->held_moby);
                else if (step == 1) sound_play_moby(1, 0, hero->held_moby);
                else if (step == 3) sound_play_moby(2, 0, hero->held_moby);
                frame /= 2;
                if (step != 2 && step != 3) hero_set_anim(hero, step + 0x2F, frame, frames, 0);
                else if (step == 2) hero_set_anim(hero, 0x32, frame, 15.0f, 0);
                else hero_set_anim(hero, 0x33, frame, frames, 0);
            }
            break;
        }
        }
        break;
    case 0x6F: {
        s32 step;
        hero->action_group = 6;
        hero->f184E = 0;
        if (hero->previous_action == 0x6F) hero->combo_step = hero_attack_timings[hero->combo_step].f4 == 0 ? 6 : 5;
        else hero->combo_step = 5;
        step = hero_attack_timings[hero->combo_step].f4;
        if (play_anim) {
            Moby *item;
            s32 frame = step == 0;
            hero_set_anim(hero, step + 0x28, frame, 5.0f, 0);
            item = heldItem(hero);
            if (func_0051ADF0(hero, item)) moby_set_anim(item, step + 12, 5, frame);
        }
        break;
    }
    case 0x2A:
        hero->action_group = 0xF;
        hero->f184E = 0;
        if (hero->previous_action == 0x2A) hero->combo_step = hero->combo_step == 0;
        else hero->combo_step = 0;
        if (play_anim) {
            Moby *item;
            s32 frame = 0;
            hero_set_anim(hero, hero->combo_step + 0x6A, frame, 4.0f, 0);
            item = heldItem(hero);
            if (func_0051ADF0(hero, item)) moby_set_anim(item, hero->combo_step + 12, 4, frame);
        }
        break;
    case 0x79:
        hero->action_group = 10;
        hero->f2DDC = 0;
        hero->f1840 = angle_add(hero->yaw, 3.1415927f);
        hero->f1820 = vu0_scale_xyz(hero->f20, vu0_const_x(0xBF800000));
        func_00438C90(0x1B, hero->f2F00);
        hero->f1784 = speedRate(hero, 9.0f);
        if (play_anim) {
            hero_set_anim(hero, 0x2C, 5, 8.0f, 8);
            func_00525910(hero);
        }
        break;
    case 0x16: {
        DamageRecord *damage;
        s32 oldMode = hero->f2DDC;
        hero->f2DDC = 0;
        hero->action_group = 7;
        func_0051D668(hero, 5.0f);
        func_00438C90(0x12, hero->f2F00);
        if (hero->previous_action == 0x1D || hero->previous_action == 1 || hero->f1AE0 == 2) {
            if (hero->f3DA == 0) hero->f3DA = 0x12;
            if (hero->previous_action == 0x1D || hero->previous_action == 1) { hero->f2DDC = oldMode; hero->f2ED0 = 1; }
        }
        hero->f3D2 = 0x2D;
        hero->f130 = hero->f160;
        hero->f130 = vector_limit_length(hero->f130, 0.116666675f);
        damage = mobyDamage(hero->moby, 1, 0);
        if (damage) hero_take_damage(hero, damage->amount);
        else hero_take_damage(hero, 0.0f);
        hero->f39C = 0x2F;
        if (is_online_game.v != 1 && D_00171D38.fA8[hero->player_index] == 0) hero->f39C = 0x46;
        if (play_anim) {
            hero_set_anim(hero, 0x34, 3, -3.0f, 0x18);
            func_00525910(hero);
        }
        break;
    }
    case 0x8E: {
        f32 ground;
        ground = collision_ground_height(hero->uA0.fA0, 0, 0, 0.5f, 32.0f) + 0.005f;
        hero->uA0.fA0 = set_z_float(hero->uA0.fA0, ground); hero->action_group = 0x14; hero->f2DDC = 0;
        func_0051D668(hero, 0.5f);
        hero->f3A0 = 10000; hero->f2664 = 1;
        func_00438C90(0x12, hero->f2F00);
        hero->health = 0.0f; hero->f39C = 0x2F;
        if (is_online_game.v != 1 && D_00171D38.fA8[hero->player_index] == 0) hero->f39C = 0x46;
        if (play_anim) hero_set_anim(hero, 0x35, 1, -3.0f, 0);
        break;
    }
    case 0x68:
        hero->action_group = 0x19;
        hero->f2DDC = 0;
        hero->f1F70++;
        hero_play_sound(hero, 7, 0);
        hero->f1778 = 0x68;
        hero->f1780 = 0.0f;
        hero->f1784 = 0.0f;
        hero->f360 = 0;
        if (play_anim) hero_set_anim(hero, 0x39, 0, 8.0f, 0);
        break;
    case 0x7B:
        hero->action_group = 0x14; hero->f3A0 = 10000; hero->f2E4 = hero->f2C8; hero->f2DDC = 0; hero->health = 0.0f;
        hero_play_sound(hero, 7, 0);
        if (play_anim) hero_set_anim(hero, 0x39, 0, 8.0f, 0);
        break;
    case 0x92:
        hero->action_group = 0x14;
        hero->f2DDC = 0;
        hero_take_damage(hero, hero->f2F24 * 0.1f);
        if (D_00171D38.fA8[hero->player_index] == 2) func_005256E0(hero, 1);
        hero->f130 = *(vu0_q *)D_002212B0;
        if (hero->f25CC != 0x7B) hero->f3B2 = 0x28;
        if (is_online_game.v != 1) hero_play_sound(hero, 0x29, 0x10);
        else hero_play_sound(hero, 0x3A, 0x10);
        if (play_anim) hero_set_anim(hero, 0, 0, 8.0f, 0);
        break;
    case 0x1C:
        hero->action_group = 9;
        hero->f2DDC = 0;
        hero->f2664 = 1;
        hero_set_anim(hero, func_00512650(hero, 0), 0, 10.0f, 0);
        break;
    case 0x1D:
        hero->f2DDC = 0x51;
        hero->action_group = 0;
        if (hero->previous_group == 0xC) hero->f2ECD = 1;
        if (!hero->f2ECD && hero->moby->anim_seq != func_00512650(hero, 0)) hero_set_anim(hero, func_00512650(hero, 0), 0, 5.0f, 0);
        break;
    case 0x1E:
        hero->action_group = 9;
        hero->f2DDC = 0;
        hero_set_anim(hero, func_00512650(hero, 0), 0, 10.0f, 0);
        break;
    case 0x71:
        hero->f2DDC = 0; hero->action_group = 9; hero->f2666 = 1; hero->f2672 = 1; hero->f226 = 0; hero->f2664 = 1; hero->f20C = 0; hero->f2E50 = 0;
        func_004794F0(&hero->f2180);
        func_005168E0(hero);
        if (play_anim) hero_set_anim(hero, func_00512650(hero, 0), 0, 10.0f, 0);
        break;
    case 0x31:
        hero->action_group = 9; hero->f2666 = 1; hero->f2672 = 1; hero->f2664 = 1; hero->f226 = 0; hero->f20C = 0; hero->f2E50 = 0;
        func_004794F0(&hero->f2180);
        if (hero->held_moby && hero->held_moby->o_class == 0x1096 && hero->gadget_id == 5) {
            s32 *vars = (s32 *)hero->held_moby->fAC;
            if (vars[8] >= 0) func_00461240(vars[8]);
            vars[8] = -1;
        }
        if (play_anim) {
            if (func_005271C0(hero) && is_online_game.v != 1) hero_set_anim(hero, 0x23, 0, 10.0f, 0);
            else hero_set_anim(hero, 0x24, 0, -1.0f, 0);
        }
        break;
    case 0x98:
        hero->action_group = 9;
        if (is_online_game.v == 1) hero->f2666 = 1;
        hero->f266B = 1; hero->f2672 = 1; hero->f2664 = 1;
        func_004794F0(&hero->f2180);
        if (play_anim) hero_set_anim(hero, 0x4C, 0, 11.0f, 0);
        break;
    case 0x37: {
        Moby *item;
        s32 frame = 2;
        if (is_online_game.v == 0 && D_0021EDD8 == 0 && (current_level != 1 || current_challenge_index != 0x25)) message_request_once(0x2930, 0x2A7, 2);
        hero->f2666 = 1; hero->action_group = 9; hero->f2664 = 1;
        hero_set_anim(hero, 0x1B, frame, 8.0f, 0);
        item = hero->held_moby;
        if (func_0051ADF0(hero, item)) moby_set_anim(item, 11, 13, frame);
        break;
    }
    case 0x62:
    case 0x63:
        hero->action_group = 0x18;
        hero->f2664 = 1;
        func_004794F0(&hero->f2180);
        func_005168E0(hero);
        if (play_anim) hero_set_anim(hero, func_00512650(hero, 0), 0, -1.0f, 0);
        break;
    }
    if (D_00171D38.fA8[hero->player_index] == 2) {
        if (hero->action_group == 0x14) {
            if (hero->f1AE0 == 2) {
                hero->f1A94 = smaller(hero->f1A94, 1.5f);
                func_005256E0(hero, 1);
            }
        } else if (hero->f1AE0 != 2) func_005256E0(hero, 2);
    }
    if (old2666 && !hero->f2666) hero->f26BC = 1;
    if (old266C && !hero->f266C) hero->f26BC = 1;
    if (hero->f2EE8) hero->f26BC = 0;
    if (hero->f2F8 == 0 && hero->f2368 == 0x12 && hero->f26A8) hero->f26C0 = 1;
    if (hero->action_group == 0x14 || hero->f25CC == 0x7A) {
        hero->f266C = 0;
        if (hero->is_local && hero->f25CC != 0x99) sendAction(hero);
        func_005168E0(hero);
        hero->f2664 = 1;
        {
            Moby *target = hero->f2EC;
            if (target && target->o_class == 0x206B && func_0054A890(hero->f26E4, target)) func_0054A870(hero->f26E4, target);
            else if (hero->f2F54 && func_0054A890(hero->f26E4, hero->f2F54) && hero->f25CC != 0x23 && hero->f25CC != 0x24) {
                func_0054A870(hero->f26E4, hero->f2F54);
                hero->f2F54 = NULL;
            }
        }
    }
    if (!func_00515740(hero) || hero->action_group == 0x12) {
        if (needsReset(hero)) hero->camera->f460 = 0;
    }
    if (hero->action_group != hero->previous_group) func_00512F70(hero);
    hero->action_timer = 0;
    hero->f378 = 0;
    if (hero->action_group != hero->previous_group) hero->f374 = 0;
    hero->f37C = 0;
    return 1;
}
