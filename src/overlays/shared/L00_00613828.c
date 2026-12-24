/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"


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

extern void func_00490AC8(Particle *);
extern f32 func_004725D8(f32, f32);
extern void func_0046C978(u8 *, s32, vu0_q *);
extern void func_0046C880(u8 *, s32, vu0_q *);

/* A flickering strip on a moby's joint: one end on the joint, the other a random length along the joint's first axis. */
void func_L00_00613828(Particle *p)
{
    Vars *vars = &p->vars;
    vu0_q matrix[4];
    vu0_q offset;
    vu0_q end;
    f32 width;
    f32 endWidth;
    f32 length;

    if (vars->moby == NULL || *(s16 *)(vars->moby + 0xBC) != vars->cls || vars->moby[0x20] == 0xFE || vars->moby[0x20] == 0xFD) {
        func_00490AC8(p);
        return;
    }
    width = vars->scale * func_004725D8(0.05f, 1.0f);
    endWidth = vu0_lane_w(p->end);
    func_0046C978(vars->moby, vars->joint, &p->base);
    func_0046C880(vars->moby, vars->joint, matrix);
    length = vars->range;
    length = func_004725D8(-length, length);
    length /= 100.0f;
    length -= 1.0f;
    length *= vars->amp;
    offset = vu0_resize_copy(matrix[0], length);
    end = vu0_add_xyz(p->base, offset);
    p->end = end;
    p->base = vu0_set_w(p->base, vu0_w_float(width));
    p->end = vu0_set_w(end, vu0_w_float(endWidth));
}
