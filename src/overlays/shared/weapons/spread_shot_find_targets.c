/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Info;

typedef struct Vars Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Info *info;
    u8 pad28[0x84];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

struct Vars {
    u8 pad0[0xA60];
    Moby *targets[10];
    s32 targetCount;
};

extern Moby *D_0028CA20[];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* The kind of an object, 0 when it has none. */
static __inline__ s32 kind_of(Moby *moby) {
    return moby != NULL && moby->info != NULL ? moby->info->kind : 0;
}

/* Lists up to ten objects that something can aim at: enemies in front of it or close by, and other machines when there are none. A short list is filled up by repeating it. */
void spread_shot_find_targets(Moby *moby) {
    Vars *vars = moby->vars;
    s32 count = 0;
    Moby *target;
    f32 reach;
    s32 i;

    for (i = 0; (target = D_0028CA20[i]) != NULL; i++) {
        if (count < 10 && kind_of(target) == 5) {
            vu0_q way = vu0_sub_xyz(target->position, moby->position);
            f32 near = length_of(way);

            reach = near;
            way = scaled(way, 1.0f / reach);
            if (!(reach > 30.0f)) {
                f32 facing = dot(way, unit_of(moby->axes[0]));

                if (facing >= 0.6071f || (near < 6.5f && facing >= -0.5f)) {
                    vars->targets[count++] = target;
                }
            }
        }
    }
    if (count == 0) {
        for (i = 0; (target = D_0028CA20[i]) != NULL; i++) {
            s32 kind;

            if (count < 10 && ((kind = kind_of(target)) == 0x16 || kind == 9 || kind == 10)) {
                vu0_q way = vu0_sub_xyz(target->position, moby->position);

                reach = length_of(way);
                way = scaled(way, 1.0f / reach);
                if (!(reach > 30.0f)) {
                    f32 facing = dot(way, unit_of(moby->axes[0]));

                    if (!(facing < 0.6071f)) {
                        vars->targets[count++] = target;
                    }
                }
            }
        }
    }
    if ((u32)(count - 1) < 4) {
        for (i = 0; i < 5; i++) {
            vars->targets[count + i] = vars->targets[i % count];
        }
        count += 5;
    }
    vars->targetCount = count;
}
