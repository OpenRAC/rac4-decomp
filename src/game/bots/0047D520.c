/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 on;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    s32 f8;
    u8 padC[8];
    s32 f14;
    u8 pad18[0x18];
    s32 f30;
    u8 pad34[0x5C];
    vu0_q step;
    vu0_q fA0;
    vu0_q points[4];
    u8 padF0[0xD0];
    s32 f1C0[4];
    s32 f1D0[4];
    u8 pad1E0[0x14];
    u8 open[17];
} State;

typedef struct {
    u8 pad0[0xC0];
    vu0_q forward;
} Body;

typedef struct {
    u8 pad0[0x2EF0];
    Body *body;
} Player;

extern State D_0026F430;
extern u8 D_00171B80[];
extern Player *D_0021EDB8[1];
extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_challenge_index;
extern s32 rand_int(s32, s32);
extern void func_00496E78(s32, u32, s32);

/* Resets the state, points its step along the player at one unit a second, and notes which entries are open. */
void func_0047D520(void) {
    s32 i, j;
    vu0_q *step;
    vu0_q forward;
    vu0_q moved;

    D_0026F430.on = 1;
    D_0026F430.f8 = 0;
    D_0026F430.f1 = 0;
    D_0026F430.f2 = 0;
    D_0026F430.f4 = -1;
    step = &D_0026F430.step;
    if (D_0021EDB8[0]->body != 0) {
        forward = D_0021EDB8[0]->body->forward;
        moved = vu0_scale_xyz(forward, vu0_const_x(0x3C888889));
    } else {
        vu0_q xy = vu0_xy_const(0x3F800000, 0);
        vu0_q zw = vu0_z_const(0);

        forward = vu0_join(xy, zw);
        moved = vu0_scale_xyz(forward, vu0_const_x(0x3C888889));
    }
    *step = moved;
    D_0026F430.f3 = 0;
    D_0026F430.f14 = -1000;
    D_0026F430.f30 = rand_int(1, 2);
    qzero(&D_0026F430.fA0);
    for (j = 0; j < 4; j++) {
        qzero(&D_0026F430.points[j]);
        D_0026F430.f1D0[j] = 0;
        D_0026F430.f1C0[j] = 0;
    }
    for (i = 0; i < 17; i++) {
        D_0026F430.open[i] = D_00171B80[i] != 0;
    }
    if (current_level == 11 && current_challenge_index == 2) {
        D_0026F430.f2 = 1;
    }
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        func_00496E78(0, 8, 0);
    }
}
