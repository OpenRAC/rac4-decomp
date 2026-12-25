/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    f32 f0, f4, f8, fC;
    f32 f10, f14, f18;
    u8 pad1C[0x1C];
    s32 f38;
    u8 f3C;
    u8 pad3D[3];
    s32 f40;
    f32 f44;
    u8 pad48[0xC];
    s32 f54;
    s32 f58[3];
    s32 f64[3];
    s32 f70[3];
} JoinData;

typedef struct {
    u8 pad0[4];
    JoinData *f4;
    u8 pad8[0x10];
    char f18[0x20];
} RemotePlayer;

typedef struct {
    u8 pad0[0x2C];
    void (*f2C)(Hero *, Moby *, JoinData *, f32 *, s32);
} HeroTable;

typedef struct {
    f32 *f0;
    u8 pad4[0x4C];
    f32 f50;
    s32 f54;
    u8 pad58[0xC];
    f32 f64;
    u8 pad68[0x7E - 0x68];
    u16 f7E;
    u8 pad80[0xC];
    u8 f8C;
    u8 pad8D[0xE0 - 0x8D];
    Hero *fE0;
} MobyVars;

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[2];
    u8 f22;
    u8 pad23;
    MobyClass *f24;
    u8 pad28[0xC];
    u16 f34;
    u16 f36;
    u8 pad38[0x28];
    s32 f60;
    u8 f64;
    u8 f65;
    u8 pad66[0xE];
    s16 f74;
    u8 pad76[0xAC - 0x76];
    MobyVars *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
    vu0_q fF0;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x370];
    vu0_q f390[3];
} Skeleton;

typedef struct {
    u8 pad0[0x10];
    f32 f10, f14, f18;
    u8 pad1C[0x54];
} HeroSize;

struct Hero {
    s32 f0;
    u8 pad4[0x10];
    HeroTable *f14;
    u8 pad18[8];
    vu0_q f20[4];
    u8 pad60[0x40];
    vu0_q fA0;
    union {
        vu0_q q;
        f32 f[4];
    } fB0;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0xF0];
    f32 f1F0, f1F4;
    u8 pad1F8[0xC];
    f32 f204;
    u8 pad208[0x38];
    f32 f240;
    u8 pad244[0x634 - 0x244];
    void *f634;
    u8 pad638[0x1970 - 0x638];
    u8 f1970[0x40];
    f32 f19B0;
    u8 pad19B4[0x1C];
    f32 f19D0;
    u8 pad19D4[0x1A60 - 0x19D4];
    vu0_q f1A60;
    u8 pad1A70[0x2C];
    s32 f1A9C;
    u8 pad1AA0[8];
    s32 f1AA8;
    u8 pad1AAC[0x25CC - 0x1AAC];
    s32 f25CC;
    u8 pad25D0[0x114];
    s32 f26E4;
    u8 pad26E8[0x2C78 - 0x26E8];
    s32 f2C78, f2C7C;
    u8 pad2C80[0x60];
    vu0_q f2CE0;
    vu0_q f2CF0[3];
    u8 pad2D20[0x100];
    f32 f2E20;
    u8 pad2E24[0xC0];
    u8 f2EE4;
    u8 pad2EE5[7];
    HeroSize *f2EEC;
    Moby *f2EF0;
    u8 pad2EF4[8];
    Skeleton *f2EFC;
    u8 pad2F00[0x10];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0xC];
    f32 f2F24;
    RemotePlayer *f2F28;
    u8 pad2F2C[3];
    u8 f2F2F;
    u8 pad2F30[0xB0];
    u8 f2FE0[0x3A78 - 0x2FE0];
    s32 f3A78;
    u8 pad3A7C[0x3AB0 - 0x3A7C];
};

typedef struct {
    char f0[10][16];
    u8 padA0[0x5A];
    u8 fFA[10];
} Settings;

typedef struct {
    u8 pad0[0x1F];
    s8 f1F;
} Rules;

extern Hero D_01F0C850[];
extern HeroTable D_004B5A70;
extern struct { Settings *f0; } match_setup;
extern Rules *match_rules;
extern HeroSize D_004CEDF0[];
extern s32 camera_invert_pitch[3][10];
extern s32 camera_invert_yaw[3][10];
extern s32 camera_turn_speed_setting[3][10];
extern u8 D_0024B86C[];
extern u8 D_00248F80[];
extern Hero *hero_by_player[];
extern s32 D_00223120;

extern char *libc_strcpy(char *, const char *);
extern void copy_aligned(void *, const void *, u32);
extern void func_00457A58(void *, vu0_q *, f32, f32, void *);
extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void func_0047B9B8(void *, void *);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 func_00522868(void *, s32);
extern void func_00522AF8(Hero *, s32, s32, s32);
extern void weapon_set_ammo(s32, s32, s32);
extern s16 weapon_get_max_ammo(s32, s32);
extern s32 func_L00_005A02D8(void *);
extern s32 func_L00_006A9220(s32);
extern void func_L00_006A96C0(Moby *, s32);
extern void func_L00_006AC5B8(void *);
extern void func_L00_006D2880(void);
extern void *func_L00_006EBB80(void *);
extern s32 func_L00_006F5670(s32);

/* Sets up a hero's record. */
static __inline__ Hero *make_hero(Hero *hero) {
    func_L00_006EBB80(hero);
    hero->f14 = &D_004B5A70;
    func_L00_005A02D8(hero->f2FE0);
    return hero;
}

/* One row of a matrix. */
static __inline__ void set_row(vu0_q *m, f32 x, f32 y, f32 z) {
    *m = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of a matrix from three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    set_row(&m[0], cy * cz, cy * sz, -sy);
    set_row(&m[1], cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    set_row(&m[2], cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The same as a matrix of four rows. */
static __inline__ void euler_matrix(vu0_q *m, const f32 *angle) {
    euler_basis(m, angle);
    vu0_store_axis3(m);
}

/* A vector turned by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    return saved[0];
}

/* Creates the hero of a player on another machine from the data he sent: sets up his record and his object, places it,
 * and starts his health, size, camera and weapon. */
void func_L00_006EE930(RemotePlayer *remote) {
    f32 turn[4];
    s32 player;
    Hero *hero;
    Moby *moby;
    vu0_q xy, zw;
    s32 i;
    s32 team;
    u8 color;

    func_L00_006D2880();
    player = remote->f4->f54;
    hero = make_hero(&D_01F0C850[player]);
    moby = moby_spawn(func_L00_006A9220(player), 0xF0);
    func_0047B9B8(moby, 0);
    moby->f74 = 0;
    team = match_setup.f0->fFA[player];
    moby->f34 |= 0x10;
    moby->f36 = ((moby->f36 | 0x8000) & 0x87FF) | (team << 11);
    moby->f60 = func_L00_006F5670(team);
    turn[0] = remote->f4->f10;
    turn[1] = remote->f4->f14;
    turn[2] = remote->f4->f18;
    turn[3] = 0.0f;
    hero->f14->f2C(hero, moby, remote->f4, turn, player);
    color = remote->f4->f3C;
    hero->f2F2F = 0xFF;
    hero->f2EE4 = color;
    hero->f2EEC = &D_004CEDF0[hero->f2EE4];
    hero->f0 = remote->f4->f38;
    hero->f2F14 = remote->f4->f40;
    hero->f2E20 = remote->f4->f44;
    hero->f2F24 = remote->f4->f44;
    for (i = 0; i < 3; i++) {
        camera_invert_pitch[i][player] = remote->f4->f58[i];
        camera_invert_yaw[i][player] = remote->f4->f64[i];
        camera_turn_speed_setting[i][player] = remote->f4->f70[i];
    }
    libc_strcpy(remote->f18, match_setup.f0->f0[player]);
    hero->f3A78 = 0;
    if (hero->f2EF0 != 0) {
        hero->f2EF0->fAC->f0 = &hero->f2EF0->fAC->f50;
        hero->f2EF0->fAC->f50 = hero->f2E20;
        hero->f2EF0->fAC->f54 = 50;
        hero->f2EF0->fAC->f64 = 0.65f;
        hero->f2EF0->fAC->f7E = hero->f2F14;
        hero->f2EF0->fAC->f8C = 1;
        hero->f2EF0->fAC->fE0 = hero;
        hero->f2EF0->f34 |= 0x1020;
        hero->f2EF0->f34 |= 0x46;
        hero->f2EF0->f36 |= 2;
        D_00248F80[hero->f2EF0->f22] = D_00248F80[D_0024B86C[0]];
        hero->f2EF0->f24->f46 = 5;
        hero->f2EF0->f64 = 0x10;
        hero->f2EF0->f65 = 0x20;
        hero->f2EF0->f10 = hero->fA0;
        hero->f2EF0->fF0 = hero->fB0.q;
        moby_update_bounds(hero->f2EF0);
    }
    hero->f2C7C = 0;
    hero->f2C78 = 0;
    hero->f204 = D_004CEDF0[hero->f2EE4].f10;
    hero->f240 = D_004CEDF0[hero->f2EE4].f10 * D_004CEDF0[hero->f2EE4].f10;
    hero->f1F0 = D_004CEDF0[hero->f2EE4].f14;
    hero->f1F4 = D_004CEDF0[hero->f2EE4].f18;
    func_L00_006A96C0(hero->f2EF0, hero->f2F10);
    if (hero->f2F14 == 0) {
        hero->f2EF0->fBE |= 0x10;
        hero->f2EF0->fBE &= ~8;
    } else if (hero->f2F14 == 1) {
        hero->f2EF0->fBE |= 8;
        hero->f2EF0->fBE &= ~0x10;
    }
    hero_by_player[player] = hero;
    hero->f2F28 = remote;
    func_L00_006AC5B8(hero);
    hero->f2EFC->f10 = hero->fB0.q;
    hero->f2CE0 = hero->fB0.q;
    euler_basis(hero->f2EFC->f390, hero->fB0.f);
    euler_matrix(hero->f20, hero->fB0.f);
    euler_basis(hero->f2EF0->fC0, hero->fB0.f);
    hero->f1A60 = hero->f20[0];
    hero->f19D0 = 0.0f;
    hero->f19B0 = hero->fB0.f[2];
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0x3F333333, 0);
    hero->fF0 = vu0_join(xy, zw);
    hero->fF0 = turned(hero->fF0, hero->f20);
    hero->fF0 = vu0_add_xyz(hero->fF0, hero->fA0);
    copy_aligned(hero->f2CF0, hero->f2EFC->f390, 0x30);
    func_00457A58(hero->f1970, &hero->fA0, hero->fB0.f[2], 0.0f, hero->f634);
    hero->f1A9C = 0;
    hero->f1AA8 = hero->f2F10;
    hero->f1A60 = vector_from_angles(&D_00223120, 1.0f, hero->f19B0, -hero->f19D0);
    func_00522868(hero, 2);
    weapon_set_ammo(hero->f26E4, 2, weapon_get_max_ammo(hero->f26E4, 2));
    hero->f25CC = 0;
    if (match_rules->f1F != 0) {
        func_00522AF8(hero, 0x11, 0, -1);
    }
    func_00522AF8(hero, 0x12, 0, -1);
    moby_set_anim(hero->f2EF0, 0, -1, 0.0f);
}
