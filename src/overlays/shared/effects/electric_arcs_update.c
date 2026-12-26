/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q pos;
    vu0_q second;
    vu0_q origin;
    vu0_q end;
    f32 angle[3];
    f32 velocity[3];
    f32 scale[3];
    f32 angle2[3];
    f32 velocity2[3];
    f32 scale2[3];
    s32 timer;
    s32 owner;
    u8 *target;
    s32 extend_frames;
    s32 extend_duration;
    s32 finished;
} ElectricArc;

extern ElectricArc electric_arcs[];
extern f32 angle_add(f32, f32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern u8 *moby_get_damage_vars(void *);
extern vu0_q moby_get_gravity_direction(void *, s32);
extern s32 timer_tick(s32 *);

static __inline__ vu0_q move_xyz(vu0_q old, vu0_q v) {
    __asm__("vmove.xyz %0, %1" : "+j"(old) : "j"(v));
    return old;
}

/* Updates the up to three electric arcs owned by the moby: swings their control vectors (faster
   while the arc is still extending), moves the far end toward its target and frees the arc when
   its timers end. */
void electric_arcs_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    ElectricArc *arcs = electric_arcs;

    for (i = 0; i < 3; i++) {
        ElectricArc *arc = &arcs[i];
        u8 *target_shape;

        if (arc->owner != (s32)moby) {
            continue;
        }
        arc->origin = *(vu0_q *)(vars + 0x50);
        if (arc->extend_frames) {
            arc->angle[0] = angle_add(arc->angle[0], arc->velocity[0] * 100.0f);
            arc->angle[1] = angle_add(arc->angle[1], arc->velocity[1] * 100.0f);
            arc->angle[2] = angle_add(arc->angle[2], arc->velocity[2] * 100.0f);
            arc->angle2[0] = angle_add(arc->angle2[0], arc->velocity2[0] * 100.0f);
            arc->angle2[1] = angle_add(arc->angle2[1], arc->velocity2[1] * 100.0f);
            arc->angle2[2] = angle_add(arc->angle2[2], arc->velocity2[2] * 100.0f);
        } else {
            arc->angle[0] = angle_add(arc->angle[0], arc->velocity[0] * 50.0f);
            arc->angle[1] = angle_add(arc->angle[1], arc->velocity[1] * 50.0f);
            arc->angle[2] = angle_add(arc->angle[2], arc->velocity[2] * 50.0f);
            arc->angle2[0] = angle_add(arc->angle2[0], arc->velocity2[0] * 50.0f);
            arc->angle2[1] = angle_add(arc->angle2[1], arc->velocity2[1] * 50.0f);
            arc->angle2[2] = angle_add(arc->angle2[2], arc->velocity2[2] * 50.0f);
        }
        {
            f32 x = math_cos(arc->angle[0]) * arc->scale[0];
            f32 y = math_sin(arc->angle[1]) * arc->scale[1];
            f32 z = -math_sin(arc->angle[2]) * arc->scale[2];
            arc->pos = move_xyz(arc->pos, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
        }
        {
            f32 x = math_cos(arc->angle2[0]) * arc->scale2[0];
            f32 y = math_sin(arc->angle2[1]) * arc->scale2[1];
            f32 z = -math_sin(arc->angle2[2]) * arc->scale2[2];
            arc->second = move_xyz(arc->second, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
        }
        if (arc->target) {
            target_shape = moby_get_damage_vars(arc->target);
            if (target_shape) {
                arc->end = vu0_add_xyz(vu0_scale_xyz(moby_get_gravity_direction(arc->target, 1), vu0_load_x(*(f32 *)(target_shape + 0x14))), *(vu0_q *)(arc->target + 0x10));
            } else {
                arc->end = *(vu0_q *)(arc->target + 0x10);
            }
            arc->end = vu0_lerp_xyz(arc->origin, arc->end, vu0_float_x(1.0f - (f32)arc->extend_frames / (f32)arc->extend_duration));
        }
        if (timer_tick(&arc->extend_frames)) {
            if (!arc->finished) {
                arc->finished = 1;
            }
            if (timer_tick(&arc->timer)) {
                arc->owner = 0;
            }
        }
    }
}
