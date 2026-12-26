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

extern State squad_state;
extern u8 D_00171B80[];
extern Player *D_0021EDB8[1];
extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_challenge_index;
extern s32 rand_int(s32, s32);
extern void ui_overlays_request_forward(s32, u32, s32);

/* Resets the state, points its step along the player at one unit a second, and notes which entries are open. */
void squad_reset(void) {
    s32 i, j;
    vu0_q *step;
    vu0_q forward;
    vu0_q moved;

    squad_state.on = 1;
    squad_state.f8 = 0;
    squad_state.f1 = 0;
    squad_state.f2 = 0;
    squad_state.f4 = -1;
    step = &squad_state.step;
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
    squad_state.f3 = 0;
    squad_state.f14 = -1000;
    squad_state.f30 = rand_int(1, 2);
    qzero(&squad_state.fA0);
    for (j = 0; j < 4; j++) {
        qzero(&squad_state.points[j]);
        squad_state.f1D0[j] = 0;
        squad_state.f1C0[j] = 0;
    }
    for (i = 0; i < 17; i++) {
        squad_state.open[i] = D_00171B80[i] != 0;
    }
    if (current_level == 11 && current_challenge_index == 2) {
        squad_state.f2 = 1;
    }
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        ui_overlays_request_forward(0, 8, 0);
    }
}
