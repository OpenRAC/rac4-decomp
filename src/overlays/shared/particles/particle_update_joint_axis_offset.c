/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

typedef struct {
    Moby *moby;
    f32 size;
    f32 start;
    s16 fade;
    s16 life;
    f32 length;
    u8 joint;
    u8 pad15;
    u8 alpha;
    u8 axis;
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

extern s32 timer_tick_short(s16 *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void particle_free(Particle *);

/* Stays on a joint of its object, some length along one of the joint's axes if it has one; its size goes from one
 * value to another over its life and it fades out at the end. Frees itself with the object. */
void particle_update_joint_axis_offset(Particle *p) {
    vu0_q matrix[4];
    Vars *vars = &p->vars;
    Moby *moby;
    s32 life, fade;

    if (timer_tick_short(&p->life) || !(moby = p->vars.moby) || moby->state == 0xFE || moby->state == 0xFD) {
        particle_free(p);
        return;
    }
    if (vars->length != 0.0f) {
        vu0_q offset;
        moby_joint_world_matrix(moby, vars->joint, matrix);
        offset = vu0_resize_at(&matrix[vars->axis], vars->length);
        p->position = vu0_add_xyz(matrix[3], offset);
    } else {
        moby_joint_world_position(moby, vars->joint, &p->position);
    }
    life = p->life;
    p->size = vars->start + (vars->size - vars->start) * ((f32)life / (f32)vars->life);
    fade = vars->fade;
    if (life < fade) {
        p->color = (p->color & 0xFFFFFF) | ((s32)((f32)vars->alpha * (f32)life / (f32)fade) << 24);
    }
}
