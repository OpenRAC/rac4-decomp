/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q first;
    vu0_q second;
    vu0_q origin;
    vu0_q current;
    vu0_q end;
    f32 phase[3];
    f32 rate[3];
    f32 scale[3];
    f32 phase2[3];
    f32 rate2[3];
    f32 scale2[3];
    s32 delay;
    void *owner;
    s32 timer;
    s32 duration;
    s32 finished;
    s32 pad;
} Arc;

typedef struct {
    u8 pad00[0xF0];
    vu0_q point;
} Hero;

typedef struct {
    u8 pad00[0x1C];
    Hero *hero;
} ObjVars;

typedef struct {
    u8 pad00[0xAC];
    ObjVars *vars;
} Object;

extern Arc hero_light_burst_arcs[];
extern f32 angle_add(f32, f32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern s32 timer_tick(s32 *);

/* Keeps each arc of the object centred on the hero, spins its two points and fades it out. */
void hero_light_burst_update_arcs(Object *object) {
    ObjVars *vars = object->vars;
    Arc *arcs = hero_light_burst_arcs;
    s32 i;

    for (i = 0; i < 12; i++) {
        Arc *arc = &arcs[i];
        vu0_q span, old;
        f32 x, y, z;

        if (arc->owner != object) {
            continue;
        }
        old = arc->origin;
        arc->origin = vars->hero->point;
        span = vu0_sub_xyz(arc->end, old);
        arc->end = vu0_add_xyz(arc->origin, span);
        if (arc->timer) {
            arc->phase[0] = angle_add(arc->phase[0], arc->rate[0] * 100.0f);
            arc->phase[1] = angle_add(arc->phase[1], arc->rate[1] * 100.0f);
            arc->phase[2] = angle_add(arc->phase[2], arc->rate[2] * 100.0f);
            arc->phase2[0] = angle_add(arc->phase2[0], arc->rate2[0] * 100.0f);
            arc->phase2[1] = angle_add(arc->phase2[1], arc->rate2[1] * 100.0f);
            arc->phase2[2] = angle_add(arc->phase2[2], arc->rate2[2] * 100.0f);
        } else {
            arc->phase[0] = angle_add(arc->phase[0], arc->rate[0] * 50.0f);
            arc->phase[1] = angle_add(arc->phase[1], arc->rate[1] * 50.0f);
            arc->phase[2] = angle_add(arc->phase[2], arc->rate[2] * 50.0f);
            arc->phase2[0] = angle_add(arc->phase2[0], arc->rate2[0] * 50.0f);
            arc->phase2[1] = angle_add(arc->phase2[1], arc->rate2[1] * 50.0f);
            arc->phase2[2] = angle_add(arc->phase2[2], arc->rate2[2] * 50.0f);
        }
        x = math_cos(arc->phase[0]) * arc->scale[0];
        y = math_sin(arc->phase[1]) * arc->scale[1];
        z = -math_sin(arc->phase[2]) * arc->scale[2];
        arc->first = vu0_set_xyz(arc->first, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
        x = math_cos(arc->phase2[0]) * arc->scale2[0];
        y = math_sin(arc->phase2[1]) * arc->scale2[1];
        z = -math_sin(arc->phase2[2]) * arc->scale2[2];
        arc->second = vu0_set_xyz(arc->second, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
        arc->current = vu0_lerp_xyz(arc->origin, arc->end, vu0_float_x(1.0f - (f32)arc->timer / (f32)arc->duration));
        if (timer_tick(&arc->timer)) {
            if (!arc->finished) {
                arc->finished = 1;
            }
            if (timer_tick(&arc->delay)) {
                arc->owner = 0;
            }
        }
    }
}
