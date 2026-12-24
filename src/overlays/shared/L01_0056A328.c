/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Member;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Hero;

typedef struct {
    u8 pad0[0xD0];
    s32 members[20];
    s32 found[20];
    u8 group[16];
    vu0_q center[4];
    u8 count;
} Squad;

extern s32 func_00472590(s32, s32);
extern Hero *func_00510BE8(s32);
extern void func_L01_005690A0(void);
extern Member *func_L01_0056D698(void *, s32);
extern void func_L01_0056D6C8(void *);
extern s32 func_L01_0056D740(void *);
extern s32 func_L01_0056D748(void *, void *, void *);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The same for two points in memory. */
static __inline__ f32 distance_at(const vu0_q *a, const vu0_q *b) {
    return distance(*a, *b);
}

/* Sets a vector to zero. */
static __inline__ void clear(vu0_q *v) {
    *v = 0;
}

/* Divides a vector in place. */
static __inline__ void divide(vu0_q *v, f32 k) {
    *v = vu0_scale_xyz(*v, vu0_float_x(1.0f / k));
}

/* Adds a vector to a sum. */
static __inline__ void add_to(vu0_q *sum, vu0_q v) {
    *sum = vu0_add_xyz(*sum, v);
}

/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

/* Sorts the squad's members into up to four groups by position and keeps the middle of each group. */
void func_L01_0056A328(Squad *squad) {
    s32 size[4];
    s32 i, j, total, done, tries, best;
    f32 nearest;

    func_L01_0056D6C8(squad->found);
    func_L01_0056D748(squad->members, func_L01_005690A0, squad->found);
    if (func_L01_0056D740(squad->found) == 0) {
        Hero *hero;

        squad->count = 1;
        hero = func_00510BE8(0);
        if (hero != NULL) {
            squad->center[0] = hero->position;
        } else {
            squad->center[0] = 0;
        }
        return;
    }
    if (func_L01_0056D740(squad->found) < 5) {
        squad->count = func_L01_0056D740(squad->found);
        for (i = 0; i < squad->count; i++) {
            squad->center[i] = func_L01_0056D698(squad->found, i)->position;
        }
        return;
    }
    total = func_L01_0056D740(squad->found);
    squad->count = 4;
    for (i = 0; i < 16; i++) {
        if (i >= 4) {
            squad->group[i] = func_00472590(0, 3);
        } else {
            squad->group[i] = i;
        }
    }
    done = 0;
    for (tries = 0; tries < 4 && !done; tries++) {
        done = 1;
        for (i = 0; i < 4; i++) {
            clear(&squad->center[i]);
            size[i] = 0;
        }
        for (i = 0; i < total; i++) {
            size[squad->group[i]]++;
            add_to(&squad->center[squad->group[i]], func_L01_0056D698(squad->found, i)->position);
        }
        for (i = 0; i < 4; i++) {
            divide(&squad->center[i], (f32)size[i] + 1e-5f);
        }
        for (i = 0; i < total; i++) {
            nearest = 9999.0f;
            best = -1;
            for (j = 0; j < 4; j++) {
                if ((u8)below(distance_at(&squad->center[j], &func_L01_0056D698(squad->found, i)->position), nearest)) {
                    best = j;
                    nearest = distance_at(&squad->center[j], &func_L01_0056D698(squad->found, i)->position);
                }
            }
            if (best > 0 && best != squad->group[i] && size[squad->group[i]] > 1) {
                size[squad->group[i]]--;
                squad->group[i] = best;
                done = 0;
                size[squad->group[i]]++;
            }
        }
    }
}
