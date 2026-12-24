/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x3FC];
    s32 path;
    u8 pad400[0x30];
    vu0_q f430; /* w is the progress along the path */
    u8 pad440[0x4];
    s32 way;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 group;
    u8 pad22[0x47];
    u8 f69;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0xC];
    s16 cls;
    u8 padBE[0x42];
} Moby;

typedef struct {
    s32 count;
} Path;

extern Moby *D_00222914;
extern s32 D_00222960;
extern u16 *D_00288D20[];
extern Path *D_002943C0[];

static __inline__ f32 flat_distance_squared(vu0_q a, vu0_q b) {
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q sum[1];
    sum[0] = vu0_sum_xy(vu0_mul(delta, delta));
    return vu0_read_x(sum[0]);
}

/* Among the group members of class 0x209A on the same way, returns the one nearest (level distance,
 * under the given squared limit) that is ahead along the path, or 0. */
Moby *func_L10_004D5570(Moby *self, f32 best) {
    Vars *vars = self->vars;
    s32 here = (s32)vu0_lane_w(vars->f430);
    s32 count = D_002943C0[vars->path]->count;
    f32 frac = vu0_lane_w(vars->f430) - (f32)here;
    Moby *found = 0;
    u16 *member = D_00288D20[self->group];
    Moby *other;

    while (self->group != 0xFF && self->group <= D_00222960 && member != 0 &&
           (((s16 *)member)[-1] >= 0 || member == D_00288D20[self->group])) {
        other = D_00222914 + (*member & 0x7FFF);
        if (other == 0) {
            break;
        }
        if (other->state != 0xFE) if (other->state != 0xFD) if (other->cls == 0x209A && other->f69 != 0 && other != self) {
            f32 d = flat_distance_squared(self->position, other->position);

            if (d < best) {
                Vars *ovars = other->vars;
                s32 way = vars->way;

                if (ovars->way == way) {
                    s32 there = (s32)vu0_lane_w(ovars->f430);

                    if (there == here) {
                        f32 ofrac = vu0_lane_w(ovars->f430) - (f32)there;
                        if (way >= 2) {
                            if (ofrac < frac) {
                                best = d;
                                found = other;
                            }
                        } else if (frac < ofrac) {
                            best = d;
                            found = other;
                        }
                    } else {
                        s32 forward;
                        s32 backward;

                        if (here < there) {
                            forward = there - here;
                            backward = count - there + here;
                        } else {
                            forward = count - here + there;
                            backward = here - there;
                        }
                        if (way == 1) {
                            if (backward < forward) {
                                found = other;
                                best = d;
                            }
                        } else if (forward < backward) {
                            found = other;
                            best = d;
                        }
                    }
                }
            }
        }
        member++;
    }
    return found;
}
