/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 f;
} Flag;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Seat;

typedef struct {
    u8 pad0[0x2B0];
    vu0_q *f2B0;
} Vehicle;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x850];
    f32 f2E20;
    u8 pad2E24[0xCC];
    vu0_q *f2EF0;
    Vehicle *f2EF4;
    s32 pad2EF8;
    Seat *f2EFC;
    u8 pad2F00[0x14];
    s32 f2F14;
} Hero;

typedef struct {
    u8 pad0[0x31C];
    s32 f31C;
    u8 pad320[0x20];
    f32 f340;
    u8 pad344[8];
    f32 f34C;
} Vars;

extern Hero *D_003660F8[];

extern s32 func_00526470(void *);
extern s32 func_0053F550(void *);
extern s32 func_L01_004D2B18(void *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

static __inline__ s32 is_seated(Hero *hero, s32 state) {
    Flag seated;

    if (hero->f2EFC != NULL) {
        seated.f = 0;
        if (hero->f2EFC->f27B != 0) {
            seated.f = hero->f25CC == state;
        }
    } else {
        seated.f = 0;
    }
    return seated.f;
}

static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(d), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Finds the nearest player of another team that is alive, in range and in sight; players in vehicles have a range of their own. */
void *func_L01_004D53B8(void *unused, Vars *vars, vu0_q *from) {
    f32 range;
    f32 vehicle_range;
    f32 nearest;
    vu0_q *best;
    s32 i;

    if (vars->f31C == -2) {
        return NULL;
    }
    best = NULL;
    range = vars->f340 * vars->f340;
    vehicle_range = vars->f34C * vars->f34C;
    nearest = vehicle_range > range ? vehicle_range : range;
    for (i = 0; i < 10; i++) {
        vu0_q start;
        vu0_q end;
        vu0_q *target;
        s32 in_vehicle;
        f32 distance;
        f32 limit;

        if (D_003660F8[i] == NULL || D_003660F8[i]->f2F14 == vars->f31C
            || !func_00526470(D_003660F8[i]) || D_003660F8[i]->f2E20 <= 0.0f
            || D_003660F8[i]->f25CC == 0x39
            || D_003660F8[i]->f25CC == 0x68
            || D_003660F8[i]->f25CC == 0x6A
            || D_003660F8[i]->f25CC == 0x76
            || D_003660F8[i]->f25CC == 0x7A
            || D_003660F8[i]->f25CC == 0x7B
            || D_003660F8[i]->f25CC == 0x7E
            || D_003660F8[i]->f25CC == 0x7F
            || D_003660F8[i]->f25CC == 0x94
            || D_003660F8[i]->f25CC == 0x99
            || func_0053F550(D_003660F8[i]) || is_seated(D_003660F8[i], 0x31)) {
            continue;
        }
        target = D_003660F8[i]->f2EF0;
        in_vehicle = 0;
        if (D_003660F8[i]->f2EF4 != NULL) {
            target = D_003660F8[i]->f2EF4->f2B0;
            in_vehicle = func_L01_004D2B18(target);
        }
        end = vu0_scale_xyz(*target, vu0_lit_x(0.0009765625f));
        end = vu0_set_w(end, vu0_w_bits(0));
        distance = distance_squared(*from, end);
        limit = range;
        if (in_vehicle) {
            limit = vehicle_range;
        }
        if (distance < nearest && distance < limit) {
            vu0_q step = vu0_sub_xyz(end, *from);
            step = vu0_resize_at(&step, 0.7f);

            start = vu0_add_xyz(*from, step);
            if (!func_00441088(&start, &end, 0x1002, target, 0)) {
                nearest = distance;
                best = target;
            }
        }
    }
    return best;
}
