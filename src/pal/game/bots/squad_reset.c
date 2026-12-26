/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 active, f1, f2, f3;
    s32 f4, f8;
    u8 padC[8];
    s32 f14;
    u8 pad18[0x18];
    s32 f30;
    u8 pad34[0x5C];
    vu0_q step, fA0;
    vu0_q points[4];
    u8 padF0[0xD0];
    s32 f1C0[4];
    s32 f1D0[4];
    u8 pad1E0[0x14];
    u8 open[0x11];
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
extern Player *D_0021EE38;
extern u8 D_00171C00[];
extern s32 current_level;
extern s32 current_challenge_index;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 rand_int_pal(s32, s32);
extern void ui_overlays_request_forward_pal(s32, s32, s32);

/* The unit vector along x. */
static __inline__ vu0_q along_x(void) {
    vu0_q xy = vu0_xy_const(0x3F800000, 0);
    vu0_q z = vu0_z_const(0);

    return vu0_join(xy, z);
}

/* Resets the state and points it along the first player's view. The stores of f4 and f8 go through *& so that GCC takes them
 * for plain words: as members they stand behind those of f1 and f2 (6 words). */
void squad_reset(void) {
    vu0_q *out;
    s32 i, j;

    squad_state.active = 1;
    *&squad_state.f4 = -1;
    *&squad_state.f8 = 0;
    squad_state.f1 = 0;
    squad_state.f2 = 0;
    out = &squad_state.step;
    *out = D_0021EE38->body ? vu0_scale_xyz(D_0021EE38->body->forward, vu0_const_x(0x3CA3D70B))
                            : vu0_scale_xyz(along_x(), vu0_const_x(0x3CA3D70B));
    squad_state.f3 = 0;
    squad_state.f14 = -1000;
    squad_state.f30 = rand_int_pal(1, 2);
    qzero(&squad_state.fA0);
    for (j = 0; j < 4; j++) {
        qzero(&squad_state.points[j]);
        squad_state.f1D0[j] = 0;
        squad_state.f1C0[j] = 0;
    }
    for (i = 0; i < 17; i++) {
        squad_state.open[i] = D_00171C00[i] != 0;
    }
    if (current_level == 11 && current_challenge_index == 2) {
        squad_state.f2 = 1;
    }
    if (is_online_game == 0 && D_0021EE58 == 0) {
        ui_overlays_request_forward_pal(0, 8, 0);
    }
}
