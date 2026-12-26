/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q pos;
    u8 pad10[0x30];
} Shot;

typedef struct {
    u8 pad0[0x40];
    u8 loose[4];
    u8 pad44[0x8C];
    vu0_q velocity[4];
    u8 pad110[0x30];
    Shot shots[4];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 shot_explosion_get_frame_phase(void);
extern s32 moby_local_point_is_clear(Moby *, vu0_q);
extern void vehicle_wreck_detach_part(Moby *, s32);

/* Moves the object's four loose shots along their velocity (w is the speed per second); the one that is this
 * player's and hits something goes off and ends the round. Shots still held only read their joint. */
void vehicle_wreck_move_parts(Moby *moby) {
    Vars *vars = moby->vars;
    Shot *shot = vars->shots;
    s32 i;

    for (i = 0; i < 4; shot++, i++) {
        if (vars->loose[i] == 0) {
            vu0_q joint;

            moby_joint_world_position_pal(moby, i, &joint);
        } else {
            vu0_q step = vars->velocity[i];
            vu0_q pos = shot->pos;

            step = vu0_scale_xyz(step, vu0_float_x(vec_w(step) * 0.020000001f));
            step = vu0_scale_xyz(step, vu0_lit_x(1024.0f));
            pos = vu0_add_xyz(pos, step);
            if (i == shot_explosion_get_frame_phase() && moby_local_point_is_clear(moby, pos)) {
                vehicle_wreck_detach_part(moby, i);
                return;
            }
            shot->pos = pos;
        }
    }
}
