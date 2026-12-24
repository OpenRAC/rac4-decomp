/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

struct Vars {
    u8 pad000[0xE0];
    Moby *aim;
    u8 pad0E4[0xF4 - 0xE4];
    s32 aim_index;
    u8 pad0F8[0x120 - 0xF8];
    Moby *aims[73];
    Moby *first;
    u8 pad248[0x2A4 - 0x248];
    Moby *next;
};

extern void func_L05_00492038(Moby *moby, Moby *target, Moby *other);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/*
 * Finds the four objects nearest to the target and looks at them in the
 * direction of the aim point. Hands on each one that no line between two
 * nearer ones hides.
 */
void func_L05_004916A8(Moby *moby, Moby *target) {
    Moby *near[24];
    f32 distance[24];
    vu0_q place[24];
    vu0_q ahead, side;
    vu0_q up;
    Vars *vars = moby->vars;
    Moby *other;
    Moby *aim;
    Vars *own;
    s32 count = 0;
    s32 n;
    f32 facing;

    for (n = 23; n != -1; n--) {
    }
    for (other = vars->first; other != 0; other = own->next) {
        s32 i, j;
        f32 d;

        own = other->vars;
        if (other == target) {
            continue;
        }
        d = length_squared(vu0_sub_xyz(target->position, other->position));
        for (i = 0; i < count; i++) {
            if (d < distance[i]) {
                break;
            }
        }
        if (count >= 4) {
            if (i < count) {
                goto insert;
            }
            continue;
        }
        count++;
insert:
        for (j = count; j > i; j--) {
            near[j] = near[j - 1];
            distance[j] = distance[j - 1];
            place[j] = place[j - 1];
        }
        near[i] = other;
        distance[i] = d;
        *(place + i) = other->position;
    }
    aim = vars->aim;
    if (aim == 0 && vars->aim_index >= 0) {
        aim = vars->aims[vars->aim_index];
    }
    ahead = vu0_sub_xyz(aim->position, moby->position);
    up = join(vu0_xy_const(0, 0), vu0_z_const(0x3F800000));
    vu0_normalize(&ahead);
    facing = dot(ahead, up);
    {
        vu0_q axes[3];
        s32 i;

        if (facing < 0.989f) {
            side = vu0_cross_xyz(up, ahead, up);
            vu0_normalize(&side);
            axes[0] = side;
            axes[2] = ahead;
            axes[1] = vu0_cross_xyz(axes[2], axes[0], axes[2]);
            vu0_transpose3(axes, axes);
        }
        for (i = 0; i < count; i++) {
            f32 x, y;
            s32 j, k;

            *(place + i) = vu0_sub_xyz(near[i]->position, moby->position);
            if (facing < 0.989f) {
                *(place + i) = vu0_turn_xyz(*(place + i), axes);
            }
            x = vec_x(*(place + i));
            y = vec_y(*(place + i));
            if (x > 0.01f || x < -0.01f) {
                f32 slope = y / x;
                s32 hidden = 0;

                for (j = 0; j < i - 1 && !hidden; j++) {
                    for (k = j + 1; k < i && !hidden; k++) {
                        f32 ax = vec_x(*(place + j));
                        f32 ay = vec_y(*(place + j));
                        f32 bx = vec_x(*(place + k));
                        f32 by = vec_y(*(place + k));
                        f32 u = (ax * slope - ay) / (by - bx * slope);
                        f32 t = (ax + u * bx) / x;

                        if (u >= 0.0f && u <= 1.0f && t >= 0.0f && t <= 1.0f) {
                            hidden = 1;
                        }
                    }
                }
                if (hidden) {
                    continue;
                }
            } else if (y > 0.01f || y < -0.01f) {
                f32 slope = x / y;
                s32 hidden = 0;

                for (j = 0; j < i - 1 && !hidden; j++) {
                    for (k = j + 1; k < i && !hidden; k++) {
                        f32 ax = vec_x(*(place + j));
                        f32 ay = vec_y(*(place + j));
                        f32 bx = vec_x(*(place + k));
                        f32 by = vec_y(*(place + k));
                        f32 u = (ay * slope - ax) / (bx - by * slope);
                        f32 t = (ay + u * by) / y;

                        if (u >= 0.0f && u <= 1.0f && t >= 0.0f && t <= 1.0f) {
                            hidden = 1;
                        }
                    }
                }
                if (hidden) {
                    continue;
                }
            } else {
                continue;
            }
            func_L05_00492038(moby, target, near[i]);
        }
    }
}
