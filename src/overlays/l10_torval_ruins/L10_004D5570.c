/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x3FC];
    s32 path;
    u8 pad400[0x30];
    vu0_q goal; /* w is the progress along the path */
    u8 pad440[0x4];
    s32 direction;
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

/* Squared distance between two points on the x and y axes only. */
static __inline__ f32 flat_distance_squared(vu0_q a, vu0_q b) {
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q sum[1];
    sum[0] = vu0_sum_xy(vu0_mul(delta, delta));
    return vu0_read_x(sum[0]);
}

/* Among the group members of class 0x209A on the same way, returns the one nearest (level distance,
 * under the given squared limit) that is ahead along the path, or 0. */
Moby *func_L10_004D5570(Moby *moby, f32 max_distance_sq) {
    Vars *vars = moby->vars;
    s32 point = (s32)vu0_lane_w(vars->goal);
    s32 point_count = D_002943C0[vars->path]->count;
    f32 frac = vu0_lane_w(vars->goal) - (f32)point;
    Moby *nearest = 0;
    u16 *member = D_00288D20[moby->group];
    Moby *other;

    while (moby->group != 0xFF && moby->group <= D_00222960 && member != 0 &&
           (((s16 *)member)[-1] >= 0 || member == D_00288D20[moby->group])) {
        other = D_00222914 + (*member & 0x7FFF);
        if (other == 0) {
            break;
        }
        if (other->state != 0xFE) if (other->state != 0xFD) if (other->cls == 0x209A && other->f69 != 0 && other != moby) {
            f32 d = flat_distance_squared(moby->position, other->position);

            if (d < max_distance_sq) {
                Vars *other_vars = other->vars;
                s32 direction = vars->direction;

                if (other_vars->direction == direction) {
                    s32 other_point = (s32)vu0_lane_w(other_vars->goal);

                    if (other_point == point) {
                        f32 ofrac = vu0_lane_w(other_vars->goal) - (f32)other_point;
                        if (direction >= 2) {
                            if (ofrac < frac) {
                                max_distance_sq = d;
                                nearest = other;
                            }
                        } else if (frac < ofrac) {
                            max_distance_sq = d;
                            nearest = other;
                        }
                    } else {
                        s32 forward;
                        s32 backward;

                        if (point < other_point) {
                            forward = other_point - point;
                            backward = point_count - other_point + point;
                        } else {
                            forward = point_count - point + other_point;
                            backward = point - other_point;
                        }
                        if (direction == 1) {
                            if (backward < forward) {
                                nearest = other;
                                max_distance_sq = d;
                            }
                        } else if (forward < backward) {
                            nearest = other;
                            max_distance_sq = d;
                        }
                    }
                }
            }
        }
        member++;
    }
    return nearest;
}
