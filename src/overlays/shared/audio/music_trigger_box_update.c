/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 track1;
    s32 track0;
    s32 inside;
    s32 end0;
    s32 end1;
} Vars;

typedef struct {
    u8 pad0[8];
    Vars *vars;
    u8 padC[0x40 - 0xC];
    vu0_q pos;
    vu0_q rows[3];
} Box;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Hero;

extern s32 is_multiplayer;
extern vu0_q camera_position_l00_menu;
extern Hero *local_hero;
extern s32 vector_all_xyz_below(vu0_q, f32);
extern void music_request_track(s32, s32);

/* Request a music track when the hero leaves the trigger box. */
void music_trigger_box_update(Box *self)
{
    Vars *vars = self->vars;
    vu0_q offset;
    vu0_q local;

    if (is_multiplayer == 1) {
        offset = vu0_sub_xyz(camera_position_l00_menu, self->pos);
    } else {
        offset = vu0_sub_xyz(local_hero->position, self->pos);
    }
    offset = vu0_set_w(offset, vu0_w_bits(0));
    local = vu0_turn(offset, self->rows);
    if (vector_all_xyz_below(local, 1.00001f)) {
        vars->inside = 1;
    } else if (vars->inside != 0) {
        if (vec_x(local) < 0.0f) {
            music_request_track(vars->track0, vars->end1);
        } else {
            music_request_track(vars->track1, vars->end0);
        }
        vars->inside = 0;
    }
}
