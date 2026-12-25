/* cflags: -G16 -mvu0-use-vf0-vf18 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    f32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    s16 fC;
    s16 fE;
} State;

typedef struct {
    u8 pad0[0x74];
    State state;
    s16 f84;
    u16 f86;
    u8 pad88;
    u8 f89;
    s16 f8A;
    s16 f8C;
    s16 f8E;
    u8 pad90[4];
    s32 f94;
    u8 pad98[0xB0 - 0x98];
} CamObj;

typedef struct {
    s32 f0;
    CamObj *object;
    u8 pad8[0x1C - 8];
    u8 f1C;
    u8 pad1D[2];
    u8 f1F;
} Settings;

typedef struct Inst {
    u8 pad0[0xC];
    u16 fC;
    u8 padE[0x1C - 0xE];
    Settings *f1C;
} Inst;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    u8 pad70[0xAC - 0x70];
    f32 fAC;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    s32 fC0;
    s32 fC4;
    u8 padC8[4];
    s32 fCC;
    u8 padD0[0xE4 - 0xD0];
    s32 fE4;
    s32 fE8;
} Follow;

typedef struct {
    u8 pad0[0x54];
    s32 f54;
    u8 pad58[8];
    u8 follow[0x80 - 0x60];
    vu0_q f80;
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
    u8 padD0[0x190 - 0xD0];
    vu0_q f190;
    u8 pad1A0[8];
    f32 f1A8;
    u8 pad1AC[0x2B0 - 0x1AC];
    s16 f2B0;
    u8 pad2B2[0x400 - 0x2B2];
    s32 tail[8];
    vu0_q f420;
    u8 pad430[0x460 - 0x430];
    s32 f460;
    s32 f464;
    u8 pad468[8];
} Camera;

typedef struct {
    Inst *f0;
    s32 f4;
} Placed;

extern s32 D_0023A6D0[16];
extern Camera mp_players[];
extern u8 D_0023A610[4][0x30];
extern CamObj D_0022E2D0[4][0x30];
f32 camera_arm_blend[4] = { 0.85f, 0.85f, 0.85f, 0.85f };
extern s32 D_002220C0[4];
extern Placed D_002220D0;
extern void func_0043A068(s32);
extern void func_L00_0059AA78(s32);
extern s32 func_L00_0059E998(s32);
extern void camera_reset(s32, s32);

/* The vector (0, 0, 1, 1). */
static __inline__ vu0_q forward(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0x3F800000);

    return vu0_join(xy, zw);
}

/* Clears one player's entry of a table. */
static __inline__ void clear(s32 *table, s32 player) {
    table[player] = 0;
}

/* Clears a camera object's run state and takes its kind from the settings. */
static __inline__ void reset(State *state, const Settings *settings) {
    state->fE = -1;
    state->fC = -1;
    state->f9 = 0;
    state->fA = 0;
    state->f4 = -1.0f;
    state->f8 = settings->f1C;
}

/* Resets the camera system: every player's camera, its object slots and the level's camera instances. */
void func_L00_0059EB48(void) {
    s32 i;
    s32 player;
    s32 j;

    for (j = 0; j < 16; j++) {
        D_0023A6D0[j] = 0;
    }
    for (player = 0; player < 4; player++) {
        Camera *camera = &mp_players[player];
        Follow *follow;
        s32 *tail;
        f32 value;

        camera->f460 = 0;
        camera->f464 = 0;
        func_0043A068(player);
        camera->f54 = 0;
        camera->f420 = 0;
        follow = (Follow *)camera->follow;
        camera->fA0 = camera->f90 = camera->f80 = forward();
        camera->f2B0 = 0;
        camera->fC0 = camera->f190;
        qzero_r(&camera->fB0);
        follow->fC4 = 0;
        follow->fE4 = 0;
        follow->fC0 = 0;
        follow->fCC = 0;
        follow->fE8 = 0;
        camera_arm_blend[player] = 0.85f;
        value = camera->f1A8;
        follow->fBC = value;
        follow->fB8 = value;
        follow->fB4 = value;
        follow->fB0 = value;
        follow->fAC = value;
        for (i = 0; i < 48; i++) {
            CamObj *object = &D_0022E2D0[player][i];

            object->f8E = 0;
            object->f94 = player;
            D_0023A610[player][i] = 0;
        }
        tail = camera->tail;
        func_L00_0059AA78(player);
        for (i = 0; i < D_002220D0.f4; i++) {
            s32 k;
            Settings *settings = D_002220D0.f0[i].f1C;
            CamObj *object = &D_0022E2D0[player][i];

            D_0022E2D0[player][i].f84 = i;
            settings->object = object;
            D_0022E2D0[player][i].f8E = 0;
            D_0022E2D0[player][i].f89 = 0;
            D_0022E2D0[player][i].f8A = 0;
            reset(&object->state, settings);
            object->state.f0 = settings->f1F;
            D_0022E2D0[player][i].f86 = D_002220D0.f0[i].fC;
            D_0023A610[player][i] = 1;
            for (k = 1; k < 4; k++) {
                D_0022E2D0[k][i].f86 = D_002220D0.f0[i].fC;
            }
            D_0022E2D0[player][i].f8C = func_L00_0059E998((s16)D_0022E2D0[player][i].f86);
        }
        camera_reset(player, 1);
        camera->f2B0 = 0;
        tail[3] = 0;
        tail[1] = 0;
        camera->tail[0] = 0;
        tail[4] = 0;
        clear(D_002220C0, player);
    }
}
