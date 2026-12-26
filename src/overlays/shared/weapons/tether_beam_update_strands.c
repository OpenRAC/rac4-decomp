/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x80];
} Beam;

typedef struct {
    u8 pad0[0x24];
    f32 widths[4];
    u8 pad34[0x2C];
    Beam beams[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x20];
    vu0_q down;
} Moby;

extern s32 draw_callbacks;
extern void tether_beam_draw(void);
extern void callback_list_append(void *, void (*)(void), void *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void tether_beam_set_trail_ends(Moby *, Beam *, vu0_q, vu0_q, vu0_q, vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Updates the four beams from a point to the joints of the target and queues them for drawing. */
void tether_beam_update_strands(Moby *moby, Moby *target, vu0_q start) {
    Vars *vars;
    vu0_q end, normal, side;
    s32 i;

    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    end = vu0_add_xyz(start, vu0_scale_xyz(moby->down, vu0_const_x(0xC0E00000)));
    for (i = 0; i < 4; i++) {
        if (target != 0) {
            moby_joint_world_position(target, i, &end);
            normal = unit_of(vu0_sub_xyz(end, start));
            { vu0_q at = target->position; side = unit_of(vu0_sub_xyz(end, at)); }
        } else {
            vector_random_speed(&normal, 1.0f, 1.0f);
            side = 0;
        }
        tether_beam_set_trail_ends(moby, &vars->beams[i], start, end, normal, side, vars->widths[i]);
    }
    callback_list_append(&draw_callbacks, tether_beam_draw, moby);
}
