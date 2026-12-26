/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 *objects[64];
    s32 picked[64];
    u8 *nearest[8];
    s32 object_count;
    s32 n224;
    s32 nearest_limit;
} TargetList;

extern u8 *local_hero_get(s32);

/* Record the squared distance from the player to each listed object, then keep the nearest ones. */
void target_list_keep_nearest(TargetList *list, u8 *player) {
    f32 d[64];
    vu0_q saved[1];
    vu0_q v;
    s32 seen;
    s32 i;

    if (player == 0) {
        player = local_hero_get(0);
    }
    if (list->n224 == 0) {
        return;
    }
    seen = 0;

    for (i = 0; i < 64; i++) {
        if (list->objects[i] != 0) {
            list->picked[i] = 0;
            seen++;
            v = vu0_sub_xyz(*(vu0_q *)(player + 0xA0), *(vu0_q *)(list->objects[i] + 0x10));
            v = vu0_reduce_xyz(vu0_square(v), vu0_ones());
            saved[0] = v;
            vu0_store_x(&d[i], v);
        }
        if (seen == list->object_count) {
            break;
        }
    }
    for (i = 0; i < list->nearest_limit && i < list->object_count; i++) {
        f32 best = 9999.0f;
        s32 best_index = -1;
        s32 j;

        for (j = 0; j < 64; j++) {
            if (d[j] < best && list->picked[j] == 0 && list->objects[j] != 0) {
                best = d[j];
                best_index = j;
            }
        }
        list->nearest[i] = list->objects[best_index];
        list->picked[best_index] = 1;
    }
}
