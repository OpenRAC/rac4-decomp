/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x98];
    f32 speed;
    f32 left;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0x20];
    vu0_q way;
} Moby;

extern void moby_set_state(Moby *, s32, s32);
extern void sliding_object_reset(Moby *);

/* Moves the object along its axis. */
static __inline__ void slide(Moby *moby, f32 length) {
    vu0_q offset = vu0_resize_copy(moby->way, length);

    moby->position = vu0_add_xyz(moby->position, offset);
}

/* Slides the object along its axis, faster and faster, until it has gone one unit out or is back. */
void sliding_object_update_l14(Moby *moby) {
    Vars *vars = moby->vars;
    f32 step, over;

    switch (moby->state) {
    case 0:
        sliding_object_reset(moby);
        break;
    case 1:
        if (vars->left > 0.0f) {
            vars->speed += 0.00027777778f;
            vars->speed = vars->speed < 0.016666668f ? vars->speed : 0.016666668f;
            step = vars->speed;
            vars->left -= step;
            if (vars->left <= 0.0f) {
                step -= vars->left;
                vars->left = 0.0f;
            }
            slide(moby, step);
        } else {
            vars->speed = 0.0f;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (vars->left < 1.0f) {
            vars->speed += 0.00027777778f;
            vars->speed = vars->speed < 0.016666668f ? vars->speed : 0.016666668f;
            step = vars->speed;
            vars->left += step;
            if (vars->left >= 1.0f) {
                over = vars->left - 1.0f;
                vars->left = 1.0f;
                step -= over;
            }
            slide(moby, -step);
        } else {
            vars->speed = 0.0f;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}
