/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct Angles {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Angles;

typedef struct Row {
    vu0_q q;
} Row;

typedef struct Methods {
    u8 pad0[0x2C];
    void (*f2C)(Hero *, Moby *, vu0_q *, void *, s32);
} Methods;

typedef struct Vars {
    f32 *f0;
    u8 pad4[0x4C];
    f32 f50;
    s32 f54;
    u8 pad58[0xC];
    f32 f64;
    u8 pad68[0x16];
    s16 f7E;
    u8 pad80[0xC];
    u8 f8C;
    u8 pad8D[0x53];
    Hero *fE0;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[2];
    u8 f22;
    u8 pad23;
    u8 *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u16 f36;
    u8 pad38[0x28];
    s32 f60;
    u8 f64;
    u8 f65;
    u8 pad66[0xE];
    s16 f74;
    u8 pad76[0x36];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
    vu0_q fF0;
};

typedef struct Camera {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x370];
    vu0_q f390[3];
    u8 pad3C0[0xB0];
} Camera;

typedef struct Pad {
    u8 pad0[0x56C];
    void (*f56C)();
    void *f570;
} Pad;

typedef struct Link {
    u8 pad0[0x38];
    s32 f38;
} Link;

typedef struct NetPlayer {
    s32 f0;
    Link *f4;
    u8 pad8[0xAC0];
    s32 fAC8;
    s32 fACC;
} NetPlayer;

struct Hero {
    s32 f0;
    u8 pad4[0x10];
    Methods *f14;
    u8 pad18[8];
    vu0_q f20[4];
    u8 pad60[0x40];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0xF0];
    f32 f1F0;
    f32 f1F4;
    u8 pad1F8[0xC];
    f32 f204;
    u8 pad208[0x38];
    f32 f240;
    u8 pad244[0x178];
    s16 f3BC;
    u8 pad3BE[0x276];
    s32 f634;
    u8 pad638[0x1338];
    u8 f1970[0x40];
    f32 f19B0;
    u8 pad19B4[0x1C];
    f32 f19D0;
    u8 pad19D4[0x8C];
    vu0_q f1A60;
    u8 pad1A70[0x2C];
    s32 f1A9C;
    u8 pad1AA0[8];
    s32 f1AA8;
    u8 pad1AAC[0x50];
    f32 f1AFC;
    u8 pad1B00[0x49C];
    f32 f1F9C;
    s32 f1FA0;
    u8 pad1FA4[0xC];
    f32 f1FB0;
    u8 pad1FB4[0x16];
    s16 f1FCA;
    u8 pad1FCC[0xC];
    u8 f1FD8;
    u8 pad1FD9[0x33F];
    s32 f2318;
    u8 pad231C[0x33D];
    u8 f2659;
    u8 pad265A[0x10];
    u8 f266A;
    u8 pad266B[0x79];
    void *f26E4;
    u8 pad26E8[0x6F4];
    s32 f2DDC;
    u8 pad2DE0[0x40];
    f32 f2E20;
    u8 pad2E24[0x4C];
    u8 f2E70;
    u8 f2E71;
    u8 pad2E72[0x72];
    u8 f2EE4;
    u8 pad2EE5[7];
    f32 *f2EEC;
    Moby *f2EF0;
    s32 f2EF4;
    u8 pad2EF8[4];
    Camera *f2EFC;
    Pad *f2F00;
    f32 f2F04;
    f32 f2F08;
    f32 f2F0C;
    s32 f2F10;
    s32 f2F14;
    s32 f2F18;
    u8 pad2F1C[8];
    f32 f2F24;
    NetPlayer *f2F28;
    u8 pad2F2C[3];
    u8 f2F2F;
    u8 pad2F30[0xBA];
    u8 f2FEA;
    u8 pad2FEB;
    u8 f2FEC[0x1F4];
    s32 f31E0;
    u8 pad31E4[0xC];
};

typedef struct Settings {
    u8 pad0[0xFA];
    u8 fFA[10];
    u8 f104[10];
} Settings;

typedef struct Rules {
    u8 pad0[9];
    s8 f9;
    u8 padA[0x15];
    s8 f1F;
    u8 pad20;
    s8 f21;
    u8 pad22[8];
    u8 f2A;
} Rules;

typedef struct Profile {
    u8 pad0[0x10];
    s32 f10;
} Profile;

typedef struct Options {
    u8 pad0[0x18];
    s32 f18[3][4];
    s32 f48[3][4];
    s32 f78[3][4];
    u8 fA8[8];
} Options;

typedef struct Skins {
    u8 pad0[0x130];
    s32 f130[2];
} Skins;

extern void *func_L00_006EF740(void *);
extern s32 func_L00_006ACA40(s32);
extern Moby *func_0046C1F0(s32, s32);
extern void func_0047C2F0(void *, void *);
extern s32 func_L00_006F9288(s32);
extern void func_L00_006ACEE0(Moby *, s32);
extern void func_L00_00609350(void *, s32);
extern void func_L00_006FAF00();
extern void hero_get_spawn_point(Hero *, vu0_q *, Angles *, s32);
extern void func_0051DAC0(Hero *, s32);
extern void func_00458270(void *, vu0_q *, f32, f32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern void func_00458520(void *, vu0_q *, f32, f32);
extern void func_00526448(Hero *);
extern void moby_update_bounds(Moby *);
extern s32 func_0015FA78(s32, vu0_q *, Angles *, s32, f32, s32, s32, s32, NetPlayer **);
extern void hero_reset_inventory(Hero *);
extern void func_005270D8(Hero *, s32);
extern s32 func_00527028(Hero *);
extern void func_00523CF0(Hero *, s32, s32, s32);
extern s32 func_00523A60(Hero *, s32);
extern void func_00548F88(s32, s32, s32);
extern void weapon_give(void *, s32, s32, s32, s32);
extern void func_005140F0(Hero *);
extern void camera_reset(s32, s32);
extern void func_L00_006AFDD8(void *);
extern void func_L00_00706080(void *);

extern Hero hero_list[];
extern Methods D_L00_004B5A50;
extern Profile D_001721E0;
extern struct { Settings *p; } D_0021E070;
extern Hero *hero_by_player[];
extern f32 D_L00_004CF0F0[];
extern Camera D_00230380[];
extern Pad *D_0021DE60[2];
extern struct { s32 *p; } hero_count_ptr;
extern s32 D_0021DE50;
extern s32 D_00223220[2];
extern u8 D_L00_00249080[];
extern u8 D_L00_0024B96C[];
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern s32 camera_turn_speed_setting[][10];
extern Options D_00171DB8;
extern Skins D_001DFB30;
extern struct { s32 v; } is_multiplayer;
extern Rules *match_rules;

/* x, y, z and a zero as a quadword. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z)
{
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of the rotation by angle's x, y and z, each to its own place. */
static __inline__ void euler_basis(vu0_q *x, vu0_q *y, vu0_q *z, const f32 *angle)
{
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
    *x = make_row(cy * cz, cy * sz, -sy);
    *y = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    *z = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* v by the four rows of m. */
static __inline__ void rotate(vu0_q *out, vu0_q v, const vu0_q *m)
{
    *out = vu0_turn4(v, m);
}

/* offset turned by basis and put at the hero's place. */
static __inline__ void place_point(const Hero *hero, const vu0_q *basis, vu0_q *out, vu0_q offset)
{
    vu0_q turned[1];

    *out = offset;
    rotate(&turned[0], *out, basis);
    *out = turned[0];
    *out = vu0_add_xyz(*out, hero->fA0);
}

/* Runs the constructor over the record and gives the record back. */
static inline Hero *hero_init(Hero *hero)
{
    func_L00_006EF740(hero);
    return hero;
}

/* Puts local player index's hero into a match: builds its record and object, places it, sets up camera, pad, health
   and network data, and hands out the starting weapons. The hero is
   marked as standing on a slope when its up vector's z is under 0.866. */
void func_L00_006EEAF8(s32 index)
{
    Angles zero, angle;
    Row size;
    vu0_q place, eye, xy;
    s32 player = 0;
    vu0_q ones;
    Hero *hero;
    vu0_q *basis;
    Moby *moby;
    s32 count;
    s32 forced;
    s32 team;
    s32 i;

    hero = hero_init(&hero_list[index]);
    hero->f2F10 = -1;
    hero->f14 = &D_L00_004B5A50;
    count = 0;
    for (i = 0; i < 10; i++) {
        if (D_0021E070.p->f104[i] == D_001721E0.f10) {
            if (count == index) {
                player = i;
                break;
            }
            count++;
        }
    }
    moby = func_0046C1F0(func_L00_006ACA40(player), 0xF0);
    func_0047C2F0(moby, 0);
    moby->f74 = 0;
    team = D_0021E070.p->fFA[player];
    moby->f36 = ((moby->f36 | 0x8000) & 0x87FF) | (team << 11);
    moby->f34 |= 0x10;
    moby->f60 = func_L00_006F9288(team);
    size.q = vu0_pack(vu0_pair_const(0x41C80000, 0x41C80000), vu0_pair_const(0x41C80000, 0));
    qzero_r(&zero);
    hero->f14->f2C(hero, moby, &size.q, &zero, player);
    hero->f2F14 = D_0021E070.p->fFA[hero->f2F10];
    hero_by_player[hero->f2F10] = hero;
    func_L00_006ACEE0(hero->f2EF0, hero->f2F10);
    if (hero->f2F14 == 0) {
        hero->f2EF0->fBE |= 0x10;
        hero->f2EF0->fBE &= ~8;
    } else if (hero->f2F14 == 1) {
        hero->f2EF0->fBE |= 8;
        hero->f2EF0->fBE &= ~0x10;
    }
    hero->f2EEC = D_L00_004CF0F0;
    hero->f2EE4 = 0;
    hero->f2E20 = 50.0f;
    hero->f2F24 = 50.0f;
    hero->f2F2F = 0xFF;
    hero->f266A = 0;
    hero->f2E70 = 0;
    hero->f2E71 = 0;
    hero->f2EFC = &D_00230380[index];
    hero->f2EF4 = 0;
    hero->f2F18 = 0;
    hero->f31E0 = 0;
    hero->f2FEA = index;
    hero->f2F00 = D_0021DE60[index];
    if (*hero_count_ptr.p >= 3) {
        func_L00_00609350(hero->f2F00, 2);
    } else {
        func_L00_00609350(hero->f2F00, D_0021DE50);
    }
    hero->f2F00->f56C = func_L00_006FAF00;
    hero->f2F00->f570 = hero->f2FEC;
    hero->f3BC = 10;
    if (*hero_count_ptr.p >= 2) {
        hero->f2EF0->f64 = 0x10;
        hero->f2EF0->f65 = 0x20;
    }
    {
        f32 *sizes = hero->f2EEC;

        hero->f204 = sizes[4];
        hero->f240 = sizes[4] * sizes[4];
        hero->f1F0 = sizes[5];
        hero->f1F4 = sizes[6];
    }
    hero_get_spawn_point(hero, &place, &angle, 1);
    hero->fA0 = place;
    hero->fB0 = *(vu0_q *)&angle;
    hero->f2EFC->f10 = *(vu0_q *)&angle;
    euler_basis(&hero->f20[0], &hero->f20[1], &hero->f20[2], (f32 *)&hero->fB0);
    vu0_store_axis3(hero->f20);
    euler_basis(&hero->f2EF0->fC0[0], &hero->f2EF0->fC0[1], &hero->f2EF0->fC0[2], (f32 *)&hero->fB0);
    forced = 0;
    if (((f32 *)&hero->f20[2])[2] < 0.866f || forced) { /* FAKEMATCH: forced is always 0 and leaves no code; its label ends the block, so that cse does not carry an address and the zero over the if. */
        hero->f2659 = 1;
    }
    func_0051DAC0(hero, 1);
    hero->f19D0 = 0.0f;
    hero->f1A60 = hero->f20[0];
    hero->f19B0 = ((f32 *)&hero->fB0)[2];
    xy = vu0_pair_const_q(0, 0);
    place_point(hero, hero->f20, &hero->fF0, vu0_join(xy, vu0_pair_const_q(0x3F333333, 0)));
    euler_basis(&hero->f2EFC->f390[0], &hero->f2EFC->f390[1], &hero->f2EFC->f390[2], &angle.x);
    basis = hero->f20;
    if (D_00171DB8.fA8[hero->f2F10] == 1) {
        hero->f1AFC = 2.0f;
    } else {
        hero->f1AFC = 1.15f;
    }
    ones = vu0_ones();
    eye = vu0_resize_by(&basis[2], hero->f1AFC, ones);
    eye = vu0_add_xyz(eye, hero->fA0);
    func_00458270(hero->f1970, &eye, ((f32 *)&hero->fB0)[2], 0.0f, hero->f634);
    hero->f1A9C = index;
    hero->f1AA8 = hero->f2F10;
    hero->f1A60 = func_004FF8C0(D_00223220, 1.0f, hero->f19B0, -hero->f19D0);
    func_00458520(hero->f1970, &eye, ((f32 *)&hero->fB0)[2], 0.0f);
    func_00526448(hero);
    if (hero->f2EF0 != 0) {
        hero->f2EF0->f30 = 0xFF;
        hero->f2EF0->f10 = place;
        hero->f2EF0->fF0 = *(vu0_q *)&angle;
        hero->f2EF0->f34 |= 0x1000;
        hero->f2EF0->f34 |= 0x66;
        hero->f2EF0->fAC->fE0 = hero;
        hero->f2EF0->fAC->f0 = &hero->f2EF0->fAC->f50;
        hero->f2EF0->fAC->f50 = hero->f2E20;
        hero->f2EF0->fAC->f54 = 0x32;
        hero->f2EF0->fAC->f64 = 0.65f;
        hero->f2EF0->fAC->f7E = hero->f2F14;
        hero->f2EF0->fAC->f8C = 1;
        D_L00_00249080[hero->f2EF0->f22] = D_L00_00249080[D_L00_0024B96C[0]];
        hero->f1FA0 = 0x32;
        hero->f1F9C = hero->f2E20;
        hero->f1FCA = hero->f2F14;
        hero->f1FB0 = 0.65f;
        hero->f1FD8 = 1;
        hero->f2EF0->f24[0x46] = 5;
        hero->f2EF0->f36 |= 2;
        moby_update_bounds(hero->f2EF0);
    }
    for (i = 0; i < 3; i++) {
        camera_invert_pitch[i][player] = D_00171DB8.f18[i][index];
        camera_invert_yaw[i][player] = D_00171DB8.f48[i][index];
        camera_turn_speed_setting[i][player] = D_00171DB8.f78[i][index];
    }
    func_0015FA78(hero->f2F10, &place, &angle, hero->f2EE4, hero->f2E20, hero->f2F14, hero->f2318,
                  D_001DFB30.f130[index], &hero->f2F28);
    hero->f0 = hero->f2F28->f4->f38;
    if (is_multiplayer.v == 1) {
        hero_reset_inventory(hero);
    }
    if (match_rules->f21 != 0) {
        func_005270D8(hero, 3);
    } else {
        s32 weapon = func_00527028(hero);

        func_00523CF0(hero, weapon, 0, -1);
        func_00523A60(hero, weapon);
        func_00548F88(hero->f2FEA, weapon, -1);
    }
    if (is_multiplayer.v != 1 || (match_rules->f9 != 0 && match_rules->f2A == 1)) {
        func_00523CF0(hero, 0xD, 0, -1);
        func_00548F88(hero->f2FEA, 0xD, -1);
    }
    if (match_rules->f1F != 0) {
        func_00523CF0(hero, 0x11, 0, -1);
    }
    weapon_give(hero->f26E4, 0xE, 0, 0, 0);
    func_00523CF0(hero, 0x12, 0, -1);
    hero->f2DDC = 0;
    func_005140F0(hero);
    camera_reset(index, 1);
    func_L00_006AFDD8(hero);
    hero->f2F28->fAC8 = -1;
    hero->f2F28->fACC = -1;
    func_L00_00706080(hero->f26E4);
    {
        vu0_q position = hero->fA0;

        hero->f2F04 = vec_x(position);
        hero->f2F08 = vec_y(position);
        hero->f2F0C = vec_z(position);
    }
}
