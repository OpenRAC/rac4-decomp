/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 point_count;
    u8 pad4[0xC];
    vu0_q points[1];
} Spline;

typedef struct {
    vu0_q f0;
    Spline *spline;
    u8 pad14[4];
    s32 is_closed;
} GateRoute;

typedef struct {
    u8 pad0[0xFC];
    u8 fFC;
    u8 padFD[3];
    GateRoute *route;
    s32 f104;
    s32 activation_area;
} PathGateVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    PathGateVars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

extern s32 game_state;
extern s32 current_level;
extern s32 current_mission;
extern s32 D_00222A98;
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 func_L00_005A00F8(void);
extern void path_chain_create(Moby *);
extern void path_bounding_sphere_update(Moby *);
extern void route_gate_release_parts(Moby *);
extern void route_gate_bind_rail(Moby *);
extern void route_gate_draw_beam(Moby *);
extern void path_chain_update(Moby *);
extern s32 area_contains_any_player(s32);
extern s32 sound_voice_is_active(s32, void *);

/* Updates a gate that follows a route: notes whether the route is a closed loop, then opens and closes with its two
   switches, with other sounds in the last mission, and is drawn while it is in use. */
void path_gate_update(Moby *self) {
    PathGateVars *vars = self->pvars;
    s32 state;

    if (self->state == 0) {
        route_gate_bind_rail(self);
    }
    if ((current_level == 0xE || current_level == 0x22) && current_mission == 0 && vars->route != NULL && vars->route->spline != NULL) {
        vu0_q saved[1];
        Spline *path = vars->route->spline;
        vu0_q *last = (vu0_q *)((path->point_count << 4) + (s32)path);
        vu0_q gap = vu0_sub_xyz(*last, path->points[0]);
        vu0_q sum = vu0_dot_xyz(gap, gap);

        saved[0] = sum;
        if (vu0_read_x(sum) < 0.5f) {
            vars->route->is_closed = 1;
        } else {
            vars->route->is_closed = 0;
        }
    }
    state = self->state;
    if (state == 1) {
        if (vars->f104 == -1 || area_contains_any_player(vars->activation_area) != 0) {
            path_chain_create(self);
            if (game_state == 1 || func_L00_005A00F8() != 0) {
                sound_play_moby(1, 0x110, self);
            } else {
                sound_play_moby(1, 0, self);
            }
            moby_set_state(self, 2, -1);
        }
        callback_list_append(&D_00222A98, route_gate_draw_beam, self);
    } else if (state == 2) {
        if (sound_voice_is_active(0, self) == 0 && vars->fFC == 0) {
            if (game_state == 1 || func_L00_005A00F8() != 0) {
                sound_play_moby(0, 0x114, self);
            } else {
                sound_play_moby(0, 4, self);
            }
        }
        if (vars->fFC != 0 || (self->fBE & 4)) {
            path_chain_update(self);
            path_bounding_sphere_update(self);
            self->fBE &= ~4;
        }
        if (vars->activation_area != -1 && area_contains_any_player(vars->activation_area) == 0) {
            route_gate_release_parts(self);
            moby_set_state(self, 1, -1);
        }
        callback_list_append(&D_00222A98, route_gate_draw_beam, self);
    } else if (state == 3) {
        vars->route->f0 = vu0_set_w(vars->route->f0, vu0_w_bits(0));
    }
}
