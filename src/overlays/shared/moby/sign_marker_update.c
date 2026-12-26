/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 follow_moby_index;
    s32 follow_group;
    f32 x;
    f32 y;
    s32 start_trigger_mode;
    s32 end_trigger_mode;
    s32 start_area;
    s32 end_area;
    u8 pad24[0xC];
    u8 start_condition[0x50];
    u8 end_condition[0x50];
} SignMarkerVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[0x7B];
    SignMarkerVars *pvars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x41];
} Moby;

extern Moby *moby_array;
extern s32 moby_group_last_index;
extern s16 *moby_group_lists[];

extern void moby_set_state(Moby *, s32, s32);
extern void recent_weapons_try_add_level(Moby *, s32, s32);
extern s32 squad_condition_is_met(void *, void *);
extern s32 area_contains_any_player(s32);

/* Updates a marker: waits until it is asked for, then sits at a moby, in the middle of a group or at a place,
   and shows its sign until its time is over. */
void sign_marker_update(Moby *moby) {
    SignMarkerVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        if (vars->f0 < 0) {
            vars->f0 = 0x11;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->start_area != -1 && !area_contains_any_player(vars->start_area)) {
            break;
        }
        if (vars->start_trigger_mode == 0 || (vars->start_trigger_mode == 1 && (moby->fBE & 4)) || (vars->start_trigger_mode == 2 && squad_condition_is_met(vars->start_condition, 0))) {
            moby->fBE &= 0xFB;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->follow_moby_index != -1) {
            moby->position = moby_array[vars->follow_moby_index].position;
        } else if (vars->follow_group != -1) {
            s32 count = 0;
            vu0_q middle = 0;
            s16 *id;

            for (id = moby_group_lists[vars->follow_group]; (vars->follow_group & 0xFF) != 0xFF && vars->follow_group <= moby_group_last_index && id != 0
                 && (id[-1] >= 0 || id == moby_group_lists[vars->follow_group]); id++) {
                Moby *member = &moby_array[*id & 0x7FFF];

                if (member == 0) {
                    break;
                }
                middle = vu0_add_xyz(middle, member->position);
                count++;
            }
            if (count > 0) {
                moby->position = vu0_scale_xyz(middle, vu0_float_x(1.0f / count));
            }
        } else if (vars->x >= 0.0f && vars->y >= 0.0f) {
            moby->position = vu0_set_xy(moby->position, vu0_join(vu0_quad_floats(vars->x, vars->y), vu0_pair_const_q(0, 0)));
        }
        recent_weapons_try_add_level(moby, vars->f0, -1);
        if (vars->end_area != -1 && !area_contains_any_player(vars->end_area)) {
            break;
        }
        if ((vars->end_trigger_mode == 1 && (moby->fBE & 4)) || (vars->end_trigger_mode == 2 && squad_condition_is_met(vars->end_condition, 0))) {
            moby->fBE &= 0xFB;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}
