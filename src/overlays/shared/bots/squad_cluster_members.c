/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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
    u8 member_group[16];
    vu0_q group_centers[4];
    u8 group_count;
} Squad;

extern s32 rand_int(s32, s32);
extern Hero *local_hero_get(s32);
extern void squad_list_add_member_threats(void);
extern Member *moby_list_get(void *, s32);
extern void moby_list_clear(void *);
extern s32 moby_list_count(void *);
extern s32 moby_list_for_each(void *, void *, void *);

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

/* Sorts the squad's members into up to four groups by position (a few rounds of nearest-center
   reassignment) and keeps each group's middle; with no members, uses the first hero's position. */
void squad_cluster_members(Squad *squad) {
    s32 size[4];
    s32 i, j, total, done, tries, best;
    f32 nearest;

    moby_list_clear(squad->found);
    moby_list_for_each(squad->members, squad_list_add_member_threats, squad->found);
    if (moby_list_count(squad->found) == 0) {
        Hero *hero;

        squad->group_count = 1;
        hero = local_hero_get(0);
        if (hero != NULL) {
            squad->group_centers[0] = hero->position;
        } else {
            squad->group_centers[0] = 0;
        }
        return;
    }
    if (moby_list_count(squad->found) < 5) {
        squad->group_count = moby_list_count(squad->found);
        for (i = 0; i < squad->group_count; i++) {
            squad->group_centers[i] = moby_list_get(squad->found, i)->position;
        }
        return;
    }
    total = moby_list_count(squad->found);
    squad->group_count = 4;
    for (i = 0; i < 16; i++) {
        if (i >= 4) {
            squad->member_group[i] = rand_int(0, 3);
        } else {
            squad->member_group[i] = i;
        }
    }
    done = 0;
    for (tries = 0; tries < 4 && !done; tries++) {
        done = 1;
        for (i = 0; i < 4; i++) {
            clear(&squad->group_centers[i]);
            size[i] = 0;
        }
        for (i = 0; i < total; i++) {
            size[squad->member_group[i]]++;
            add_to(&squad->group_centers[squad->member_group[i]], moby_list_get(squad->found, i)->position);
        }
        for (i = 0; i < 4; i++) {
            divide(&squad->group_centers[i], (f32)size[i] + 1e-5f);
        }
        for (i = 0; i < total; i++) {
            nearest = 9999.0f;
            best = -1;
            for (j = 0; j < 4; j++) {
                if ((u8)below(distance_at(&squad->group_centers[j], &moby_list_get(squad->found, i)->position), nearest)) {
                    best = j;
                    nearest = distance_at(&squad->group_centers[j], &moby_list_get(squad->found, i)->position);
                }
            }
            if (best > 0 && best != squad->member_group[i] && size[squad->member_group[i]] > 1) {
                size[squad->member_group[i]]--;
                squad->member_group[i] = best;
                done = 0;
                size[squad->member_group[i]]++;
            }
        }
    }
}
