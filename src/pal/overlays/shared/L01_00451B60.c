/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} Calls;

struct Player {
    u8 pad0[0x14];
    Calls *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    s32 f26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *f2F00;
};

typedef struct {
    u8 pad0[0x329];
    u8 f329;
    u8 f32A;
    u8 pad32B[0x344 - 0x32B];
    Player *player;
    u8 pad348[0x360 - 0x348];
    vu0_q f360;
    f32 f370;
    s32 f374;
    u8 pad378[0x37E - 0x378];
    s16 f37E;
} Vars;

struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0;
    vu0_q padD0;
    vu0_q fE0;
};

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} View;

typedef struct {
    vu0_q q;
} Point;

extern View cameras[];
extern u8 *D_00298A58[];
extern u8 D_L01_003A6970[];
extern s32 func_00439330(void *, void *);
extern f32 func_00454328(f32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 color_cycle_get(s32);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern void *func_0054A290__pal(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_0054BD48(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_0044F9B8(Moby *, vu0_q, vu0_q);
extern s32 func_L01_0067D0D8(Player *);

/* A vector made one long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Turns the vector at `at` about an axis. A macro: the cleared vector and the word of the root of 2 are variables of the loop
 * that turns the vector, so the compiler moves both in front of it. */
#define TURN_ABOUT(at, axis, half)                                                                                    \
    {                                                                                                                 \
        vu0_q clear, quat, unit, lanes, scaled, *out = (at), *made = &quat, from = *(at), way = (axis);               \
        s32 word, vf15;                                                                                               \
                                                                                                                      \
        unit = unit_of(way);                                                                                          \
        word = vu0_root2_word();                                                                                      \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(clear));                                                            \
        lanes = vu0_c60_apart(half, vf15);                                                                            \
        *made = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), clear, lanes);                                                \
        scaled = vu0_scale_by_word(quat, word);\
        *out = vu0_spin_back(from, scaled);                                                                           \
    }

/* The view of a player. */
static __inline__ View *view_of(Player *player) {
    return &cameras[player->f14->f4C(player)];
}

/* An angle turned by a step. */
static __inline__ void angle_by(f32 *a, f32 b) { *a = func_00454328(*a, b); }

/* A vector scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resized(const vu0_q *v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_at_open_in(v, length, saved);
}

/* Whether a particle was made. */
static __inline__ u8 is_there(u8 *part) { return part != 0; }

/* One of the four textures of the ring. */
static __inline__ u8 any_texture(void) { return D_00298A58[0x1A0 / 4][func_00472E70(0, 3)]; }

/* Gives a new particle its texture. */
static __inline__ void dress(u8 *part) {
    if (is_there(part)) {
        part[2] = any_texture();
    }
}

/* Fires the weapon: two sparks for each step of a ring around the player. */
void func_L01_00451B60(Moby *moby, vu0_q position, vu0_q direction) {
    Vars *vars = moby->vars;
    vu0_q speed;
    Point side;
    s32 color, count, i, j;
    f32 angle;

    vars->f329 = 1;
    if (vars->player->f266D != 0) {
        view_of(vars->player)->f40 = 0.1f;
        view_of(vars->player)->f48 = 75;
        view_of(vars->player)->f2C = 0;
        view_of(vars->player)->f20 = 0.2f;
        view_of(vars->player)->f28 = 50;
        view_of(vars->player)->f2C = 0;
    }
    angle = 0.0f;
    color = 0x204080;
    vars->f374 = func_00439330(D_L01_003A6970, vars->player->f2F00);
    func_L01_0044F9B8(moby, position, direction);
    func_004E2F98(0, 0, moby, 0x210B);
    vars->f360 = position;
    if (func_0054BD48(vars->player->f26E4, 15) == 3) {
        color = 0x804020;
    }
    if (vars->f37E == 2) {
        color = color_cycle_get(0);
    }
    count = func_L01_0067D0D8(vars->player) * 10;
    for (i = 0; i < count; i++) {
        side.q = resized(&vars->player->f2EF0->fC0, 2.0f);
        TURN_ABOUT(&side.q, vars->player->f2EF0->fE0, angle * 0.5f);
        speed = resized(&side.q, 0.32000002f);
        side.q = vu0_add_xyz(position, side.q);
        angle_by(&angle, 0.12217305f);
        for (j = 0; j < 2; j++) {
            s32 life = (func_00472E70(12, 18) * 5 + 2) / 6;
            s32 fade = func_00472E70(-1, -3);
            u8 *part = func_L00_0061AB40(&side.q, &speed, life, color, fade, 0x70, 0, 0, 147000.0f,
                                         func_00472EB8(1.4f, 1.6f) * 210000.0f, -0.00040000002f);
            dress(part);
        }
    }
    func_0054A290__pal(15, 0);
    alpha_mod_installed_count(vars->player->f26E4, 15, 4);
    vars->f32A = 15;
    vars->f370 = 2.0f;
}
