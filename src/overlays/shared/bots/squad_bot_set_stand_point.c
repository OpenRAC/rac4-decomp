/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x6F0];
    vu0_q plane;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E40];
    Moby *body;
} Player;

typedef struct {
    u8 pad0[0x18];
    Moby *object;
    s32 kind;
    vu0_q point;
} Hit;

extern Player *current_hero;
extern Hit trace_result;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);

/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Adds to the z of a vector. */
static __inline__ void raise(vu0_q *v, vu0_q by) {
    *v = vu0_add_z(*v, by);
}

/* Stores `plane` as the bot's stand point. If its w is not negative, w is replaced by minus the
   height of the ground or object under the point. */
void squad_bot_set_stand_point(Moby *moby, vu0_q plane) {
    Vars *vars = moby->vars;

    vars->plane = plane;
    if (0.0f <= vec_w(plane)) {
        f32 height = vu0_lane_z(current_hero->position);
        vu0_q to;
        vu0_q from;
        f32 low;

        to = plane;
        low = vu0_load_f(&((f32 *)&vars->plane)[2]) - 16.0f;
        set_z(&to, low > 0.01f ? low : 0.01f);
        from = vars->plane;
        raise(&from, vu0_const_x(0x40000000));
        if (coll_test_line(&from, &to, 0, moby, 0)) {
            Hit *hit = &trace_result;

            if (hit->object == 0 || hit->object != current_hero->body) height = vu0_lane_z(hit->point);
        }
        vars->plane = vu0_set_w(vars->plane, vu0_w_float(-height));
    }
}
