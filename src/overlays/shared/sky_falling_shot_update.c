/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    vu0_q landing;
    u8 pad30[0x30];
    f32 fade;
    u8 pad64[4];
    s32 sound;
    u8 pad6C[0x184];
    u8 trail[0x10];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
} Moby;

extern vu0_q D_0023EE20;
extern s32 D_00222528;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 sound_is_playing_on_moby(Moby *, s16);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void trail_update(void *, vu0_q, void *);
extern s32 path_is_at_least_length(void *, void *, f32);
extern void meteor_impact_burst(Moby *, vu0_q *);
extern void meteor_queue_draw(Moby *);

/* Flies a falling shot from the sky to the ground: fades by height, bursts on a hit and ends with its trail. */
void sky_falling_shot_update(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q last;

    if (vars->sound != -1 && sound_is_playing_on_moby(moby, vars->sound) == 0) {
        vars->sound = -1;
    }
    if (moby->state < 6) {
        if (vars->sound == -1) {
            vars->sound = sound_play_moby(0, 4, moby);
        }
    } else if (vars->sound != -1) {
        sound_stop_handle(vars->sound);
        vars->sound = -1;
    }
    last = vars->position;
    switch (moby->state) {
    case 1:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (vec_z(vars->position) < 300.0f) {
            vars->fade = 1.0f;
            moby_set_state(moby, 2, -1);
        } else {
            vars->fade = 1.0f - (vec_z(vars->position) - 300.0f) / 100.0f;
        }
        trail_update(&D_00222528, moby->position, vars->trail);
        meteor_queue_draw(moby);
        break;
    case 2:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (coll_test_line(&last, &vars->position, 4, 0, 0) != 0) {
            vars->position = D_0023EE20;
            meteor_impact_burst(moby, &vars->position);
            moby_set_state(moby, 6, -1);
        } else if (vu0_lane_z_plain(vars->position) < 200.0f) {
            vars->fade = 0.0f;
            moby_set_state(moby, 3, -1);
        } else {
            vars->fade = 1.0f - (300.0f - vu0_lane_z_plain(vars->position)) / 100.0f;
        }
        trail_update(&D_00222528, vars->position, vars->trail);
        meteor_queue_draw(moby);
        break;
    case 3:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (coll_test_line(&last, &vars->position, 4, 0, 0) != 0) {
            vars->position = D_0023EE20;
            meteor_impact_burst(moby, &vars->position);
            moby_set_state(moby, 6, -1);
        } else if (vu0_lane_z_plain(vars->position) < 20.0f) {
            vars->fade = 1.0f - (vu0_lane_z_plain(vars->position) - -80.0f) / 100.0f;
            moby_set_state(moby, 4, -1);
        }
        trail_update(&D_00222528, vars->position, vars->trail);
        meteor_queue_draw(moby);
        break;
    case 4:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (coll_test_line(&last, &vars->position, 4, 0, 0) != 0) {
            vars->position = D_0023EE20;
            meteor_impact_burst(moby, &vars->position);
            moby_set_state(moby, 6, -1);
        } else if (vec_z(vars->position) < -80.0f) {
            vars->landing = vars->position;
            vars->fade = 1.0f;
            moby_set_state(moby, 5, -1);
        } else {
            vars->fade = 1.0f - (vec_z(vars->position) - -80.0f) / 100.0f;
        }
        trail_update(&D_00222528, vars->position, vars->trail);
        meteor_queue_draw(moby);
        break;
    case 5:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (vec_z(vars->position) < -180.0f) {
            vars->fade = 0.0f;
            moby_set_state(moby, 6, -1);
        } else {
            vars->fade = 1.0f - (-80.0f - vec_z(vars->position)) / 100.0f;
        }
        trail_update(&D_00222528, vars->position, vars->trail);
        meteor_queue_draw(moby);
        break;
    case 6:
        trail_update(&D_00222528, vars->position, vars->trail);
        if (path_is_at_least_length(&D_00222528, vars->trail, 0.1f) != 0) {
            meteor_queue_draw(moby);
        } else {
            moby_delete(moby);
        }
        break;
    }
}
