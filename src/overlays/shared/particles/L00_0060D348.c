/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    s8 state;
} Moby;

typedef struct {
    Moby *moby;
    s16 life;
    s16 joint;
    s32 length;
    s32 alpha;
} Vars;

typedef struct {
    u8 f0;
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

extern vu0_q camera_position[];
extern s32 timer_tick_short(s16 *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_int(s32, s32);
extern void particle_free(Particle *);

/* Stays on its object or on one of its joints, a little towards the camera, at a random angle each frame, and fades
 * out over the last fifth of its life. Frees itself with the object. */
void func_L00_0060D348(Particle *p) {
    Vars *vars;
    vu0_q position;
    vu0_q offset;

    if (p) {
        vars = &p->vars;
        if (timer_tick_short(&p->vars.life) || !p->vars.moby || p->vars.moby->state < 0) {
            particle_free(p);
            return;
        }
        if (vars->life < vars->length / 5) {
            p->color = (p->color & 0xFFFFFF) + ((vars->alpha * vars->life / (vars->length / 3)) << 24);
        }
        p->angle = rand_int(0, 0xFF);
        if (vars->joint == -1) {
            p->position = p->vars.moby->position;
        } else {
            moby_joint_world_position(p->vars.moby, vars->joint, &position);
            offset = vu0_sub_xyz(camera_position[0], position);
            offset = vu0_resize_at(&offset, 0.4f);
            p->position = vu0_add_xyz(position, offset);
        }
    }
}
