/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"


typedef struct {
    u8 *moby;
    u8 joint;
    u8 range;
    s16 cls;
    f32 scale;
    f32 amp;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q base;
    vu0_q end;
    Vars vars;
} Particle;

extern void particle_free(Particle *);
extern f32 rand_range(f32, f32);
extern void moby_joint_world_position(u8 *, s32, vu0_q *);
extern void moby_joint_world_matrix(u8 *, s32, vu0_q *);

/* A flickering strip on a moby's joint: one end on the joint, the other a random length along the joint's first axis. */
void particle_update_joint_flicker_strip(Particle *p)
{
    Vars *vars = &p->vars;
    vu0_q matrix[4];
    vu0_q offset;
    vu0_q end;
    f32 width;
    f32 endWidth;
    f32 length;

    if (vars->moby == NULL || *(s16 *)(vars->moby + 0xBC) != vars->cls || vars->moby[0x20] == 0xFE || vars->moby[0x20] == 0xFD) {
        particle_free(p);
        return;
    }
    width = vars->scale * rand_range(0.05f, 1.0f);
    endWidth = vu0_lane_w(p->end);
    moby_joint_world_position(vars->moby, vars->joint, &p->base);
    moby_joint_world_matrix(vars->moby, vars->joint, matrix);
    length = vars->range;
    length = rand_range(-length, length);
    length /= 100.0f;
    length -= 1.0f;
    length *= vars->amp;
    offset = vu0_resize_copy(matrix[0], length);
    end = vu0_add_xyz(p->base, offset);
    p->end = end;
    p->base = vu0_set_w(p->base, vu0_w_float(width));
    p->end = vu0_set_w(end, vu0_w_float(endWidth));
}
