/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *places;
    u8 pad24[0xC];
} Group;

typedef struct {
    u8 pad00[0x20];
    Group groups[1];
} Groups;

typedef struct {
    vu0_q matrix[3];
    vu0_q position;
    u8 pad40[0x40];
} Place;

extern Groups *level_areas;
extern Place *level_cuboids;
extern vu0_q *moby_pvar_header_word0c(void *);

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q way = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(way, way), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Returns the second best place of a group: near the moby and, when there is a target, far from it. */
vu0_q moby_group_find_second_best_spot(Moby *moby, s32 index) {
    s32 best = -1;
    s32 second = -1;
    f32 second_score = 999999.0f;
    f32 best_score = 999999.0f;
    vu0_q *target = moby_pvar_header_word0c(moby);
    s32 i;
    s32 pick;

    if (index != -1) {
        Group *group = &level_areas->groups[index];

        for (i = 0; i < group->count; i++) {
            Place *place = &level_cuboids[group->places[i]];
            f32 score = distance2(place->position, moby->position);

            if (target != 0) {
                score += distance2(place->position, *target) * -0.5f;
            }
            if (score < best_score) {
                second = best;
                second_score = best_score;
                best_score = score;
                best = group->places[i];
            } else if (score < second_score) {
                second_score = score;
                second = group->places[i];
            }
        }
    }
    pick = second != -1 ? second : best;
    if (pick == -1) {
        return moby->position;
    }
    return level_cuboids[pick].position;
}
