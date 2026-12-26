/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q velocity;
    f32 ground;
    s16 fade;
    u8 spin;
    u8 pad17;
    f32 pad18;
    f32 sway;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern f32 angle_add(f32 angle, f32 step);
extern f32 math_sin(f32 angle);
extern s32 coll_test_line(vu0_q *from, vu0_q *to, s32 flags, void *moby, s32 mode);
extern f32 collision_ground_height(vu0_q position, s32, s32, f32, f32);
extern s32 timer_tick_short(s16 *timer);
extern void particle_free(Particle *);
extern s32 game_frame_count;
extern vu0_q D_0022C880[];

typedef struct {
    u8 on;
} Flag;

/* 1 when the first height is under the second. */
static __inline__ u8 above(f32 low, f32 high) {
    Flag hit;

    hit.on = 1;
    if (!(low < high)) {
        hit.on = 0;
    }
    return hit.on;
}

/* A flake of ash: it drifts down, sways across the view while it is in the air, looks for the ground when it comes
 * near, and fades at the end of its life. */
void particle_update_ash_flake(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q below;
    vu0_q at, v, raw;

    v = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F666666));
    at = vu0_add_xyz(p->position, v);
    vars->velocity = v;
    raw = vu0_to_quad(at);
    p->position = raw;
    if (above(vars->ground + 0.25f, vec_z(raw))) {
        vars->velocity = vu0_sub_z(v, vu0_float_x(vec_w(v)));
        p->angle += vars->spin;
        if (game_frame_count % 10 == 0) {
            f32 sway;
            vu0_q step;

            vars->sway = angle_add(vars->sway, 1.0f);
            sway = math_sin(vars->sway) * 0.0075f;
            step = vu0_resize_at(&D_0022C880[0], sway);
            vars->velocity = vu0_add_xyz(vars->velocity, step);
        }
    } else {
        below = at;
        below = vu0_sub_z(below, vu0_const_x(0x3EB33333));
        if (coll_test_line(&p->position, &below, 2, 0, 0) == 0) {
            vars->ground = collision_ground_height(p->position, 0, 0, 0.5f, 32.0f);
        }
    }
    if (p->life < vars->fade) {
        p->color = ((s32)((f32)p->life / (f32)vars->fade * 128.0f) << 24) | 0x50505;
    } else {
        p->color = 0x9F050505;
    }
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    }
}
